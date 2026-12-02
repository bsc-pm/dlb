/*********************************************************************************/
/*  Copyright 2009-2024 Barcelona Supercomputing Center                          */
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

#ifdef HAVE_CONFIG_H
#include <config.h>
#endif

#include "talp/talp_output.h"

#include "LB_core/spd.h"
#include "apis/dlb_talp.h"
#include "support/debug.h"
#include "support/gslist.h"
#include "support/mask_utils.h"
#include "support/mytime.h"
#include "support/options.h"
#include "talp/talp.h"
#include "talp/talp_types.h"
#include "talp/perf_metrics.h"

#include <errno.h>
#include <float.h>
#include <libgen.h>
#include <limits.h>
#include <locale.h>
#include <pthread.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <unistd.h>


static float sanitized_ipc(float instructions, float cycles) {
    if (instructions > 0 && cycles > 0) {
        return instructions / cycles;
    } else {
        return 0.0f;
    }
}

static const char* make_header(const char *title) {
    int width = 62;
    static char buf[80];
    int title_len = strlen(title);

    if (width >= (int)sizeof(buf)) {
        width = sizeof(buf) - 1; // prevent overflow
    }

    if (title_len + 2 > width) {
        // Title too long: just return title
        snprintf(buf, sizeof(buf), "%s", title);
        return buf;
    }

    int hashes = width - title_len - 2;
    int left = hashes / 2;
    int right = hashes - left;

    memset(buf, '#', left);
    buf[left] = ' ';
    memcpy(buf + left + 1, title, title_len);
    buf[left + 1 + title_len] = ' ';
    memset(buf + left + 1 + title_len + 1, '#', right);
    buf[width] = '\0';

    return buf;
}


/*********************************************************************************/
/*    GPU counters (to be removed when added to public structs                   */
/*********************************************************************************/

typedef struct record_gpu_counters_t {
    double gpu_cycles_active;
    double gpu_cycles_elapsed;
    double gpu_instructions;
    double gpu_frequency;
    double gpu_utilisation;
    double gpu_ipc_in_active;
} record_gpu_counters_t;

static record_gpu_counters_t record_gpu_counters = {0};

void talp_output_record_gpu_counters(
        double gpu_cycles_active, double gpu_cycles_elapsed, double gpu_instructions,
        double gpu_frequency, double gpu_utilisation, double gpu_ipc_in_active) {
    record_gpu_counters = (record_gpu_counters_t){
        .gpu_cycles_active  = gpu_cycles_active,
        .gpu_cycles_elapsed = gpu_cycles_elapsed,
        .gpu_instructions   = gpu_instructions,
        .gpu_frequency      = gpu_frequency,
        .gpu_utilisation    = gpu_utilisation,
        .gpu_ipc_in_active  = gpu_ipc_in_active,
    };
}


/*********************************************************************************/
/*    GPU vendor                                                                 */
/*********************************************************************************/

static gpu_vendor_t gpu_vendor = GPU_VENDOR_NONE;

void talp_output_record_gpu_vendor(gpu_vendor_t vendor) {
    gpu_vendor = vendor;
}

/*********************************************************************************/
/*    Monitoring Region                                                          */
/*********************************************************************************/

void talp_output_print_monitoring_region(
        const dlb_monitor_t *monitor, talp_flags_t talp_flags) {

    char elapsed_time_str[16];
    ns_to_human(elapsed_time_str, 16, monitor->elapsed_time);

    monitor_data_t *monitor_data = monitor->_data;
    const char *cpuset_str = mu_to_str(&monitor_data->cpu_mask);

    info("%s", make_header("Monitoring Region Summary"));
    info("### Name:                                     %s", monitor->name);
    info("### Elapsed Time:                             %s", elapsed_time_str);
    info("### Useful time:                              %"PRId64" ns",
            monitor->useful_time);
    if (talp_flags.have_mpi) {
        info("### Not useful MPI:                           %"PRId64" ns",
                monitor->mpi_time);
        if (talp_flags.have_openmp) {
            info("### Not useful MPI in worker threads:         %"PRId64" ns",
                    monitor->mpi_worker_idle_time);
        }
    }
    if (talp_flags.have_openmp) {
        info("### Not useful OMP Load Balance:              %"PRId64" ns",
                monitor->omp_load_imbalance_time);
        info("### Not useful OMP Scheduling:                %"PRId64" ns",
                monitor->omp_scheduling_time);
        info("### Not useful OMP outside parallel:          %"PRId64" ns",
                monitor->omp_outside_parallel_time);
    }
    if (talp_flags.have_gpu) {
        info("### Not useful GPU runtime:                   %"PRId64" ns",
                monitor->gpu_runtime_time);
        info("### Device useful time:                       %"PRId64" ns",
                monitor->gpu_useful_time);
        info("### Device communication time:                %"PRId64" ns",
                monitor->gpu_communication_time);
    }
    info("### CpuSet:                                   %s", cpuset_str);
    if (talp_flags.have_hwc) {
        float ipc = sanitized_ipc(monitor->instructions, monitor->cycles);
        info("### IPC:                                      %.2f ", ipc);
    }
    if (talp_flags.have_mpi) {
        info("### Number of MPI calls:                      %"PRId64,
                monitor->num_mpi_calls);
    }
    if (talp_flags.have_openmp) {
        info("### Number of OpenMP parallels:               %"PRId64,
                monitor->num_omp_parallels);
        info("### Number of OpenMP tasks:                   %"PRId64,
                monitor->num_omp_tasks);
    }
    if (talp_flags.have_gpu) {
        info("### Number of GPU runtime calls:              %"PRId64,
                monitor->num_gpu_runtime_calls);
    }
    if (talp_flags.have_energy) {
	info("### Accumulated node energy: 		    %.2f J",
		monitor->node_energy);
	info("###   - CPU energy: 			    %.2f J",
		monitor->cpu_energy);
	info("###   - DRAM energy: 			    %.2f J",
		monitor->dram_energy);
	info("###   - Peak node power: 		    	    %.2f W",
		monitor->node_peak_power);
	info("###   - GPU energy: 			    %.2f J",
		monitor->gpu_energy);
	info("###   - Peak GPU power: 		    	    %.2f W",
		monitor->gpu_peak_power);
    }
}


/*********************************************************************************/
/*    POP Metrics                                                                */
/*********************************************************************************/

static GSList *pop_metrics_records = NULL;

void talp_output_record_pop_metrics(const dlb_pop_metrics_t *metrics) {

    /* Copy structure */
    dlb_pop_metrics_t *new_record = malloc(sizeof(dlb_pop_metrics_t));
    *new_record = *metrics;

    /* Add record to list */
    pop_metrics_records = g_slist_prepend(pop_metrics_records, new_record);
}

static void pop_metrics_print(void) {

    for (GSList *node = pop_metrics_records;
            node != NULL;
            node = node->next) {

        dlb_pop_metrics_t *record = node->data;

        if (record->elapsed_time > 0) {

            float avg_ipc = sanitized_ipc(record->instructions, record->cycles);
            char elapsed_time_str[16];
            ns_to_human(elapsed_time_str, 16, record->elapsed_time);

            bool have_gpu_activity = record->num_gpu_runtime_calls > 0 ||
                record->gpu_useful_time > 0;

            bool have_gpu_counters = strcmp(record->name, "Global") == 0 &&
                (record_gpu_counters.gpu_cycles_active  != 0 ||
                 record_gpu_counters.gpu_cycles_elapsed != 0 ||
                 record_gpu_counters.gpu_instructions   != 0 ||
                 record_gpu_counters.gpu_frequency      != 0 ||
                 record_gpu_counters.gpu_utilisation    != 0 ||
                 record_gpu_counters.gpu_ipc_in_active  != 0);
	
	    bool have_node_energy = record->node_energy > 0;
	    bool have_cpu_energy = record->cpu_energy > 0;
	    bool have_dram_energy = record->dram_energy > 0;
	    bool have_host_energy_activity = have_node_energy || have_cpu_energy || have_dram_energy;
	    bool have_gpu_energy_activity = record->gpu_energy > 0;
	    bool have_energy_activity = have_host_energy_activity || have_gpu_energy_activity;

            info("%s", make_header("Monitoring Region POP Metrics"));
            info("### Name:                                     %s", record->name);
            info("### Elapsed Time:                             %s", elapsed_time_str);
            if (have_gpu_activity) {
                info("### Host");
                info("### ----");
            }
            if (record->mpi_parallel_efficiency > 0.0f &&
                    record->omp_parallel_efficiency > 0.0f) {
                info("### Parallel efficiency:                      %1.2f",
                        record->parallel_efficiency);
            }
            if (record->num_mpi_calls > 0) {
                info("###  - MPI Parallel efficiency:               %1.2f",
                        record->mpi_parallel_efficiency);
                info("###     - Communication efficiency:           %1.2f",
                        record->mpi_communication_efficiency);
                info("###     - Load Balance:                       %1.2f",
                        record->mpi_load_balance);
                info("###        - In:                              %1.2f",
                        record->mpi_load_balance_in);
                info("###        - Out:                             %1.2f",
                        record->mpi_load_balance_out);
            }
            if (record->num_omp_parallels + record->num_omp_tasks > 0) {
                info("###  - OpenMP Parallel efficiency:            %1.2f",
                        record->omp_parallel_efficiency);
                info("###     - Load Balance:                       %1.2f",
                        record->omp_load_balance);
                info("###     - Scheduling efficiency:              %1.2f",
                        record->omp_scheduling_efficiency);
                info("###     - Coverage efficiency:                %1.2f",
                        record->omp_coverage_efficiency);
            }
            if (have_gpu_activity) {
                info("###  - Device Offload efficiency:             %1.2f",
                        record->device_offload_efficiency);
            }
            if (avg_ipc > 0.0f) {
                float avg_freq = record->cycles / record->useful_time;
                info("### Computational metrics:");
                info("###  - Average useful IPC:                    %1.2f", avg_ipc);
                info("###  - Average useful frequency:              %1.2f GHz", avg_freq);
                info("###  - Number of instructions:                %1.2E", record->instructions);
            }
            if (have_gpu_activity) {
                info("###");
                info("### %s Device",
                        gpu_vendor == GPU_VENDOR_NVIDIA ? "NVIDIA"
                        : gpu_vendor == GPU_VENDOR_AMD ? "AMD"
                        : "GPU");
                info("### %s-------",
                        gpu_vendor == GPU_VENDOR_NVIDIA ? "------"
                        : gpu_vendor == GPU_VENDOR_AMD ? "---"
                        : "---");
                info("### Parallel efficiency:                      %1.2f",
                        record->gpu_parallel_efficiency);
                info("###  - Load Balance:                          %1.2f",
                        record->gpu_load_balance);
                info("###  - Communication efficiency:              %1.2f",
                        record->gpu_communication_efficiency);
                info("###  - Orchestration efficiency:              %1.2f",
                        record->gpu_orchestration_efficiency);
            }
            if (have_gpu_counters) {
                info("### GPU cycles active:                        %1.2f",
                        record_gpu_counters.gpu_cycles_active);
                info("### GPU cycles elapsed:                       %1.2f",
                        record_gpu_counters.gpu_cycles_elapsed);
                info("### GPU instructions:                         %1.2f",
                        record_gpu_counters.gpu_instructions);
                info("### GPU frequency:                            %1.2f",
                        record_gpu_counters.gpu_frequency);
                info("### GPU utilisation:                          %1.2f",
                        record_gpu_counters.gpu_utilisation);
                info("### GPU IPC in active:                        %1.2f",
                        record_gpu_counters.gpu_ipc_in_active);
            }
	    if (have_energy_activity) {
		info("### Energy metrics:");
		if (have_host_energy_activity) {
		    if (have_gpu_energy_activity) {
			info("###  - Host");
			if (have_node_energy) {
			    info("###     - Node Energy:                        %1.2f J",
				    record->node_energy);
			}
			if (have_cpu_energy) {
			    info("###     - CPU Energy:                         %1.2f J",
				    record->cpu_energy);
			}
			if (have_dram_energy) {
			    info("###     - DRAM Energy:                        %1.2f J",
				    record->dram_energy);
			}
		    } else {
			if (have_node_energy) {
			    info("###  - Node Energy:                           %1.2f J",
				    record->node_energy);
			}
			if (have_cpu_energy) {
			    info("###  - CPU Energy:                            %1.2f J",
				    record->cpu_energy);
			}
			if (have_dram_energy) {
			    info("###  - DRAM Energy:                           %1.2f J",
				    record->dram_energy);
			}
		    }
		}
		if (have_gpu_energy_activity) {
		    if (have_host_energy_activity) {
			info("###  - GPU");
			info("###     - GPU Energy:                         %1.2f J",
				record->gpu_energy);
		    } else {
			info("###  - GPU Energy:                            %1.2f J",
				record->gpu_energy);
		    }
		}

		if (have_node_energy || have_gpu_energy_activity) {
		    info("### Power metrics:");
		}
		if (have_node_energy) {
                    double node_power = record->node_energy / (record->elapsed_time / 1e9);
		    if (have_gpu_energy_activity) {
			info("###  - Host");
			info("###     - Average Node Power:                 %1.2f W",
                                node_power);
			info("###     - Peak Node Power:                    %1.2f W",
				record->node_peak_power);
		    } else {
			info("###  - Average Node Power:                    %1.2f W",
                                node_power);
			info("###  - Peak Node Power:                       %1.2f W",
				record->node_peak_power);
		    }
		}
		if (have_gpu_energy_activity) {
                    double gpu_power = record->gpu_energy / (record->elapsed_time / 1e9);
		    if (have_node_energy) {
			info("###  - GPU");
			info("###     - Average GPU Power:                  %1.2f W",
                                gpu_power);
			info("###     - Peak GPU Power:                     %1.2f W",
				record->gpu_peak_power);
		    } else {
			info("###  - Average GPU Power:                     %1.2f W",
                                gpu_power);
			info("###  - Peak GPU Power:                        %1.2f W",
				record->gpu_peak_power);
		    }
		}
	    }
        } else {
            info("%s", make_header("Monitoring Region POP Metrics"));
            info("### Name:                                     %s", record->name);
            info("###                        No data                        ###");
        }
    }
}

static void pop_metrics_to_json(FILE *out_file) {

    if (pop_metrics_records != NULL) {
        fprintf(out_file,
                    "  \"Application\": {\n");

        for (GSList *node = pop_metrics_records;
                node != NULL;
                node = node->next) {

            dlb_pop_metrics_t *record = node->data;

            fprintf(out_file,
                    "    \"%s\": {\n"
#define PRINT_FMT(var_name, c_type, json_name, fmt) \
                    "      \"" #json_name "\": " fmt ",\n"
#define PRINT_FMT_LAST(var_name, c_type, json_name, fmt) \
                    "      \"" #json_name "\": " fmt "\n"
                    FOR_DLB_POP_METRICS_FIELDS(PRINT_FMT, PRINT_FMT_LAST)
#undef PRINT_FMT
#undef PRINT_FMT_LAST
                    "    }%s\n",
                    record->name
#define PRINT_ARG(var_name, c_type, json_name, fmt) \
                    , record->var_name
                    FOR_DLB_POP_METRICS_FIELDS(PRINT_ARG, PRINT_ARG)
#undef PRINT_ARG
                    , node->next != NULL ? "," : "");
        }
        fprintf(out_file,
                    "  }");         /* no eol */
    }
}

static void pop_metrics_to_txt(FILE *out_file) {

    for (GSList *node = pop_metrics_records;
            node != NULL;
            node = node->next) {

        dlb_pop_metrics_t *record = node->data;

        if (record->elapsed_time > 0) {
            fprintf(out_file,
                    "%s\n"
                    "### Name:                                      %s\n"
                    "### Number of CPUs:                            %d\n"
                    "### Number of OpenMP threads:                  %d\n"
                    "### Number of MPI processes:                   %d\n"
                    "### Number of nodes:                           %d\n"
                    "### Number of GPUs:                            %d\n"
                    "### Cycles:                                    %.0f\n"
                    "### Instructions:                              %.0f\n"
                    "### Number of measurements:                    %"PRId64"\n"
                    "### Number of MPI calls:                       %"PRId64"\n"
                    "### Number of OpenMP parallel regions:         %"PRId64"\n"
                    "### Number of OpenMP explicit tasks:           %"PRId64"\n"
                    "### Number of GPU runtime calls:               %"PRId64"\n"
                    "### Elapsed Time (ns):                         %"PRId64"\n"
                    "### Useful Time (ns):                          %"PRId64"\n"
                    "### MPI Time (ns):                             %"PRId64"\n"
                    "### OpenMP Load Imbalance Time (ns):           %"PRId64"\n"
                    "### OpenMP Scheduling Time (ns):               %"PRId64"\n"
                    "### OpenMP Outside Parallel Time (ns):         %"PRId64"\n"
                    "### GPU Runtime Time (ns):                     %"PRId64"\n"
                    "### MPI time normalized at process level of\n"
                    "###     the process with the max non-MPI time: %.0f\n"
                    "### MPI time normalized at node level of\n"
                    "###     the process with the max non-MPI time: %.0f\n"
                    "### Device useful time:                        %"PRId64"\n"
                    "### Device communication time:                 %"PRId64"\n"
                    "### Device max useful time:                    %"PRId64"\n"
                    "### Device max active time:                    %"PRId64"\n"
                    "### CPU Energy (J):                            %.2f\n"
                    "### DRAM Energy (J):                           %.2f\n"
                    "### Node Energy (J):                           %.2f\n"
                    "### Peak Node Power (W):                       %.2f\n"
                    "### GPU Energy (J):                            %.2f\n"
                    "### Peak GPU Power (W)                         %.2f\n"
                    "### --- Host metrics ---\n"
                    "### Parallel efficiency:                       %.2f\n"
                    "### MPI Parallel efficiency:                   %.2f\n"
                    "###   - MPI Communication efficiency:          %.2f\n"
                    "###   - MPI Load Balance:                      %.2f\n"
                    "###       - MPI Load Balance in:               %.2f\n"
                    "###       - MPI Load Balance out:              %.2f\n"
                    "### OpenMP Parallel efficiency:                %.2f\n"
                    "###   - OpenMP Load Balance:                   %.2f\n"
                    "###   - OpenMP Scheduling efficiency:          %.2f\n"
                    "###   - OpenMP Coverage efficiency:            %.2f\n"
                    "### Device Offload efficiency:                 %.2f\n"
                    "### --- Device metrics ---\n"
                    "### Device Parallel efficiency:                %.2f\n"
                    "###   - Device Load Balance:                   %.2f\n"
                    "###   - Device Communication efficiency:       %.2f\n"
                    "###   - Device Orchestration efficiency:       %.2f\n",
                    make_header("Monitoring Region POP Metrics"),
                    record->name,
                    record->num_cpus,
                    record->num_omp_threads,
                    record->num_mpi_ranks,
                    record->num_nodes,
                    record->num_gpus,
                    record->cycles,
                    record->instructions,
                    record->num_measurements,
                    record->num_mpi_calls,
                    record->num_omp_parallels,
                    record->num_omp_tasks,
                    record->num_gpu_runtime_calls,
                    record->elapsed_time,
                    record->useful_time,
                    record->mpi_time,
                    record->omp_load_imbalance_time,
                    record->omp_scheduling_time,
                    record->omp_outside_parallel_time,
                    record->gpu_runtime_time,
                    record->min_mpi_normd_proc,
                    record->min_mpi_normd_node,
                    record->gpu_useful_time,
                    record->gpu_communication_time,
                    record->max_gpu_useful_time,
                    record->max_gpu_active_time,
                    record->cpu_energy,
                    record->dram_energy,
                    record->node_energy,
                    record->node_peak_power,
                    record->gpu_energy,
                    record->gpu_peak_power,
                    record->parallel_efficiency,
                    record->mpi_parallel_efficiency,
                    record->mpi_communication_efficiency,
                    record->mpi_load_balance,
                    record->mpi_load_balance_in,
                    record->mpi_load_balance_out,
                    record->omp_parallel_efficiency,
                    record->omp_load_balance,
                    record->omp_scheduling_efficiency,
                    record->omp_coverage_efficiency,
                    record->device_offload_efficiency,
                    record->gpu_parallel_efficiency,
                    record->gpu_load_balance,
                    record->gpu_communication_efficiency,
                    record->gpu_orchestration_efficiency
                );
        } else {
            fprintf(out_file,
                    "%s\n"
                    "### Name:                                     %s\n"
                    "###                        No data                        ###\n",
                    make_header("Monitoring Region POP Metrics"),
                    record->name);
        }
    }
}

static const char* pop_metrics_csv_schema =
        "name,"
#define PRINT_FMT(var_name, c_type, json_name, fmt) \
        #json_name ","
#define PRINT_FMT_LAST(var_name, c_type, json_name, fmt) \
        #json_name
        FOR_DLB_POP_METRICS_FIELDS(PRINT_FMT, PRINT_FMT_LAST);
#undef PRINT_FMT
#undef PRINT_FMT_LAST

static void pop_metrics_to_csv(FILE *out_file, bool append) {

    if (pop_metrics_records == NULL) return;

    if (!append) {
        /* Print header */
        fprintf(out_file, "%s\n", pop_metrics_csv_schema);
    }

    for (GSList *node = pop_metrics_records;
            node != NULL;
            node = node->next) {

        dlb_pop_metrics_t *record = node->data;

        fprintf(out_file,
                "\"%s\","
#define PRINT_FMT(var_name, c_type, json_name, fmt) \
                fmt ","
#define PRINT_FMT_LAST(var_name, c_type, json_name, fmt) \
                fmt "\n"
                FOR_DLB_POP_METRICS_FIELDS(PRINT_FMT, PRINT_FMT_LAST)
#undef PRINT_FMT
#undef PRINT_FMT_LAST
                , record->name
#define PRINT_ARG(var_name, c_type, json_name, fmt) \
                , record->var_name
                FOR_DLB_POP_METRICS_FIELDS(PRINT_ARG, PRINT_ARG)
#undef PRINT_ARG
            );
    }
}

static void pop_metrics_finalize(void) {

    /* Free every record data */
    for (GSList *node = pop_metrics_records;
            node != NULL;
            node = node->next) {

        dlb_pop_metrics_t *record = node->data;
        free(record);
    }

    /* Free list */
    g_slist_free(pop_metrics_records);
    pop_metrics_records = NULL;
}


/*********************************************************************************/
/*    Node                                                                       */
/*********************************************************************************/

static GSList *node_records = NULL;

void talp_output_record_node(const node_record_t *node_record) {

    int nelems = node_record->nelems;

    /* Allocate new record */
    size_t process_records_size = sizeof(process_in_node_record_t) * nelems;
    size_t node_record_size = sizeof(node_record_t) + process_records_size;
    node_record_t *new_record = malloc(node_record_size);

    /* Memcpy the entire struct */
    memcpy(new_record, node_record, node_record_size);

    /* Insert to list */
    node_records = g_slist_prepend(node_records, new_record);
}

static void node_print(void) {

    for (GSList *node = node_records;
            node != NULL;
            node = node->next) {

        node_record_t *node_record = node->data;

        info(" |----------------------------------------------------------|");
        info(" |                  Extended Report Node %4d               |",
                node_record->node_id);
        info(" |----------------------------------------------------------|");
        info(" |  Process   |     Useful Time      |       MPI Time       |");
        info(" |------------|----------------------|----------------------|");

        for (int i = 0; i < node_record->nelems; ++i) {
            info(" | %-10d | %18e s | %18e s |",
                    node_record->processes[i].pid,
                    nsecs_to_secs(node_record->processes[i].useful_time),
                    nsecs_to_secs(node_record->processes[i].mpi_time));
            info(" |------------|----------------------|----------------------|");
        }

        if (node_record->nelems > 0) {
            info(" |------------|----------------------|----------------------|");
            info(" | %-10s | %18e s | %18e s |", "Node Avg",
                    nsecs_to_secs(node_record->avg_useful_time),
                    nsecs_to_secs(node_record->avg_mpi_time));
            info(" |------------|----------------------|----------------------|");
            info(" | %-10s | %18e s | %18e s |", "Node Max",
                    nsecs_to_secs(node_record->max_useful_time),
                    nsecs_to_secs(node_record->max_mpi_time));
            info(" |------------|----------------------|----------------------|");
        }
    }
}

static void node_to_json(FILE *out_file) {

    if (node_records == NULL) return;

    /* If there are pop_metrics, append to the existing dictionary */
    if (pop_metrics_records != NULL) {
        fprintf(out_file,",\n");
    }

    fprintf(out_file,
                "  \"node\": [\n");

    for (GSList *node = node_records;
            node != NULL;
            node = node->next) {

        node_record_t *node_record = node->data;

        fprintf(out_file,
                "    {\n"
                "      \"id\": \"%d\",\n"
                "      \"process\": [\n",
                node_record->node_id);

        for (int i = 0; i < node_record->nelems; ++i) {
            fprintf(out_file,
                "        {\n"
                "          \"id\": %d,\n"
                "          \"usefulTime\": %"PRId64",\n"
                "          \"mpiTime\": %"PRId64"\n"
                "        }%s\n",
                node_record->processes[i].pid,
                node_record->processes[i].useful_time,
                node_record->processes[i].mpi_time,
                i+1 < node_record->nelems ? "," : "");
        }

        fprintf(out_file,
                "      ],\n"
                "      \"nodeAvg\": {\n"
                "        \"usefulTime\": %"PRId64",\n"
                "        \"mpiTime\": %"PRId64"\n"
                "      },\n"
                "      \"nodeMax\": {\n"
                "        \"usefulTime\": %"PRId64",\n"
                "        \"mpiTime\": %"PRId64"\n"
                "      }\n"
                "    }%s\n",
                node_record->avg_useful_time,
                node_record->avg_mpi_time,
                node_record->max_useful_time,
                node_record->max_mpi_time,
                node->next != NULL ? "," : "");
    }
    fprintf(out_file,
                "  ]");         /* no eol */
}

static void node_to_csv(FILE *out_file, bool append) {

    if (node_records == NULL) return;

    if (!append) {
        /* Print header */
        fprintf(out_file,
                "NodeId,"
                "ProcessId,"
                "ProcessUsefulTime,"
                "ProcessMPITime,"
                "NodeAvgUsefulTime,"
                "NodeAvgMPITime,"
                "NodeMaxUsefulTime,"
                "NodeMaxMPITime\n");
    }

    for (GSList *node = node_records;
            node != NULL;
            node = node->next) {

        node_record_t *node_record = node->data;

        for (int i = 0; i < node_record->nelems; ++i) {
            fprintf(out_file,
                    "%d,"           /* NodeId */
                    "%d,"           /* ProcessId */
                    "%"PRId64","    /* ProcessUsefulTime */
                    "%"PRId64","    /* ProcessMPITime */
                    "%"PRId64","    /* NodeAvgUsefulTime */
                    "%"PRId64","    /* NodeAvgMPITime*/
                    "%"PRId64","    /* NodeMaxUsefulTime */
                    "%"PRId64"\n",  /* NodeMaxMPITime*/
                    node_record->node_id,
                    node_record->processes[i].pid,
                    node_record->processes[i].useful_time,
                    node_record->processes[i].mpi_time,
                    node_record->avg_useful_time,
                    node_record->avg_mpi_time,
                    node_record->max_useful_time,
                    node_record->max_mpi_time);

        }
    }
}

static void node_to_txt(FILE *out_file) {

    for (GSList *node = node_records;
            node != NULL;
            node = node->next) {

        node_record_t *node_record = node->data;

        fprintf(out_file,
                " |----------------------------------------------------------|\n"
                " |                  Extended Report Node %4d               |\n"
                " |----------------------------------------------------------|\n"
                " |  Process   |     Useful Time      |       MPI Time       |\n"
                " |------------|----------------------|----------------------|\n",
                node_record->node_id);

        for (int i = 0; i < node_record->nelems; ++i) {
            fprintf(out_file,
                " | %-10d | %18e s | %18e s |\n"
                " |------------|----------------------|----------------------|\n",
                node_record->processes[i].pid,
                nsecs_to_secs(node_record->processes[i].useful_time),
                nsecs_to_secs(node_record->processes[i].mpi_time));
        }

        if (node_record->nelems > 0) {
            fprintf(out_file,
                " |------------|----------------------|----------------------|\n"
                " | %-10s | %18e s | %18e s |\n"
                " |------------|----------------------|----------------------|\n"
                " | %-10s | %18e s | %18e s |\n"
                " |------------|----------------------|----------------------|\n",
                    "Node Avg",
                    nsecs_to_secs(node_record->avg_useful_time),
                    nsecs_to_secs(node_record->avg_mpi_time),
                    "Node Max",
                    nsecs_to_secs(node_record->max_useful_time),
                    nsecs_to_secs(node_record->max_mpi_time));
        }
    }
}

static void node_finalize(void) {

    /* Free every record data */
    for (GSList *node = node_records;
            node != NULL;
            node = node->next) {

        node_record_t *record = node->data;
        free(record);
    }

    /* Free list */
    g_slist_free(node_records);
    node_records = NULL;
}


/*********************************************************************************/
/*    Process                                                                    */
/*********************************************************************************/

typedef struct region_record_t {
    char name[DLB_MONITOR_NAME_MAX];
    int num_mpi_ranks;
    process_record_t process_records[];
} region_record_t;

static GSList *region_records = NULL;

void talp_output_record_process(const char *region_name,
        const process_record_t *process_record, int num_mpi_ranks) {

    int rank = process_record->rank;
    if (num_mpi_ranks < 1) {
        /* special value to dissociate record->rank if the argument has a
         * proper value but still we're only recording one element.
         * (usually the case if --talp-partial-output) */
        num_mpi_ranks = 1;
        rank = 0;
    }

    region_record_t *region_record = NULL;

    /* Find region or allocate new one */
    for (GSList *node = region_records;
            node != NULL;
            node = node->next) {

        region_record_t *record = node->data;
        if (strcmp(record->name, region_name) == 0) {
            region_record = record;
            break;
        }
    }

    /* Allocate if not found */
    if (region_record == NULL) {
        /* Allocate and initialize new region */
        size_t region_record_size = sizeof(region_record_t) +
            sizeof(process_record_t) * num_mpi_ranks;
        region_record = malloc(region_record_size);
        *region_record = (const region_record_t) {
            .num_mpi_ranks = num_mpi_ranks,
        };
        snprintf(region_record->name, DLB_MONITOR_NAME_MAX, "%s",
                region_name);

        /* Insert to list */
        region_records = g_slist_prepend(region_records, region_record);
    }

    /* Copy process_record */
    ensure(rank < num_mpi_ranks, "Wrong rank number in %s", __func__);
    memcpy(&region_record->process_records[rank], process_record, sizeof(process_record_t));
}

static void process_print(void) {

    for (GSList *node = region_records;
            node != NULL;
            node = node->next) {

        region_record_t *region_record = node->data;

        for (int i = 0; i < region_record->num_mpi_ranks; ++i) {

            process_record_t *process_record = &region_record->process_records[i];

            info("%s", make_header("Monitoring Region Summary"));
            info("### Name:                                     %s",
                    region_record->name);
            info("### Process:                                  %d (%s)",
                    process_record->pid, process_record->hostname);
            info("### Rank:                                     %d",
                    process_record->rank);
            info("### CpuSet:                                   %s",
                    process_record->cpuset);
            info("### Elapsed time:                             %"PRId64" ns",
                    process_record->monitor.elapsed_time);
            info("### Useful time:                              %"PRId64" ns",
                    process_record->monitor.useful_time);
            if (process_record->monitor.mpi_time > 0) {
                info("### Not useful MPI:                           %"PRId64" ns",
                        process_record->monitor.mpi_time);
            }
            if (process_record->monitor.mpi_worker_idle_time > 0) {
                info("### Not useful MPI in worker threads:         %"PRId64" ns",
                        process_record->monitor.mpi_worker_idle_time);
            }
            if (process_record->monitor.omp_load_imbalance_time > 0
                    || process_record->monitor.omp_scheduling_time > 0
                    || process_record->monitor.omp_outside_parallel_time > 0) {
                info("### Not useful OMP Load Imbalance:            %"PRId64" ns",
                        process_record->monitor.omp_load_imbalance_time);
                info("### Not useful OMP Scheduling:                %"PRId64" ns",
                        process_record->monitor.omp_scheduling_time);
                info("### Not useful OMP outside parallel:          %"PRId64" ns",
                        process_record->monitor.omp_outside_parallel_time);
            }
            if (process_record->monitor.gpu_runtime_time > 0) {
                info("### Not useful GPU runtime:                   %"PRId64" ns",
                        process_record->monitor.gpu_runtime_time);
                info("### Device useful time:                       %"PRId64" ns",
                        process_record->monitor.gpu_useful_time);
                info("### Device communication time:                %"PRId64" ns",
                        process_record->monitor.gpu_communication_time);
            }
            if (process_record->monitor.instructions > 0
                    && process_record->monitor.cycles > 0) {
                info("### IPC :                                     %.2f",
                        (float)process_record->monitor.instructions
                        / process_record->monitor.cycles);
            }
        }
    }
}

static void process_to_json(FILE *out_file) {

    if (region_records == NULL) return;

    /* If there are pop_metrics or node_metrics, append to the existing dictionary */
    if (pop_metrics_records != NULL
            || node_records != NULL) {
        fprintf(out_file,",\n");
    }

    fprintf(out_file,
                "  \"Process\": {\n");

    for (GSList *node = region_records;
            node != NULL;
            node = node->next) {

        region_record_t *region_record = node->data;

        fprintf(out_file,
                "    \"%s\": [\n",
                region_record->name);

        for (int i = 0; i < region_record->num_mpi_ranks; ++i) {

            process_record_t *process_record = &region_record->process_records[i];

            fprintf(out_file,
                "      {\n"
                "        \"rank\": %d,\n"
                "        \"pid\": %d,\n"
                "        \"nodeId\": %d,\n"
                "        \"hostname\": \"%s\",\n"
                "        \"cpuset\": %s,\n"
#define PRINT_FMT(var_name, c_type, json_name, fmt) \
                "        \"" #json_name "\": " fmt ",\n"
#define PRINT_FMT_LAST(var_name, c_type, json_name, fmt) \
                "        \"" #json_name "\": " fmt "\n"
                FOR_DLB_MONITOR_PRINTABLE_FIELDS(PRINT_FMT, PRINT_FMT_LAST)
#undef PRINT_FMT
#undef PRINT_FMT_LAST
                "      }%s\n",
                process_record->rank,
                process_record->pid,
                process_record->node_id,
                process_record->hostname,
                process_record->cpuset_quoted,
#define PRINT_ARG(var_name, c_type, json_name, fmt) \
                process_record->monitor.var_name,
                FOR_DLB_MONITOR_PRINTABLE_FIELDS(PRINT_ARG, PRINT_ARG)
#undef PRINT_ARG
                i + 1 < region_record->num_mpi_ranks ? "," : "");
        }
        fprintf(out_file,
                "    ]%s\n",
                node->next != NULL ? "," : "");
    }
    fprintf(out_file,
                "  }");         /* no eol */
}

static const char *process_csv_schema =
        "Region," "Rank," "PID," "NodeId," "Hostname," "CpuSet,"
#define PRINT_FMT(var_name, c_type, json_name, fmt) \
        #json_name ","
#define PRINT_FMT_LAST(var_name, c_type, json_name, fmt) \
        #json_name
        FOR_DLB_MONITOR_PRINTABLE_FIELDS(PRINT_FMT, PRINT_FMT_LAST);
#undef PRINT_FMT
#undef PRINT_FMT_LAST

static void process_to_csv(FILE *out_file, bool append) {

    if (region_records == NULL) return;

    if (!append) {
        /* Print header */
        fprintf(out_file, "%s\n", process_csv_schema);
    }

    for (GSList *node = region_records;
            node != NULL;
            node = node->next) {

        region_record_t *region_record = node->data;

        for (int i = 0; i < region_record->num_mpi_ranks; ++i) {

            process_record_t *process_record = &region_record->process_records[i];

            fprintf(out_file,
                    "%s,"           /* Region */
                    "%d,"           /* Rank */
                    "%d,"           /* PID */
                    "%d,"           /* NodeId */
                    "%s,"           /* Hostname */
                    "%s,"           /* CpuSet */
#define PRINT_FMT(var_name, c_type, json_name, fmt) \
                    fmt ","
#define PRINT_FMT_LAST(var_name, c_type, json_name, fmt) \
                    fmt "\n"
                    FOR_DLB_MONITOR_PRINTABLE_FIELDS(PRINT_FMT, PRINT_FMT_LAST)
#undef PRINT_FMT
#undef PRINT_FMT_LAST
                    , region_record->name
                    , process_record->rank
                    , process_record->pid
                    , process_record->node_id
                    , process_record->hostname
                    , process_record->cpuset_quoted
#define PRINT_ARG(var_name, c_type, json_name, fmt) \
                    , process_record->monitor.var_name
                    FOR_DLB_MONITOR_PRINTABLE_FIELDS(PRINT_ARG, PRINT_ARG)
#undef PRINT_ARG
                    );
        }
    }
}

static void process_to_txt(FILE *out_file) {

    for (GSList *node = region_records;
            node != NULL;
            node = node->next) {

        region_record_t *region_record = node->data;

        for (int i = 0; i < region_record->num_mpi_ranks; ++i) {

            process_record_t *process_record = &region_record->process_records[i];

            float ipc = process_record->monitor.cycles > 0
                ?  (float)process_record->monitor.instructions
                    / process_record->monitor.cycles
                : 0.0f;

            fprintf(out_file,
                    "%s\n"
                    "### Name:                                     %s\n"
                    "### Process:                                  %d (%s)\n"
                    "### Rank:                                     %d\n"
                    "### CpuSet:                                   %s\n"
                    "### Elapsed time:                             %"PRId64" ns\n"
                    "### Useful time:                              %"PRId64" ns\n"
                    "### Not useful MPI:                           %"PRId64" ns\n"
                    "### Not useful MPI in worker threads:         %"PRId64" ns\n"
                    "### Not useful OMP Load Imbalance:            %"PRId64" ns\n"
                    "### Not useful OMP Scheduling:                %"PRId64" ns\n"
                    "### Not useful OMP outside parallel:          %"PRId64" ns\n"
                    "### Not useful GPU runtime:                   %"PRId64" ns\n"
                    "### Device useful time:                       %"PRId64" ns\n"
                    "### Device communication time:                %"PRId64" ns\n"
                    "### IPC:                                      %.2f\n",
                    make_header("Monitoring Region Summary"),
                    region_record->name,
                    process_record->pid, process_record->hostname,
                    process_record->rank,
                    process_record->cpuset,
                    process_record->monitor.elapsed_time,
                    process_record->monitor.useful_time,
                    process_record->monitor.mpi_time,
                    process_record->monitor.mpi_worker_idle_time,
                    process_record->monitor.omp_load_imbalance_time,
                    process_record->monitor.omp_scheduling_time,
                    process_record->monitor.omp_outside_parallel_time,
                    process_record->monitor.gpu_runtime_time,
                    process_record->monitor.gpu_useful_time,
                    process_record->monitor.gpu_communication_time,
                    ipc);
        }
    }
}

static void process_finalize(void) {

    /* Free every record data */
    for (GSList *node = region_records;
            node != NULL;
            node = node->next) {

        region_record_t *record = node->data;
        free(record);
    }

    /* Free list */
    g_slist_free(region_records);
    region_records = NULL;
}


/*********************************************************************************/
/*    TALP Common                                                                */
/*********************************************************************************/
typedef struct TALPCommonRecord {
    char *dlb_version;      // Version X.Y.Z[-#-hash]
    char *time_of_creation; // ISO 8601 string
} talp_common_record_t;
static talp_common_record_t common_record;

static bool use_fixed_metadata = false;

static void talp_output_record_common(void) {
    /* Initialize structure */
    if (!use_fixed_metadata) {
        time_t now = time(NULL);
        common_record = (const talp_common_record_t) {
            .dlb_version = PACKAGE_VERSION,
            .time_of_creation = get_iso_8601_string(localtime(&now)),
        };
    } else {
        common_record = (const talp_common_record_t) {
            .dlb_version = "<X.Y.Z>",
            .time_of_creation = "2000-01-01T00:00:00",
        };
    }
}

static void common_to_json(FILE *out_file) {
    fprintf(out_file,
                    "  \"dlbVersion\": \"%s\",\n"
                    "  \"jsonSchema\": \"%d\",\n"
                    "  \"dlbMonitorVersion\": \"%d\",\n"
                    "  \"dlbPOPMetricsVersion\": \"%d\",\n"
                    "  \"timestamp\": \"%s\",\n",
                common_record.dlb_version,
                (int)TALP_OUTPUT_JSON_SCHEMA_VERSION,
                (int)DLB_MONITOR_T_VERSION,
                (int)DLB_POP_METRICS_T_VERSION,
                common_record.time_of_creation);
}

static void common_to_txt(FILE *out_file) {

    fprintf(out_file,
            "%s\n"
            "### DLB Version:                   %s\n"
            "### Timestamp:                     %s\n",
            make_header("TALP Common Data"),
            common_record.dlb_version,
            common_record.time_of_creation);
}

static void common_finalize(void) {
    if (!use_fixed_metadata) {
        free(common_record.time_of_creation);
    }
}




/*********************************************************************************/
/*    TALP Resources                                                             */
/*********************************************************************************/
typedef struct TALPResourcesRecord {
    unsigned int num_cpus;
    unsigned int num_available_cpus;
    unsigned int num_nodes;
    unsigned int num_mpi_ranks;
    unsigned int num_gpus;
} talp_resources_record_t;
static talp_resources_record_t resources_record;

void talp_output_record_resources(int num_cpus, int num_available_cpus, int num_nodes,
        int num_mpi_ranks, int num_gpus) {

    resources_record = (const talp_resources_record_t) {
        .num_cpus = (unsigned int) num_cpus,
        .num_available_cpus = (unsigned int) num_available_cpus,
        .num_nodes = (unsigned int) num_nodes,
        .num_mpi_ranks = (unsigned int) num_mpi_ranks,
        .num_gpus = (unsigned int) num_gpus,
    };
}

static void resources_to_json(FILE *out_file) {
    fprintf(out_file,
                    "  \"resources\": {\n"
                    "    \"numCpus\": %u,\n"
                    "    \"numAvailableCpus\": %u,\n"
                    "    \"numNodes\": %u,\n"
                    "    \"numMpiRanks\": %u,\n"
                    "    \"numGpus\": %u\n"
                    "  },\n",
                resources_record.num_cpus,
                resources_record.num_available_cpus,
                resources_record.num_nodes,
                resources_record.num_mpi_ranks,
                resources_record.num_gpus);
}

static void resources_to_txt(FILE *out_file) {

    fprintf(out_file,
            "%s\n"
            "### Number of CPUs:                %u\n"
            "### Number of available CPUs:      %u\n"
            "### Number of Nodes:               %u\n"
            "### Number of MPI processes:       %u\n"
            "### Number of GPUs:                %u\n",
            make_header("TALP Resources"),
            resources_record.num_cpus,
            resources_record.num_available_cpus,
            resources_record.num_nodes,
            resources_record.num_mpi_ranks,
            resources_record.num_gpus);
}


/*********************************************************************************/
/*    TALP Process info                                                          */
/*********************************************************************************/

typedef struct talp_process_info_record_t {
    char hostname[HOST_NAME_MAX];
    pid_t pid;
} talp_process_info_record_t;

static talp_process_info_record_t process_info_record = {0};

void talp_output_record_process_info(void) {

    gethostname(process_info_record.hostname, HOST_NAME_MAX);
    process_info_record.pid = getpid();
}

static void process_info_to_json(FILE *out_file) {

    if (process_info_record.pid != 0) {
        fprintf(out_file,
                "  \"processInfo\": {\n"
                "    \"hostname\": \"%s\",\n"
                "    \"pid\": %d\n"
                "  },\n",
                process_info_record.hostname,
                process_info_record.pid);
    }
}

/*********************************************************************************/
/*    Helper functions                                                           */
/*********************************************************************************/

static void json_header(FILE *out_file) {
    fprintf(out_file, "{\n");
}

static void json_footer(FILE *out_file) {
    fprintf(out_file, "\n}\n");
}


/*********************************************************************************/
/*    Output directory/file logic                                                */
/*********************************************************************************/

// Helper: recursively create directories (mkdir -p equivalent)
static int mkdir_p(const char *path, mode_t mode) {
    char tmp[PATH_MAX];
    char *p = NULL;

    snprintf(tmp, sizeof(tmp), "%s", path);
    size_t len = strlen(tmp);
    if (len == 0) return -1;
    if (tmp[len - 1] == '/') {
        tmp[len - 1] = '\0';
    }

    for (p = tmp + 1; *p; p++) {
        if (*p == '/') {
            *p = '\0';
            if (mkdir(tmp, mode) != 0 && errno != EEXIST) {
                return -1;
            }
            *p = '/';
        }
    }

    if (mkdir(tmp, mode) != 0 && errno != EEXIST) {
        return -1;
    }

    return 0;
}

// open file for appending or writing, creating dirs as needed
static FILE *open_file_with_dirs(const char *filename, bool *append) {
    if (access(filename, F_OK) == 0) {
        FILE *f;
        if (append) {
            *append = true;
            f = fopen(filename, "a");
        } else {
            f = fopen(filename, "w");
        }
        if (!f) {
            warning("Cannot open existing file %s: %s", filename, strerror(errno));
        }
        return f;
    } else {
        // Ensure parent directories exist
        char pathbuf[PATH_MAX];
        snprintf(pathbuf, sizeof(pathbuf), "%s", filename);
        char *dir = dirname(pathbuf);

        if (mkdir_p(dir, 0755) != 0) {
            warning("Cannot create directory %s: %s", dir, strerror(errno));
            return NULL;
        }

        if (append) {
            *append = false;
        }
        FILE *f = fopen(filename, "w");
        if (!f) {
            warning("Cannot create file %s: %s", filename, strerror(errno));
        }
        return f;
    }
}

static char* find_old_schema_name(const char *filename) {

    size_t orig_len = strlen(filename);

    // We should have already checked this, but just in case
    if (orig_len < 4 || strncmp(&filename[orig_len - 4], ".csv", 4) != 0) {
        return NULL;
    }

    // Allocate enough for appending up to the following string:
    size_t max_extra_len = strlen(".old-schema.99");
    size_t len =
        orig_len +
        max_extra_len +
        1;

    char *out = malloc(len);

    for (int i = 1; i < 99; ++i) {
        snprintf(out, len,
            "%.*s.old-schema.%d.csv",
            (int)orig_len - 4,
            filename,
            i);

        if (access(out, F_OK) != 0) {
            return out;
        }
    }

    free(out);
    return NULL;
}

static void ensure_csv_schema(const char *filename, const char *schema) {

    if (access(filename, F_OK) != 0) return;

    FILE *f = fopen(filename, "r");
    if (!f) {
        warning("Cannot open %s: %s", filename, strerror(errno));
        return;
    }

    // max header is about 800 characters at the time of writing
    char header[2048];

    // read first line
    if (!fgets(header, sizeof(header), f)) {
        if (ferror(f)) {
            warning("Cannot read %s: %s",
                    filename, strerror(errno));
            fclose(f);
            return;
        }

        // Empty file: consider it an old/incompatible schema.
        header[0] = '\0';
    }

    fclose(f);

    // Remove CR/LF
    size_t len = strlen(header);
    while(len > 0
            && (header[len - 1] == '\n'
                || header[len - 1] == '\r')) {
        header[--len] = '\0';
    }

    if (strcmp(header, schema) == 0) {
        // same schema
        return;
    }

    char *old_schema_filename = find_old_schema_name(filename);
    if (old_schema_filename == NULL) {
        warning("Could not find a suitable old-schema name for %s\n", filename);
        return;
    }

    if (rename(filename, old_schema_filename) != 0) {
        warning("Cannot move %s to %s: %s", filename, old_schema_filename, strerror(errno));
    }

    warning("The CSV schema changed; the existing data was preserved as %s."
            " New data is being written to %s.\n",
            old_schema_filename, filename);

    free(old_schema_filename);
}

static inline void ensure_pop_metrics_csv_schema(const char *filename) {

    if (pop_metrics_records != NULL) {
        ensure_csv_schema(filename, pop_metrics_csv_schema);
    }
}

static inline void ensure_process_csv_schema(const char *filename) {

    if (region_records != NULL) {
        ensure_csv_schema(filename, process_csv_schema);
    }
}

/*********************************************************************************/
/*    Finalize                                                                   */
/*********************************************************************************/

static int warn_count = 0;
enum { MAX_DETAILED_WARNINGS = 10 };

static void sanitize_counter(const char *value_name, double *value, const char *region_name) {

    if (*value < 0) {
        if (warn_count < MAX_DETAILED_WARNINGS) {
            warning("Region '%s': counter '%s' had value '%f' (set to 0)",
                    region_name, value_name, *value);
        } else if (warn_count == MAX_DETAILED_WARNINGS) {
            warning("Further coefficient warnings suppressed (already reported %d).",
                    warn_count);
        }
        ++warn_count;
        *value = 0.0;
    }

}

static void sanitize_coefficient(const char *value_name, float *value, const char *region_name) {

    if (*value < -FLT_EPSILON || *value > 1.0f + FLT_EPSILON) {
        if (warn_count < MAX_DETAILED_WARNINGS) {
            warning("Region '%s': metric '%s' = %f is outside the allowed range"
                    " [0.0, 1.0]. If you think this is unexpected, please report"
                    " it to %s", region_name, value_name, *value, PACKAGE_BUGREPORT);
        } else if (warn_count == MAX_DETAILED_WARNINGS) {
            warning("Further coefficient warnings suppressed (already reported %d).",
                    warn_count);
        }
        ++warn_count;
    }
}

static void sanitize_records(void) {

    typedef struct {
        const char *name;
        size_t offset;
    } field_t;

    /* pop_metrics_records:
     *  - instructions and cycles need to be >= 0
     *  - computed efficiencies need to be [0.0, 1.0]
     */

    const field_t counters_fields[] = {
        { "cycles",                       offsetof(dlb_pop_metrics_t, cycles) },
        { "instructions",                 offsetof(dlb_pop_metrics_t, instructions) },
    };
    enum { COUNTERS_FIELDS_SIZE = sizeof(counters_fields)/sizeof(counters_fields[0]) };

    const field_t coeff_fields[] = {
        { "parallel_efficiency",          offsetof(dlb_pop_metrics_t, parallel_efficiency) },
        { "mpi_parallel_efficiency",      offsetof(dlb_pop_metrics_t, mpi_parallel_efficiency) },
        { "mpi_communication_efficiency", offsetof(dlb_pop_metrics_t, mpi_communication_efficiency) },
        { "mpi_load_balance",             offsetof(dlb_pop_metrics_t, mpi_load_balance) },
        { "mpi_load_balance_in",          offsetof(dlb_pop_metrics_t, mpi_load_balance_in) },
        { "mpi_load_balance_out",         offsetof(dlb_pop_metrics_t, mpi_load_balance_out) },
        { "omp_parallel_efficiency",      offsetof(dlb_pop_metrics_t, omp_parallel_efficiency) },
        { "omp_load_balance",             offsetof(dlb_pop_metrics_t, omp_load_balance) },
        { "omp_scheduling_efficiency",    offsetof(dlb_pop_metrics_t, omp_scheduling_efficiency) },
        { "omp_coverage_efficiency",      offsetof(dlb_pop_metrics_t, omp_coverage_efficiency) },
        { "device_offload_efficiency",    offsetof(dlb_pop_metrics_t, device_offload_efficiency) },
        { "gpu_parallel_efficiency",      offsetof(dlb_pop_metrics_t, gpu_parallel_efficiency) },
        { "gpu_load_balance",             offsetof(dlb_pop_metrics_t, gpu_load_balance) },
        { "gpu_communication_efficiency", offsetof(dlb_pop_metrics_t, gpu_communication_efficiency) },
        { "gpu_orchestration_efficiency", offsetof(dlb_pop_metrics_t, gpu_orchestration_efficiency) },
    };
    enum { COEFF_FIELDS_SIZE = sizeof(coeff_fields)/sizeof(coeff_fields[0]) };

    for (GSList *node = pop_metrics_records;
            node != NULL;
            node = node->next) {

        dlb_pop_metrics_t *record = node->data;

        for (size_t i = 0; i < COUNTERS_FIELDS_SIZE; ++i) {
            double *value = (double *)((char *)record + counters_fields[i].offset);
            sanitize_counter(counters_fields[i].name, value, record->name);
        }

        for (size_t i = 0; i < COEFF_FIELDS_SIZE; ++i) {
            float *value = (float *)((char *)record + coeff_fields[i].offset);
            sanitize_coefficient(coeff_fields[i].name, value, record->name);
        }
    }

    /* node_records: nothing to sanitize for now */

    /* region_records: */

    const field_t monitor_counters_fields[] = {
        { "cycles",                       offsetof(dlb_monitor_t, cycles) },
        { "instructions",                 offsetof(dlb_monitor_t, instructions) },
    };
    enum { MONITOR_COUNTERS_FIELDS_SIZE =
        sizeof(monitor_counters_fields)/sizeof(monitor_counters_fields[0]) };

    for (GSList *node = region_records;
            node != NULL;
            node = node->next) {

        region_record_t *region_record = node->data;

        for (int i = 0; i < region_record->num_mpi_ranks; ++i) {

            dlb_monitor_t *monitor = &region_record->process_records[i].monitor;

            for (size_t j = 0; j < MONITOR_COUNTERS_FIELDS_SIZE; ++j) {
                double *value = (double *)((char *)monitor + monitor_counters_fields[j].offset);
                sanitize_counter(counters_fields[i].name, value, monitor->name);
            }
        }
    }
}

/* Return an allocated string: base + "_%h_%p.partial" + extension */
static char *build_partial_template(const char *filename) {

    const char *dot = strrchr(filename, '.');
    size_t base_len = dot - filename;
    const char *ext = dot;

    ensure(dot != NULL, "expected filename with extension %s. Please report bug.", __func__);

    size_t len =
        base_len +
        strlen("_%h_%p.partial") +
        strlen(ext) +
        1;

    char *out = malloc(len);

    snprintf(out, len,
        "%.*s_%%h_%%p.partial%s",
        (int)base_len,
        filename,
        ext);

    return out;
}

/* Detect job ID across schedulers */
static const char *get_job_id(void) {

    const char *vars[] = {
        "SLURM_JOB_ID",
        "SLURM_JOBID",
        "FLUX_JOB_ID",
        "PBS_JOBID",
        "LSB_JOBID",
        "JOB_ID",
        NULL
    };

    for (int i = 0; vars[i]; i++) {
        const char *v = getenv(vars[i]);
        if (v && *v)
            return v;
    }

    return NULL;
}

/* Expands output file, e.g.: talp_%p.json -> talp_123.json */
static char *expand_output_filename(const char *template)
{
    if (strchr(template, '%') == NULL) return NULL;

    char hostname[HOST_NAME_MAX];
    gethostname(hostname, HOST_NAME_MAX);

    pid_t pid = getpid();
    char pid_buf[32];
    snprintf(pid_buf, sizeof(pid_buf), "%d", pid);

    const char *job = get_job_id();
    const char *job_str = job ? job : "0";

    size_t hst_len = strlen(hostname);
    size_t pid_len = strlen(pid_buf);
    size_t job_len = strlen(job_str);

    /* Compute output length */

    size_t out_len = 0;

    for (size_t i = 0; template[i]; i++) {
        if (template[i] == '%' && template[i+1]) {
            switch (template[i+1]) {
                case 'h':
                    out_len += hst_len;
                    i++;
                    continue;
                case 'p':
                    out_len += pid_len;
                    i++;
                    continue;
                case 'j':
                    out_len += job_len;
                    i++;
                    continue;
                case '%':
                    out_len += 1;
                    i++;
                    continue;
            }
        }
        out_len += 1;
    }

    if (out_len > PATH_MAX) return NULL;

    /* Fill buffer */

    char *output_filename = malloc(out_len + 1);
    if (!output_filename) return NULL;

    char *out = output_filename;

    for (size_t i = 0; template[i]; ++i) {
        if (template[i] == '%' && template[i+1]) {
            switch (template[i+1]) {
                case 'h':
                    memcpy(out, hostname, hst_len);
                    out += hst_len;
                    ++i;
                    continue;

                case 'p':
                    memcpy(out, pid_buf, pid_len);
                    out += pid_len;
                    ++i;
                    continue;

                case 'j':
                    memcpy(out, job_str, job_len);
                    out += job_len;
                    ++i;
                    continue;

                case '%':
                    *out++ = '%';
                    ++i;
                    continue;
            }
        }

        *out++ = template[i];
    }

    *out = '\0';

    return output_filename;
}

void talp_output_finalize(const char *output_file, bool partial_output) {

    /* Skip output if process has no data */
    if (pop_metrics_records == NULL
            && node_records == NULL
            && region_records == NULL) return;

    /* For efficiency when adding records, they are prepended to their respective lists.
     * Then, they are reversed here to print them in alphabetical order. */
    pop_metrics_records = g_slist_reverse(pop_metrics_records);
    node_records        = g_slist_reverse(node_records);
    region_records      = g_slist_reverse(region_records);

    /* Sanitize erroneous values */
    sanitize_records();

    talp_output_record_common();

    /* If the process has changed the locale, temporarily push the C locale to
     * print floats with the expected notation (a comma as a decimal separator
     * will break CSV and JSON files). The object associated with the locale
     * can be safely freed after it has been set. */
    locale_t new_locale = newlocale(LC_ALL, "C", 0);
    uselocale(new_locale);
    freelocale(new_locale);

    if (output_file == NULL) {
        /* No output file, just print all records */
        pop_metrics_print();
        node_print();
        process_print();
    } else {
        /* Check file extension */
        typedef enum Extension {
            EXT_JSON,
            EXT_XML,
            EXT_CSV,
            EXT_TXT,
        } extension_t;
        extension_t extension = EXT_TXT;
        const char *ext = strrchr(output_file, '.');
        if (ext != NULL) {
            if (strcmp(ext+1, "json") == 0) {
                extension = EXT_JSON;
            } else if (strcmp(ext+1, "xml") == 0) {
                extension = EXT_XML;
            } else if (strcmp(ext+1, "csv") == 0) {
                extension = EXT_CSV;
            }
        }

        /* Deprecation warning*/
        if(extension == EXT_XML){
            warning("Deprecated: The support for XML output is deprecated.");
        }

        /* Flag check */
        if (extension != EXT_JSON && partial_output) {
            warning("Option --talp-partial-output is only supported for JSON format."
                    " Disabling option");
            partial_output = false;
        }

        /* Obtain the real filename depending on whether output_file is a template,
         * or the user requested partial output */
        char *template = NULL;
        char *filename = NULL;

        if (partial_output) {
            template = build_partial_template(output_file);
        } else {
            template = strdup(output_file);
        }

        filename = expand_output_filename(template);

        if (filename != NULL) {
            output_file = filename;
        }

        free(template);

        /* Specific case where output file needs to be split */
        if (extension == EXT_CSV
                && !!(pop_metrics_records != NULL)
                    + !!(node_records != NULL)
                    + !!(region_records != NULL) > 1) {

            /* Length without extension */
            int filename_useful_len = ext - output_file;

            /* POP */
            if (pop_metrics_records != NULL) {
                const char *pop_ext = "-pop.csv";
                size_t pop_file_len = filename_useful_len + strlen(pop_ext) + 1;
                char *pop_filename = malloc(sizeof(char)*pop_file_len);
                sprintf(pop_filename, "%.*s%s", filename_useful_len, output_file, pop_ext);
                ensure_pop_metrics_csv_schema(pop_filename);
                bool append_to_csv;
                FILE *pop_file = open_file_with_dirs(pop_filename, &append_to_csv);
                if (pop_file) {
                    pop_metrics_to_csv(pop_file, append_to_csv);
                    fclose(pop_file);
                } else {
                    warning("Writing metrics to stdout instead:");
                    pop_metrics_to_csv(stdout, /* append: */ false);
                }
            }

            /* Node */
            if (node_records != NULL) {
                const char *node_ext = "-node.csv";
                size_t node_file_len = filename_useful_len + strlen(node_ext) + 1;
                char *node_filename = malloc(sizeof(char)*node_file_len);
                sprintf(node_filename, "%.*s%s", filename_useful_len, output_file, node_ext);
                bool append_to_csv;
                FILE *node_file = open_file_with_dirs(node_filename, &append_to_csv);
                if (node_file) {
                    node_to_csv(node_file, append_to_csv);
                    fclose(node_file);
                } else {
                    warning("Writing metrics to stdout instead:");
                    node_to_csv(stdout, /* append: */ false);
                }
            }

            /* Process */
            if (region_records != NULL) {
                const char *process_ext = "-process.csv";
                size_t process_file_len = filename_useful_len + strlen(process_ext) + 1;
                char *process_filename = malloc(sizeof(char)*process_file_len);
                sprintf(process_filename, "%.*s%s", filename_useful_len, output_file, process_ext);
                ensure_process_csv_schema(process_filename);
                bool append_to_csv;
                FILE *process_file = open_file_with_dirs(process_filename, &append_to_csv);
                if (process_file) {
                    process_to_csv(process_file, append_to_csv);
                    fclose(process_file);
                } else {
                    warning("Writing metrics to stdout instead:");
                    process_to_csv(stdout, /* append: */ false);
                }
            }
        }

        /* Write to file */
        else {
            /* If CSV, ensure that if the file is to be appended, belongs
             * to the current schema. */
            if (extension == EXT_CSV) {
                ensure_pop_metrics_csv_schema(output_file);
                ensure_process_csv_schema(output_file);
            }

            /* Open file */
            bool append_to_csv;
            FILE *out_file = open_file_with_dirs(output_file,
                    extension == EXT_CSV ? &append_to_csv : NULL);
            if (!out_file) {
                warning("Writing metrics to stdout instead:");
                out_file = stdout;
                append_to_csv = false;
            }

            /* Write records to file */
            switch(extension) {
                case EXT_JSON:
                    json_header(out_file);
                    common_to_json(out_file);
                    resources_to_json(out_file);
                    process_info_to_json(out_file);
                    pop_metrics_to_json(out_file);
                    node_to_json(out_file);
                    process_to_json(out_file);
                    json_footer(out_file);
                    break;
                case EXT_CSV:
                    pop_metrics_to_csv(out_file, append_to_csv);
                    node_to_csv(out_file, append_to_csv);
                    process_to_csv(out_file, append_to_csv);
                    break;
                case EXT_XML:
                case EXT_TXT:
                    common_to_txt(out_file);
                    resources_to_txt(out_file);
                    pop_metrics_to_txt(out_file);
                    node_to_txt(out_file);
                    process_to_txt(out_file);
                    break;
            }

            /* Close file */
            if (out_file != stdout) {
                fclose(out_file);
            }
        }

        if (filename != NULL) {
            free(filename);
            filename = NULL;
        }
    }

    // Restore locale
    uselocale(LC_GLOBAL_LOCALE);

    // De-allocate all records
    common_finalize();
    pop_metrics_finalize();
    node_finalize();
    process_finalize();
}

/* Testing */

void talp_output_testing_use_fixed_metadata(bool fixed) {
    use_fixed_metadata = fixed;
}
