/*********************************************************************************/
/*  Copyright 2009-2025 Barcelona Supercomputing Center                          */
/*                                                                               */
/*  This file is part of the DLB library.                                        */
/*                                                                               */
/*  DLB is free software: you can redistribute it and/or modify                  */
/*  it under the terms of the GNU Lesser General Public License as published by  */
/*  the Free Software Foundation, either version 3 of the License, or            */
/*  (at your option) any later version.                                          */
/*                                                                               */
/*  DLB is distributed in the hope that it will be useful,                       */
/*  but WITHOUT ANY WARRANTY; without even the implied warranty of               */
/*  MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the                */
/*  GNU Lesser General Public License for more details.                          */
/*                                                                               */
/*  You should have received a copy of the GNU Lesser General Public License     */
/*  along with DLB.  If not, see <https://www.gnu.org/licenses/>.                */
/*********************************************************************************/

#include "talp/perf_metrics.h"

#include "apis/dlb_errors.h"
#include "apis/dlb_talp.h"
#include "support/debug.h"
#include "support/mask_utils.h"
#include "support/gpu_mask_utils.h"
#include "talp/talp_gpu.h"
#include "talp/talp_output.h"
#ifdef MPI_LIB
#include "mpi/mpi_comm.h"
#include "mpi/mpi_core.h"
#endif

#include <stddef.h>
#include <stdio.h>
#include <string.h>

/*********************************************************************************/
/*    POP metrics - pure MPI model                                               */
/*********************************************************************************/

/* Compute POP metrics for the MPI model
 * (This funtion is actually not used anywhere) */
static inline void perf_metrics__compute_mpi_model(
        perf_metrics_mpi_t *metrics,
        int num_cpus,
        int num_nodes,
        int64_t elapsed_time,
        int64_t elapsed_useful,
        int64_t app_sum_useful,
        int64_t node_sum_useful)  __attribute__((unused));
static inline void perf_metrics__compute_mpi_model(
        perf_metrics_mpi_t *metrics,
        int num_cpus,
        int num_nodes,
        int64_t elapsed_time,
        int64_t elapsed_useful,
        int64_t app_sum_useful,
        int64_t node_sum_useful) {

    if (elapsed_time > 0) {
        *metrics = (const perf_metrics_mpi_t) {
            .parallel_efficiency = (float)app_sum_useful / (elapsed_time * num_cpus),
            .communication_efficiency = (float)elapsed_useful / elapsed_time,
            .load_balance = (float)app_sum_useful / (elapsed_useful * num_cpus),
            .lb_in = (float)(node_sum_useful * num_nodes) / (elapsed_useful * num_cpus),
            .lb_out = (float)app_sum_useful / (node_sum_useful * num_nodes),
        };
    } else {
        *metrics = (const perf_metrics_mpi_t) {};
    }
}

/* Compute POP metrics for the MPI model, but with some inferred values:
 * (Only useful for node metrics) */
void perf_metrics__infer_mpi_model(
        perf_metrics_mpi_t *metrics,
        int processes_per_node,
        int64_t node_sum_useful,
        int64_t node_sum_mpi,
        int64_t max_useful_time) {

    int64_t elapsed_time = (node_sum_useful + node_sum_mpi) / processes_per_node;
    if (elapsed_time > 0) {
        *metrics = (const perf_metrics_mpi_t) {
            .parallel_efficiency = (float)node_sum_useful / (node_sum_useful + node_sum_mpi),
            .communication_efficiency = (float)max_useful_time / elapsed_time,
            .load_balance = ((float)node_sum_useful / processes_per_node) / max_useful_time,
        };
    } else {
        *metrics = (const perf_metrics_mpi_t) {};
    }
}


/*********************************************************************************/
/*    POP metrics - hybrid MPI + OpenMP model                                    */
/*********************************************************************************/

/* Computed efficiency metrics for the POP hybrid model */
typedef struct perf_metrics_hybrid_t {
    float parallel_efficiency;
    float mpi_parallel_efficiency;
    float mpi_communication_efficiency;
    float mpi_load_balance;
    float mpi_load_balance_in;
    float mpi_load_balance_out;
    float omp_parallel_efficiency;
    float omp_load_balance;
    float omp_scheduling_efficiency;
    float omp_coverage_efficiency;
    float device_offload_efficiency;
    float gpu_parallel_efficiency;
    float gpu_load_balance;
    float gpu_communication_efficiency;
    float gpu_orchestration_efficiency;
    double gpu_frequency;
    double gpu_utilisation;
    double gpu_ipc_in_active;
} perf_metrics_hybrid_t;


/* Compute POP metrics for the hybrid MPI + OpenMP model
 * (Ver. 1: All metrics are multiplicative, but some of them are > 1) */
static inline void perf_metrics__compute_hybrid_model_v1(
        perf_metrics_hybrid_t *metrics,
        const pop_base_metrics_t *base_metrics) {

    int     num_cpus                  = base_metrics->num_cpus;
    int     num_gpus                  = base_metrics->num_gpus;
    int64_t elapsed_time              = base_metrics->elapsed_time;
    int64_t useful_time               = base_metrics->useful_time;
    int64_t mpi_time                  = base_metrics->mpi_time;
    int64_t omp_load_imbalance_time   = base_metrics->omp_load_imbalance_time;
    int64_t omp_scheduling_time       = base_metrics->omp_scheduling_time;
    int64_t omp_outside_parallel_time = base_metrics->omp_outside_parallel_time;
    int64_t gpu_runtime_time          = base_metrics->gpu_runtime_time;
    double  min_mpi_normd_proc        = base_metrics->min_mpi_normd_proc;
    double  min_mpi_normd_node        = base_metrics->min_mpi_normd_node;
    int64_t gpu_useful_time           = base_metrics->gpu_useful_time;
    int64_t max_gpu_useful_time       = base_metrics->max_gpu_useful_time;
    int64_t max_gpu_active_time       = base_metrics->max_gpu_active_time;

    /* Active is the union of all times (while CPU is not disabled) */
    int64_t sum_active = useful_time + mpi_time + omp_load_imbalance_time +
        omp_scheduling_time + omp_outside_parallel_time + gpu_runtime_time;

    /* Equivalent to all CPU time if OMP was not present */
    int64_t sum_active_non_omp = useful_time + mpi_time + gpu_runtime_time;

    /* Equivalent to all CPU time if GPU was not present */
    int64_t sum_active_non_gpu = sum_active - gpu_runtime_time;

    /* MPI time normalized at application level */
    double mpi_normd_app = (double)mpi_time / num_cpus;

    /* Non-MPI time normalized at application level */
    double non_mpi_normd_app = elapsed_time - mpi_normd_app;

    /* Max value of non-MPI times normalized at process level */
    double max_non_mpi_normd_proc = elapsed_time - min_mpi_normd_proc;

    /* Max value of non-MPI times normalized at node level */
    double max_non_mpi_normd_node = elapsed_time - min_mpi_normd_node;

    /* All Device time */
    int64_t sum_device_time = elapsed_time * num_gpus;

    /* Compute output metrics */
    *metrics = (const perf_metrics_hybrid_t) {
        .parallel_efficiency = (float)useful_time / sum_active,
        .mpi_parallel_efficiency = (float)useful_time / (useful_time + mpi_time),
        .mpi_communication_efficiency =
            max_non_mpi_normd_proc / (non_mpi_normd_app + mpi_normd_app),
        .mpi_load_balance = non_mpi_normd_app / max_non_mpi_normd_proc,
        .mpi_load_balance_in = max_non_mpi_normd_node / max_non_mpi_normd_proc,
        .mpi_load_balance_out = non_mpi_normd_app / max_non_mpi_normd_node,
        .omp_parallel_efficiency = (float)sum_active_non_omp / sum_active,
        .omp_load_balance = (float)(sum_active_non_omp + omp_outside_parallel_time)
            / (sum_active_non_omp + omp_outside_parallel_time + omp_load_imbalance_time),
        .omp_scheduling_efficiency =
            (float)(sum_active_non_omp + omp_outside_parallel_time + omp_load_imbalance_time)
            / (sum_active_non_omp + omp_outside_parallel_time + omp_load_imbalance_time
                    + omp_scheduling_time),
        .omp_coverage_efficiency = (float)sum_active_non_omp
            / (sum_active_non_omp + omp_outside_parallel_time),
        .device_offload_efficiency = (float)sum_active_non_gpu / sum_active,
        .gpu_parallel_efficiency = sum_device_time == 0 ? 0
            : (float)gpu_useful_time / sum_device_time,
        .gpu_load_balance = max_gpu_useful_time * num_gpus == 0 ? 0
            : (float)gpu_useful_time / (max_gpu_useful_time * num_gpus),
        .gpu_communication_efficiency = max_gpu_active_time == 0 ? 0
            : (float)max_gpu_useful_time / max_gpu_active_time,
        .gpu_orchestration_efficiency = sum_device_time == 0 ? 0
            : (float)max_gpu_active_time / elapsed_time,
    };
}

/* Compute POP metrics for the hybrid MPI + OpenMP model (Ver. 2: PE != MPE * OPE) */
static inline void perf_metrics__compute_hybrid_model_v2(
        perf_metrics_hybrid_t *metrics,
        const pop_base_metrics_t *base_metrics) {

    int     num_cpus                  = base_metrics->num_cpus;
    int     num_gpus                  = base_metrics->num_gpus;
    int64_t elapsed_time              = base_metrics->elapsed_time;
    int64_t useful_time               = base_metrics->useful_time;
    int64_t mpi_time                  = base_metrics->mpi_time;
    int64_t mpi_worker_idle_time      = base_metrics->mpi_worker_idle_time;
    int64_t omp_load_imbalance_time   = base_metrics->omp_load_imbalance_time;
    int64_t omp_scheduling_time       = base_metrics->omp_scheduling_time;
    int64_t omp_outside_parallel_time = base_metrics->omp_outside_parallel_time;
    int64_t gpu_runtime_time          = base_metrics->gpu_runtime_time;
    double  min_mpi_normd_proc        = base_metrics->min_mpi_normd_proc;
    double  min_mpi_normd_node        = base_metrics->min_mpi_normd_node;
    int64_t gpu_useful_time           = base_metrics->gpu_useful_time;
    int64_t max_gpu_useful_time       = base_metrics->max_gpu_useful_time;
    int64_t max_gpu_active_time       = base_metrics->max_gpu_active_time;
    double  gpu_cycles_active         = base_metrics->gpu_cycles_active;
    double  gpu_cycles_elapsed        = base_metrics->gpu_cycles_elapsed;
    double  gpu_instructions          = base_metrics->gpu_instructions;

    /* Active is the union of all times (CPU not disabled) */
    int64_t sum_active = useful_time + mpi_time + omp_load_imbalance_time +
        omp_scheduling_time + omp_outside_parallel_time + gpu_runtime_time;

    /* Equivalent to all CPU time if OMP was not present */
    int64_t sum_active_non_omp = useful_time + mpi_time + gpu_runtime_time;

    /* CPU time of OpenMP not useful */
    int64_t sum_omp_not_useful = omp_load_imbalance_time + omp_scheduling_time +
        omp_outside_parallel_time;

    /* MPI time normalized at application level */
    double mpi_normd_app = (double)(mpi_time + mpi_worker_idle_time) / num_cpus;

    /* Non-MPI time normalized at application level */
    double non_mpi_normd_app = elapsed_time - mpi_normd_app;

    /* Max value of non-MPI times normalized at process level */
    double max_non_mpi_normd_proc = elapsed_time - min_mpi_normd_proc;

    /* Max value of non-MPI times normalized at node level */
    double max_non_mpi_normd_node = elapsed_time - min_mpi_normd_node;

    /* All Device time */
    int64_t sum_device_time = elapsed_time * num_gpus;

    /* Percentage of useful GPU */
    double gpu_useful_ratio = (double)gpu_useful_time / sum_device_time;

    /* Compute output metrics */
    *metrics = (const perf_metrics_hybrid_t) {
        .parallel_efficiency = (float)useful_time / sum_active,
        .mpi_parallel_efficiency = non_mpi_normd_app / elapsed_time,
        .mpi_communication_efficiency = max_non_mpi_normd_proc / elapsed_time,
        .mpi_load_balance = non_mpi_normd_app / max_non_mpi_normd_proc,
        .mpi_load_balance_in = max_non_mpi_normd_node / max_non_mpi_normd_proc,
        .mpi_load_balance_out = non_mpi_normd_app / max_non_mpi_normd_node,
        .omp_parallel_efficiency = (float)sum_active_non_omp / sum_active,
        .omp_load_balance = (float)(sum_active_non_omp + omp_outside_parallel_time)
            / (sum_active_non_omp + omp_outside_parallel_time + omp_load_imbalance_time),
        .omp_scheduling_efficiency =
            (float)(sum_active_non_omp + omp_outside_parallel_time + omp_load_imbalance_time)
            / (sum_active_non_omp + omp_outside_parallel_time + omp_load_imbalance_time
                    + omp_scheduling_time),
        .omp_coverage_efficiency = (float)sum_active_non_omp
            / (sum_active_non_omp + omp_outside_parallel_time),
        .device_offload_efficiency = (float)(useful_time + sum_omp_not_useful)
            / (useful_time + sum_omp_not_useful + gpu_runtime_time),
        .gpu_parallel_efficiency = sum_device_time == 0 ? 0
            : (float)gpu_useful_time / sum_device_time,
        .gpu_load_balance = max_gpu_useful_time * num_gpus == 0 ? 0
            : (float)gpu_useful_time / (max_gpu_useful_time * num_gpus),
        .gpu_communication_efficiency = max_gpu_active_time == 0 ? 0
            : (float)max_gpu_useful_time / max_gpu_active_time,
        .gpu_orchestration_efficiency = sum_device_time == 0 ? 0
            : (float)max_gpu_active_time / elapsed_time,
        .gpu_frequency = (gpu_cycles_elapsed * gpu_useful_ratio) / gpu_useful_time,
        .gpu_utilisation = gpu_cycles_active / (gpu_cycles_elapsed * gpu_useful_ratio),
        .gpu_ipc_in_active = gpu_instructions / gpu_cycles_active,
    };
}

#ifdef MPI_LIB

/* The following node and app reductions are needed to compute POP metrics: */

/*** Node reduction ***/

/* Data type to reduce among processes in node */
typedef struct node_reduction_t {
    bool node_used;
    int cpus_node;
    int64_t mpi_time;
    int64_t mpi_worker_idle_time;
    uint64_t gpu_ids[MAX_NODE_GPUS];
    int64_t  gpu_useful[MAX_NODE_GPUS];
    int64_t  gpu_communication[MAX_NODE_GPUS];
    double   gpu_cycles_active[MAX_NODE_GPUS];
    double   gpu_cycles_elapsed[MAX_NODE_GPUS];
    double   gpu_instructions[MAX_NODE_GPUS];
    int num_gpu_ids;
} node_reduction_t;

static void merge_gpu_metrics(node_reduction_t *inout, const node_reduction_t *in) {

    for (int i = 0; i < in->num_gpu_ids; ++i) {
        uint64_t id = in->gpu_ids[i];

        int idx = -1;
        for (int j = 0; j < inout->num_gpu_ids; ++j) {
            if (inout->gpu_ids[j] == id) { idx = j; break; }
        }

        if (idx < 0) {
            if (inout->num_gpu_ids >= MAX_NODE_GPUS) {
                warning("MAX_NODE_GPUS exceeded, gpu metrics will be inaccurate");
                continue;
            }
            idx = inout->num_gpu_ids++;
            inout->gpu_ids[idx] = id;
            inout->gpu_useful[idx] = 0;
            inout->gpu_communication[idx] = 0;
        }

        inout->gpu_useful[idx]        = max_int64(inout->gpu_useful[idx], in->gpu_useful[i]);
        inout->gpu_communication[idx] = max_int64(
                inout->gpu_communication[idx], in->gpu_communication[i]);
        inout->gpu_cycles_active[idx] = max_double(
                inout->gpu_cycles_active[idx], in->gpu_cycles_active[i]);
        inout->gpu_cycles_elapsed[idx] = max_double(
                inout->gpu_cycles_elapsed[idx], in->gpu_cycles_elapsed[i]);
        inout->gpu_instructions[idx] = max_double(
                inout->gpu_instructions[idx], in->gpu_instructions[i]);
    }
}

/* Function called in the MPI node reduction */
static void mpi_node_reduction_fn(void *invec, void *inoutvec, int *len,
        MPI_Datatype *datatype) {

    const node_reduction_t *in = invec;
    node_reduction_t *inout = inoutvec;

    int _len = *len;
    for (int i = 0; i < _len; ++i) {
        if (in[i].node_used) {
            inout[i].node_used = true;
            inout[i].cpus_node += in[i].cpus_node;
            inout[i].mpi_time += in[i].mpi_time;
            inout[i].mpi_worker_idle_time += in[i].mpi_worker_idle_time;
            merge_gpu_metrics(&inout[i], &in[i]);
        }
    }
}

/* Function to perform the reduction at node level */
static void reduce_pop_metrics_node_reduction(node_reduction_t *node_reduction,
        const dlb_monitor_t *monitor, MPI_Comm node_comm) {

    node_reduction_t node_reduction_send = {
        .node_used = monitor->num_measurements > 0,
        .cpus_node = monitor->num_cpus,
        .mpi_time = monitor->mpi_time,
        .mpi_worker_idle_time = monitor->mpi_worker_idle_time,
    };

    /* Construct a contiguous output array of the GPUs times and their unique id */
    int num_gpus = 0;
    const monitor_data_t *monitor_data = monitor->_data;
    uint64_t mask = monitor_data->gpu_mask;
    while(mask) {
        int gpu = gm_ctz(mask);
        if (unlikely(gpu < 0)) {
            warning("Unmatched gpu %d found in mask 0x%" PRIx64 "."
                    " Please report bug", gpu, mask);
            continue;
        }

        node_reduction_send.gpu_ids[num_gpus] = talp_gpu_local_to_unique_id((uint32_t)gpu);
        node_reduction_send.gpu_useful[num_gpus] = monitor_data->gpu_timers[gpu].useful;
        node_reduction_send.gpu_communication[num_gpus] =
            monitor_data->gpu_timers[gpu].communication;
        node_reduction_send.gpu_cycles_active[num_gpus] =
            monitor_data->gpu_counters[gpu].cycles_active;
        node_reduction_send.gpu_cycles_elapsed[num_gpus] =
            monitor_data->gpu_counters[gpu].cycles_elapsed;
        node_reduction_send.gpu_instructions[num_gpus] =
            monitor_data->gpu_counters[gpu].instructions;

        mask = gm_clear_lsb(mask);
        ++num_gpus;
    }
    node_reduction_send.num_gpu_ids = num_gpus;

    /* MPI types: int64_t and uint64_t */
    MPI_Datatype mpi_int64_type = get_mpi_int64_type();
    MPI_Datatype mpi_uint64_type = get_mpi_uint64_type();

    /* MPI struct type: node_reduction_t */
    MPI_Datatype mpi_node_reduction_type;
    {
        int blocklengths[] = {1, 1, 1, 1,
            MAX_NODE_GPUS, MAX_NODE_GPUS, MAX_NODE_GPUS,
            MAX_NODE_GPUS, MAX_NODE_GPUS, MAX_NODE_GPUS, 1};
        MPI_Aint displacements[] = {
            offsetof(node_reduction_t, node_used),
            offsetof(node_reduction_t, cpus_node),
            offsetof(node_reduction_t, mpi_time),
            offsetof(node_reduction_t, mpi_worker_idle_time),
            offsetof(node_reduction_t, gpu_ids),
            offsetof(node_reduction_t, gpu_useful),
            offsetof(node_reduction_t, gpu_communication),
            offsetof(node_reduction_t, gpu_cycles_active),
            offsetof(node_reduction_t, gpu_cycles_elapsed),
            offsetof(node_reduction_t, gpu_instructions),
            offsetof(node_reduction_t, num_gpu_ids)};
        MPI_Datatype types[] = {MPI_C_BOOL, MPI_INT, mpi_int64_type, mpi_int64_type,
            mpi_uint64_type, mpi_int64_type, mpi_int64_type, MPI_DOUBLE, MPI_DOUBLE,
            MPI_DOUBLE, MPI_INT};

        enum {count = sizeof(blocklengths) / sizeof(blocklengths[0])};
        static_ensure(sizeof(displacements)/sizeof(displacements[0]) == count,
                "displacements size mismatch");
        static_ensure(sizeof(types)/sizeof(types[0]) == count,
                "types size mismatch");

        MPI_Datatype tmp_type;
        PMPI_Type_create_struct(count, blocklengths, displacements, types, &tmp_type);
        PMPI_Type_create_resized(tmp_type, 0, sizeof(node_reduction_t),
                &mpi_node_reduction_type);
        PMPI_Type_commit(&mpi_node_reduction_type);
    }

    /* Define MPI operation (the GPUs array merging makes this op a non-commutative) */
    MPI_Op node_reduction_op;
    PMPI_Op_create(mpi_node_reduction_fn, false, &node_reduction_op);

    /* MPI reduction */
    PMPI_Reduce(&node_reduction_send, node_reduction, 1,
            mpi_node_reduction_type, node_reduction_op,
            0, node_comm);

    /* Check that we have not summed more CPUs that the node count */
    int system_count = mu_get_system_count();
    if (node_reduction->cpus_node > system_count) {
        verbose(VB_TALP, "Warning: Number of CPUs after node reduction (%d) is greater"
                " than the node CPU count (%d). Reverting value.",
                node_reduction->cpus_node, system_count);
        node_reduction->cpus_node = system_count;
    }

    /* Free MPI types */
    PMPI_Type_free(&mpi_node_reduction_type);
    PMPI_Op_free(&node_reduction_op);
}

/** App reduction ***/

/* Function called in the MPI app reduction */
static void mpi_reduction_fn(void *invec, void *inoutvec, int *len,
        MPI_Datatype *datatype) {

    const pop_base_metrics_t *in = invec;
    pop_base_metrics_t *inout = inoutvec;

    int _len = *len;
    for (int i = 0; i < _len; ++i) {
        /* Resources */
        inout[i].num_cpus                  += in[i].num_cpus;
        inout[i].num_available_cpus        += in[i].num_available_cpus;
        inout[i].num_omp_threads           += in[i].num_omp_threads;
        inout[i].num_mpi_ranks             += in[i].num_mpi_ranks;
        inout[i].num_nodes                 += in[i].num_nodes;
        inout[i].avg_cpus                  += in[i].avg_cpus;
        inout[i].num_gpus                  += in[i].num_gpus;
        /* Hardware Counters */
        inout[i].cycles                    += in[i].cycles;
        inout[i].instructions              += in[i].instructions;
        inout[i].gpu_cycles_active         += in[i].gpu_cycles_active;
        inout[i].gpu_cycles_elapsed        += in[i].gpu_cycles_elapsed;
        inout[i].gpu_instructions          += in[i].gpu_instructions;
        /* Statistics */
        inout[i].num_measurements          += in[i].num_measurements;
        inout[i].num_mpi_calls             += in[i].num_mpi_calls;
        inout[i].num_omp_parallels         += in[i].num_omp_parallels;
        inout[i].num_omp_tasks             += in[i].num_omp_tasks;
        inout[i].num_gpu_runtime_calls     += in[i].num_gpu_runtime_calls;
        /* Host Times */
        inout[i].elapsed_time               = max_int64(inout[i].elapsed_time, in[i].elapsed_time);
        inout[i].useful_time               += in[i].useful_time;
        inout[i].mpi_time                  += in[i].mpi_time;
        inout[i].mpi_worker_idle_time      += in[i].mpi_worker_idle_time;
        inout[i].omp_load_imbalance_time   += in[i].omp_load_imbalance_time;
        inout[i].omp_scheduling_time       += in[i].omp_scheduling_time;
        inout[i].omp_outside_parallel_time += in[i].omp_outside_parallel_time;
        inout[i].gpu_runtime_time          += in[i].gpu_runtime_time;

        /* Host Normalized Times */
        inout[i].min_mpi_normd_proc =
            min_double_non_zero(inout[i].min_mpi_normd_proc, in[i].min_mpi_normd_proc);
        inout[i].min_mpi_normd_node =
            min_double_non_zero(inout[i].min_mpi_normd_node, in[i].min_mpi_normd_node);

        /* Device Times */
        inout[i].gpu_useful_time         += in[i].gpu_useful_time;
        inout[i].gpu_communication_time  += in[i].gpu_communication_time;
        inout[i].gpu_inactive_time       += in[i].gpu_inactive_time;

        /* Device Max Times */
        inout[i].max_gpu_useful_time =
            max_int64(inout[i].max_gpu_useful_time, in[i].max_gpu_useful_time);
        inout[i].max_gpu_active_time =
            max_int64(inout[i].max_gpu_active_time, in[i].max_gpu_active_time);

        /* Energy */
        inout[i].cpu_energy     += in[i].cpu_energy;
        inout[i].dram_energy    += in[i].dram_energy;
        inout[i].node_energy    += in[i].node_energy;
        inout[i].node_peak_power = max_double(inout[i].node_peak_power, in[i].node_peak_power);
        inout[i].gpu_energy     += in[i].gpu_energy;
        inout[i].gpu_peak_power  = max_double(inout[i].gpu_peak_power, in[i].gpu_peak_power);
    }
}

/* Function to perform the reduction at application level */
static void reduce_pop_metrics_app_reduction(pop_base_metrics_t *base_metrics,
        const node_reduction_t *node_reduction, const dlb_monitor_t *monitor,
        bool all_to_all, MPI_Comm app_comm) {

    double min_mpi_normd_proc = monitor->num_cpus == 0 ? 0.0
        : (double)(monitor->mpi_time + monitor->mpi_worker_idle_time) / monitor->num_cpus;
    double min_mpi_normd_node = _process_id != 0 ? 0.0
        : node_reduction->cpus_node == 0 ? 0.0
        : (double)(node_reduction->mpi_time + node_reduction->mpi_worker_idle_time)
                    / node_reduction->cpus_node;

    /* The number of GPUs and their times need to be aggregated by node, since
     * devices can be shared among processes in the node. */
    int num_gpus = 0;
    int64_t gpu_useful_time = 0;
    int64_t gpu_communication_time = 0;
    double gpu_cycles_active = 0;
    double gpu_cycles_elapsed = 0;
    double gpu_instructions = 0;
    if (_process_id == 0 && node_reduction->node_used) {
        num_gpus = node_reduction->num_gpu_ids;
        for (int i = 0; i < num_gpus; ++i) {
            gpu_useful_time += node_reduction->gpu_useful[i];
            gpu_communication_time += node_reduction->gpu_communication[i];
            gpu_cycles_active += node_reduction->gpu_cycles_active[i];
            gpu_cycles_elapsed += node_reduction->gpu_cycles_elapsed[i];
            gpu_instructions += node_reduction->gpu_instructions[i];
        }
    }

    const pop_base_metrics_t app_reduction_send = {
        /* Resources */
        .num_cpus                  = monitor->num_cpus,
        .num_available_cpus        = _process_id == 0 && node_reduction->node_used
                                    ? mu_get_system_count() : 0,
        .num_omp_threads           = monitor->num_omp_threads,
        .num_mpi_ranks             = 1,
        .num_nodes                 = _process_id == 0 && node_reduction->node_used ? 1 : 0,
        .avg_cpus                  = monitor->avg_cpus,
        .num_gpus                  = num_gpus,
        /* Hardware Counters */
        .cycles                    = (double)monitor->cycles,
        .instructions              = (double)monitor->instructions,
        .gpu_cycles_active         = gpu_cycles_active,
        .gpu_cycles_elapsed        = gpu_cycles_elapsed,
        .gpu_instructions          = gpu_instructions,
        /* Statistics */
        .num_measurements          = monitor->num_measurements,
        .num_mpi_calls             = monitor->num_mpi_calls,
        .num_omp_parallels         = monitor->num_omp_parallels,
        .num_omp_tasks             = monitor->num_omp_tasks,
        .num_gpu_runtime_calls     = monitor->num_gpu_runtime_calls,
        /* Host Times */
        .elapsed_time              = monitor->elapsed_time,
        .useful_time               = monitor->useful_time,
        .mpi_time                  = monitor->mpi_time,
        .mpi_worker_idle_time      = monitor->mpi_worker_idle_time,
        .omp_load_imbalance_time   = monitor->omp_load_imbalance_time,
        .omp_scheduling_time       = monitor->omp_scheduling_time,
        .omp_outside_parallel_time = monitor->omp_outside_parallel_time,
        .gpu_runtime_time          = monitor->gpu_runtime_time,
        /* Host Normalized Times */
        .min_mpi_normd_proc        = min_mpi_normd_proc,
        .min_mpi_normd_node        = min_mpi_normd_node,
        /* Device Times */
        .gpu_useful_time           = gpu_useful_time,
        .gpu_communication_time    = gpu_communication_time,
        .gpu_inactive_time         = monitor->gpu_inactive_time,
        /* Device Max Times */
        .max_gpu_useful_time       = monitor->gpu_useful_time,
        .max_gpu_active_time       = monitor->gpu_useful_time + monitor->gpu_communication_time,
        /* Energy */
        .cpu_energy                = _process_id == 0 ? monitor->cpu_energy : 0,
        .dram_energy               = _process_id == 0 ? monitor->dram_energy : 0,
        .node_energy               = _process_id == 0 ? monitor->node_energy : 0,
        .node_peak_power           = _process_id == 0 ? monitor->node_peak_power : 0,
        .gpu_energy                = _process_id == 0 ? monitor->gpu_energy : 0,
        .gpu_peak_power            = _process_id == 0 ? monitor->gpu_peak_power : 0,
    };

    /* MPI type: int64_t */
    MPI_Datatype mpi_int64_type = get_mpi_int64_type();

    /* MPI struct type: app_reduction_t */
    MPI_Datatype mpi_app_reduction_type;
    {

        int blocklengths[] = {
            #define FIELD_BLOCKLENGTH(name, c_type, mpi_type) 1,
            FOR_POP_BASE_METRICS_FIELDS(FIELD_BLOCKLENGTH)
            #undef FIELD_BLOCKLENGTH
        };

        MPI_Aint displacements[] = {
            #define FIELD_DISPLACEMENT(name, c_type, mpi_type) offsetof(pop_base_metrics_t, name),
            FOR_POP_BASE_METRICS_FIELDS(FIELD_DISPLACEMENT)
            #undef FIELD_DISPLACEMENT
        };

        MPI_Datatype types[] = {
            #define FIELD_MPI_TYPE(name, c_type, mpi_type) mpi_type,
            FOR_POP_BASE_METRICS_FIELDS(FIELD_MPI_TYPE)
            #undef FIELD_MPI_TYPE
        };

        enum {count = sizeof(blocklengths) / sizeof(blocklengths[0])};

        MPI_Datatype tmp_type;
        PMPI_Type_create_struct(count, blocklengths, displacements, types, &tmp_type);
        PMPI_Type_create_resized(tmp_type, 0, sizeof(pop_base_metrics_t),
                &mpi_app_reduction_type);
        PMPI_Type_commit(&mpi_app_reduction_type);
    }

    /* Define MPI operation */
    MPI_Op app_reduction_op;
    PMPI_Op_create(mpi_reduction_fn, true, &app_reduction_op);

    /* MPI reduction */
    if (!all_to_all) {
        PMPI_Reduce(&app_reduction_send, base_metrics, 1,
                mpi_app_reduction_type, app_reduction_op,
                0, app_comm);
    } else {
        PMPI_Allreduce(&app_reduction_send, base_metrics, 1,
                mpi_app_reduction_type, app_reduction_op,
                app_comm);
    }

    /* Free MPI types */
    PMPI_Type_free(&mpi_app_reduction_type);
    PMPI_Op_free(&app_reduction_op);
}

#endif



#if MPI_LIB
/* Construct a base metrics struct out of a monitor reduced via MPI */
int perf_metrics__reduce_monitor_into_base_metrics(pop_base_metrics_t *base_metrics,
        const dlb_monitor_t *monitor, bool all_to_all, MPI_Comm comm) {

    MPI_Comm app_comm = MPI_COMM_NULL;
    MPI_Comm node_comm = MPI_COMM_NULL;

    /* world-model */
    if (comm == MPI_COMM_NULL) {
        if (mpi_comm__is_world_ready()) {
            app_comm = mpi_comm__get_world();
            node_comm = mpi_comm__get_node();
        }
    }

    /* user-provided communicator */
    comm_topology_t topology;
    bool topology_created = false;
    if (comm != MPI_COMM_NULL) {
        int err = mpi_comm__topology_create(comm, &topology);
        if (err == MPI_SUCCESS) {
            topology_created = true;
            app_comm = topology.app_comm;
            node_comm = topology.node_comm;
        }
    }

    if (app_comm == MPI_COMM_NULL || node_comm == MPI_COMM_NULL) {
        warning("Invalid communicators in TALP reduction.");
        return DLB_ERR_NOCOMP;
    }

    /* First, reduce some values among processes in the node,
     * needed to compute pop metrics */
    node_reduction_t node_reduction = {0};
    reduce_pop_metrics_node_reduction(&node_reduction, monitor, node_comm);

    /* With the node reduction, reduce again among all process */
    *base_metrics = (pop_base_metrics_t){0};
    reduce_pop_metrics_app_reduction(base_metrics, &node_reduction,
            monitor, all_to_all, app_comm);

    if (topology_created) {
        mpi_comm__topology_free(&topology);
    }

    return DLB_SUCCESS;
}
#endif


/* Construct a base metrics struct out of a single monitor */
void perf_metrics__local_monitor_into_base_metrics(pop_base_metrics_t *base_metrics,
        const dlb_monitor_t *monitor, talp_flags_t talp_flags) {

    double mpi_normd =
        (double)(monitor->mpi_time + monitor->mpi_worker_idle_time) / monitor->num_cpus;

    int num_mpi_ranks = 0;
    int num_nodes = 1;
#if MPI_LIB
    if (talp_flags.have_mpi) {
        num_mpi_ranks = _mpi_size;
        num_nodes = _num_nodes;
    }
#endif

    const monitor_data_t *monitor_data = monitor->_data;

    *base_metrics = (const pop_base_metrics_t){
        .num_cpus                  = monitor->num_cpus,
        .num_available_cpus        = mu_get_system_count(),
        .num_omp_threads           = monitor->num_omp_threads,
        .num_mpi_ranks             = num_mpi_ranks,
        .num_nodes                 = num_nodes,
        .avg_cpus                  = monitor->avg_cpus,
        .num_gpus                  = monitor->num_gpus,
        .cycles                    = (double)monitor->cycles,
        .instructions              = (double)monitor->instructions,
        .gpu_cycles_active         = monitor_data->gpu_cycles_active,
        .gpu_cycles_elapsed        = monitor_data->gpu_cycles_elapsed,
        .gpu_instructions          = monitor_data->gpu_instructions,
        .num_measurements          = monitor->num_measurements,
        .num_mpi_calls             = monitor->num_mpi_calls,
        .num_omp_parallels         = monitor->num_omp_parallels,
        .num_omp_tasks             = monitor->num_omp_tasks,
        .num_gpu_runtime_calls     = monitor->num_gpu_runtime_calls,
        .elapsed_time              = monitor->elapsed_time,
        .useful_time               = monitor->useful_time,
        .mpi_time                  = monitor->mpi_time,
        .mpi_worker_idle_time      = monitor->mpi_worker_idle_time,
        .omp_load_imbalance_time   = monitor->omp_load_imbalance_time,
        .omp_scheduling_time       = monitor->omp_scheduling_time,
        .omp_outside_parallel_time = monitor->omp_outside_parallel_time,
        .gpu_runtime_time          = monitor->gpu_runtime_time,
        .min_mpi_normd_proc        = mpi_normd,
        .min_mpi_normd_node        = mpi_normd,
        .gpu_useful_time           = monitor->gpu_useful_time,
        .gpu_communication_time    = monitor->gpu_communication_time,
        .gpu_inactive_time         = monitor->gpu_inactive_time,
        .max_gpu_useful_time       = monitor->gpu_useful_time,
        .max_gpu_active_time       = monitor->gpu_useful_time + monitor->gpu_communication_time,
        .cpu_energy                = monitor->cpu_energy,
        .dram_energy               = monitor->dram_energy,
        .node_energy               = monitor->node_energy,
        .node_peak_power           = monitor->node_peak_power,
        .gpu_energy                = monitor->gpu_energy,
        .gpu_peak_power            = monitor->gpu_peak_power,
    };
}

/* Compute POP metrics out of a base metrics struct */
void perf_metrics__base_to_pop_metrics(const char *monitor_name,
        const pop_base_metrics_t *base_metrics, dlb_pop_metrics_t *pop_metrics,
        talp_model_t talp_model) {

    /* Compute POP metrics */
    perf_metrics_hybrid_t metrics = {0};

    if (base_metrics->useful_time > 0) {

        switch(talp_model) {
            case TALP_MODEL_HYBRID_V1:
                perf_metrics__compute_hybrid_model_v1(&metrics, base_metrics);
                break;
            case TALP_MODEL_HYBRID_V2:
                perf_metrics__compute_hybrid_model_v2(&metrics, base_metrics);
                break;
        };
    }

    /* Initialize structure */
    *pop_metrics = (const dlb_pop_metrics_t) {
        .num_cpus                        = base_metrics->num_cpus,
        .num_omp_threads                 = base_metrics->num_omp_threads,
        .num_mpi_ranks                   = base_metrics->num_mpi_ranks,
        .num_nodes                       = base_metrics->num_nodes,
        .avg_cpus                        = base_metrics->avg_cpus,
        .num_gpus                        = base_metrics->num_gpus,
        .cycles                          = base_metrics->cycles,
        .instructions                    = base_metrics->instructions,
        /* .gpu_cycles_active               = base_metrics->gpu_cycles_active, */
        /* .gpu_cycles_elapsed              = base_metrics->gpu_cycles_elapsed, */
        /* .gpu_instructions                = base_metrics->gpu_instructions, */
        .num_measurements                = base_metrics->num_measurements,
        .num_mpi_calls                   = base_metrics->num_mpi_calls,
        .num_omp_parallels               = base_metrics->num_omp_parallels,
        .num_omp_tasks                   = base_metrics->num_omp_tasks,
        .num_gpu_runtime_calls           = base_metrics->num_gpu_runtime_calls,
        .elapsed_time                    = base_metrics->elapsed_time,
        .useful_time                     = base_metrics->useful_time,
        .mpi_time                        = base_metrics->mpi_time,
        .mpi_worker_idle_time            = base_metrics->mpi_worker_idle_time,
        .omp_load_imbalance_time         = base_metrics->omp_load_imbalance_time,
        .omp_scheduling_time             = base_metrics->omp_scheduling_time,
        .omp_outside_parallel_time       = base_metrics->omp_outside_parallel_time,
        .gpu_runtime_time                = base_metrics->gpu_runtime_time,
        .min_mpi_normd_proc              = base_metrics->min_mpi_normd_proc,
        .min_mpi_normd_node              = base_metrics->min_mpi_normd_node,
        .gpu_useful_time                 = base_metrics->gpu_useful_time,
        .gpu_communication_time          = base_metrics->gpu_communication_time,
        .gpu_inactive_time               = base_metrics->gpu_inactive_time,
        .max_gpu_useful_time             = base_metrics->max_gpu_useful_time,
        .max_gpu_active_time             = base_metrics->max_gpu_active_time,
        .cpu_energy                      = base_metrics->cpu_energy,
        .dram_energy                     = base_metrics->dram_energy,
        .node_energy                     = base_metrics->node_energy,
        .node_peak_power                 = base_metrics->node_peak_power,
        .gpu_energy                      = base_metrics->gpu_energy,
        .gpu_peak_power                  = base_metrics->gpu_peak_power,
        .parallel_efficiency             = metrics.parallel_efficiency,
        .mpi_parallel_efficiency         = metrics.mpi_parallel_efficiency,
        .mpi_communication_efficiency    = metrics.mpi_communication_efficiency,
        .mpi_load_balance                = metrics.mpi_load_balance,
        .mpi_load_balance_in             = metrics.mpi_load_balance_in,
        .mpi_load_balance_out            = metrics.mpi_load_balance_out,
        .omp_parallel_efficiency         = metrics.omp_parallel_efficiency,
        .omp_load_balance                = metrics.omp_load_balance,
        .omp_scheduling_efficiency       = metrics.omp_scheduling_efficiency,
        .omp_coverage_efficiency         = metrics.omp_coverage_efficiency,
        .device_offload_efficiency       = metrics.device_offload_efficiency,
        .gpu_parallel_efficiency         = metrics.gpu_parallel_efficiency,
        .gpu_load_balance                = metrics.gpu_load_balance,
        .gpu_communication_efficiency    = metrics.gpu_communication_efficiency,
        .gpu_orchestration_efficiency    = metrics.gpu_orchestration_efficiency,
        /* .gpu_frequency                   = metrics.gpu_frequency, */
        /* .gpu_utilisation                 = metrics.gpu_utilisation, */
        /* .gpu_ipc_in_active               = metrics.gpu_ipc_in_active, */
    };
    snprintf(pop_metrics->name, DLB_MONITOR_NAME_MAX, "%s", monitor_name);

    /* FIXME: We don't want to polute the public structs yet, so for now we just
     * record the metrics from here. */
    talp_output_record_gpu_counters(
            base_metrics->gpu_cycles_active,
            base_metrics->gpu_cycles_elapsed,
            base_metrics->gpu_instructions,
            metrics.gpu_frequency,
            metrics.gpu_utilisation,
            metrics.gpu_ipc_in_active);
}
