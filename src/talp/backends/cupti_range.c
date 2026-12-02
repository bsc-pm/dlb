/*********************************************************************************/
/*  Copyright 2009-2026 Barcelona Supercomputing Center                          */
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

#include "talp/backends/cupti_range.h"

#ifdef HAVE_CUPTI_RANGE_PROFILER_API

#include "talp/backends/backend_utils.h"
#include "talp/backends/cupti_common.h"

#include <cupti.h>
#include <cupti_profiler_host.h>
#include <cupti_profiler_target.h>
#include <cupti_range_profiler.h>
#include <cupti_target.h>
#include <dlfcn.h>
#include <pthread.h>
#include <stdbool.h>


static const char *metrics[] = {
    "sm__cycles_active.avg",
    "sm__cycles_elapsed.avg",
    "sm__inst_executed.avg",
};
enum { num_metrics = sizeof(metrics) / sizeof(metrics[0]) };


/* --- CUDA driver entry points ------------------------------------------------ */

/*
 * CUDA driver entry points, resolved at runtime with dlsym instead of
 * linking against libcuda.
 *
 * Why: this plugin must load and work on machines where the driver is not
 * present (login nodes, CI, containers, CPU-only runs), and at build time
 * the real libcuda.so is often missing, with only the toolkit's stub
 * available.
 *
 * cuCtxPushCurrent/cuCtxPopCurrent are exported as *_v2 (that's what the
 * macros in cuda.h select), so those names are tried first.
 */
typedef CUresult (*drv_get_current_fn)(CUcontext *);
typedef CUresult (*drv_push_current_fn)(CUcontext);
typedef CUresult (*drv_pop_current_fn)(CUcontext *);

typedef struct cuda_driver_t {
    pthread_once_t      once;
    void               *handle;
    drv_get_current_fn  get_current;
    drv_push_current_fn push_current;
    drv_pop_current_fn  pop_current;
} cuda_driver_t;

static cuda_driver_t cuda_drv = { .once = PTHREAD_ONCE_INIT };

static void drv_init_once(void) {

    void *h = dlopen("libcuda.so.1", RTLD_LAZY | RTLD_LOCAL);
    if (h == NULL) return;

    drv_get_current_fn  get  = (drv_get_current_fn)dlsym(h, "cuCtxGetCurrent");
    drv_push_current_fn push = (drv_push_current_fn)dlsym(h, "cuCtxPushCurrent_v2");
    if (!push)          push = (drv_push_current_fn)dlsym(h, "cuCtxPushCurrent");
    drv_pop_current_fn  pop  = (drv_pop_current_fn)dlsym(h, "cuCtxPopCurrent_v2");
    if (!pop)           pop  = (drv_pop_current_fn)dlsym(h, "cuCtxPopCurrent");

    if (get && push && pop) {
        cuda_drv.handle       = h;
        cuda_drv.get_current  = get;
        cuda_drv.push_current = push;
        cuda_drv.pop_current  = pop;
    } else {
        dlclose(h);
    }
}

static void drv_finalize(void) {
    if (cuda_drv.handle != NULL) {
        cuda_drv.get_current = NULL;
        cuda_drv.push_current = NULL;
        cuda_drv.pop_current = NULL;
        dlclose(cuda_drv.handle);
        cuda_drv.handle = NULL;
    }
}

static bool lookup_driver_fns(void) {
    pthread_once(&cuda_drv.once, drv_init_once);
    return cuda_drv.handle != NULL;
}

/* --- Context State Management ------------------------------------------------ */

typedef enum {
    CTX_UNINITIALIZED = 0,
    CTX_STOPPED,
    CTX_STARTED,
    CTX_UNAVAILABLE,
} ctx_status_t;

typedef struct {
    CUcontext ctx;
    uint32_t device_id;
    CUpti_Profiler_Host_Object *host_object;
    CUpti_RangeProfiler_Object *range_profiler_object;
    uint8_t *config_image;
    size_t config_image_size;
    uint8_t *counter_data;
    size_t counter_data_size;
    ctx_status_t status;
    gpu_counters_t gpu_counters;
} ctx_profiling_state_t;

static bool range_profiler_initialized = false;
static ctx_profiling_state_t **ctx_table = NULL;
static int ctx_count = 0;
static int ctx_capacity = 0;
static pthread_mutex_t ctx_table_lock = PTHREAD_MUTEX_INITIALIZER;

static ctx_profiling_state_t *get_ctx_state(CUcontext ctx) {

    pthread_mutex_lock(&ctx_table_lock);

    for (int i = 0; i < ctx_count; ++i) {
        if (ctx_table[i]->ctx == ctx) {
            ctx_profiling_state_t *ctx_state = ctx_table[i];
            pthread_mutex_unlock(&ctx_table_lock);
            return ctx_state;
        }
    }

    if (ctx_count == ctx_capacity) {
        int new_capacity = ctx_capacity == 0 ? 8 : ctx_capacity * 2;
        void *p = realloc(ctx_table, sizeof(*ctx_table) * new_capacity);
        if (p == NULL) {
            PLUGIN_ERROR("realloc failed growing ctx_table (new capacity=%d)\n", new_capacity);
            pthread_mutex_unlock(&ctx_table_lock);
            return NULL;
        }
        ctx_table = p;
        ctx_capacity = new_capacity;
    }

    ctx_profiling_state_t *ctx_state = malloc(sizeof(*ctx_state));
    if (ctx_state == NULL) {
        PLUGIN_ERROR("malloc failed for a new ctx_profiling_state_t\n");
        pthread_mutex_unlock(&ctx_table_lock);
        return NULL;
    }
    *ctx_state = (ctx_profiling_state_t){
        .ctx = ctx,
    };
    ctx_table[ctx_count++] = ctx_state;

    pthread_mutex_unlock(&ctx_table_lock);

    return ctx_state;
}

// Called only once per context
static int range_profiler_init_ctx(ctx_profiling_state_t *ctx_state) {

    if (ctx_state->status != CTX_UNINITIALIZED) {
        return DLB_BACKEND_ERROR;
    }

    CHECK_CUPTI(cuptiGetDeviceId(ctx_state->ctx, &ctx_state->device_id));

    CUpti_Device_GetChipName_Params getChipNameParams = {
        .structSize = CUpti_Device_GetChipName_Params_STRUCT_SIZE,
        .deviceIndex = ctx_state->device_id,
    };
    CHECK_CUPTI(cuptiDeviceGetChipName(&getChipNameParams));

    // initialize host_object
    CUpti_Profiler_Host_Initialize_Params hostInitializeParams = {
        .structSize = CUpti_Profiler_Host_Initialize_Params_STRUCT_SIZE,
        .profilerType = CUPTI_PROFILER_TYPE_RANGE_PROFILER,
        .pChipName = getChipNameParams.pChipName,
    };
    CHECK_CUPTI(cuptiProfilerHostInitialize(&hostInitializeParams));

    ctx_state->host_object = hostInitializeParams.pHostObject;

    // config image
    CUpti_Profiler_Host_ConfigAddMetrics_Params configAddMetricsParams = {
        .structSize = CUpti_Profiler_Host_ConfigAddMetrics_Params_STRUCT_SIZE,
        .pHostObject = ctx_state->host_object,
        .ppMetricNames = metrics,
        .numMetrics = num_metrics,
    };
    CHECK_CUPTI(cuptiProfilerHostConfigAddMetrics(&configAddMetricsParams));

    CUpti_Profiler_Host_GetConfigImageSize_Params getConfigImageSizeParams = {
        .structSize = CUpti_Profiler_Host_GetConfigImageSize_Params_STRUCT_SIZE,
        .pHostObject = ctx_state->host_object,
    };
    CHECK_CUPTI(cuptiProfilerHostGetConfigImageSize(&getConfigImageSizeParams));

    ctx_state->config_image_size = getConfigImageSizeParams.configImageSize;
    ctx_state->config_image = malloc(ctx_state->config_image_size);

    CUpti_Profiler_Host_GetConfigImage_Params getConfigImageParams = {
        .structSize = CUpti_Profiler_Host_GetConfigImage_Params_STRUCT_SIZE,
        .pHostObject = ctx_state->host_object,
        .pConfigImage = ctx_state->config_image,
        .configImageSize = ctx_state->config_image_size,
    };
    CHECK_CUPTI(cuptiProfilerHostGetConfigImage(&getConfigImageParams));

    CUpti_Profiler_Host_GetNumOfPasses_Params getNumOfPassesParam = {
        .structSize = CUpti_Profiler_Host_GetNumOfPasses_Params_STRUCT_SIZE,
        .pConfigImage = ctx_state->config_image,
        .configImageSize = ctx_state->config_image_size,
    };
    CHECK_CUPTI(cuptiProfilerHostGetNumOfPasses(&getNumOfPassesParam));

    if (getNumOfPassesParam.numOfPasses != 1) {
        PLUGIN_ERROR("numOfPasses: %zu > 1. Please report bug.\n", getNumOfPassesParam.numOfPasses);
    }

    // enable and initialize range_profiler_object
    CUpti_RangeProfiler_Enable_Params enableRangeProfiler = {
        .structSize = CUpti_RangeProfiler_Enable_Params_STRUCT_SIZE,
        .ctx = ctx_state->ctx,
    };
    CHECK_CUPTI(cuptiRangeProfilerEnable(&enableRangeProfiler));

    ctx_state->range_profiler_object = enableRangeProfiler.pRangeProfilerObject;

    // data image
    CUpti_RangeProfiler_GetCounterDataSize_Params getCounterDataSizeParams = {
        .structSize = CUpti_RangeProfiler_GetCounterDataSize_Params_STRUCT_SIZE,
        .pRangeProfilerObject = ctx_state->range_profiler_object,
        .pMetricNames = metrics,
        .numMetrics = num_metrics,
        .maxNumOfRanges = 1,
        .maxNumRangeTreeNodes = 1,
    };
    CHECK_CUPTI(cuptiRangeProfilerGetCounterDataSize(&getCounterDataSizeParams));

    ctx_state->counter_data_size = getCounterDataSizeParams.counterDataSize;
    ctx_state->counter_data = malloc(ctx_state->counter_data_size);

    CUpti_RangeProfiler_CounterDataImage_Initialize_Params initializeCounterDataImageParams = {
        .structSize = CUpti_RangeProfiler_CounterDataImage_Initialize_Params_STRUCT_SIZE,
        .pRangeProfilerObject = ctx_state->range_profiler_object,
        .pCounterData = ctx_state->counter_data,
        .counterDataSize = ctx_state->counter_data_size,
    };
    CHECK_CUPTI(cuptiRangeProfilerCounterDataImageInitialize(&initializeCounterDataImageParams));

    // set config
    CUpti_RangeProfiler_SetConfig_Params setConfigParams = {
        .structSize = CUpti_RangeProfiler_SetConfig_Params_STRUCT_SIZE,
        .pRangeProfilerObject = ctx_state->range_profiler_object,
        .pConfig = ctx_state->config_image,
        .configSize = ctx_state->config_image_size,
        .pCounterDataImage = ctx_state->counter_data,
        .counterDataImageSize = ctx_state->counter_data_size,
        .range = CUPTI_UserRange,
        .replayMode = CUPTI_UserReplay,
        .maxRangesPerPass = 1,
        .numNestingLevels = 1,
        .minNestingLevel = 1,
        .passIndex = 0,
        .targetNestingLevel = 1,
    };
    CHECK_CUPTI(cuptiRangeProfilerSetConfig(&setConfigParams));

    ctx_state->status = CTX_STOPPED;

    return DLB_BACKEND_SUCCESS;
}


static int range_profiler_start_ctx_locked(ctx_profiling_state_t *ctx_state) {

    if (ctx_state->status == CTX_UNINITIALIZED) {
        range_profiler_init_ctx(ctx_state);
    } else {
        CUpti_RangeProfiler_CounterDataImage_Initialize_Params initializeCounterDataImageParams = {
            .structSize = CUpti_RangeProfiler_CounterDataImage_Initialize_Params_STRUCT_SIZE,
            .pRangeProfilerObject = ctx_state->range_profiler_object,
            .pCounterData = ctx_state->counter_data,
            .counterDataSize = ctx_state->counter_data_size,
        };
        CHECK_CUPTI(cuptiRangeProfilerCounterDataImageInitialize(&initializeCounterDataImageParams));
    }

    // Start
    CUpti_RangeProfiler_Start_Params startRangeProfiler = {
        .structSize = CUpti_RangeProfiler_Start_Params_STRUCT_SIZE,
        .pRangeProfilerObject = ctx_state->range_profiler_object,
    };
    CUptiResult ret = cuptiRangeProfilerStart(&startRangeProfiler);
    if (ret == CUPTI_ERROR_HARDWARE_BUSY) {
        /* Another process is profiling this GPU. Safe to ignore. */
        ctx_state->status = CTX_UNAVAILABLE;
        PLUGIN_WARNING("device %u: GPU counters unavailable in this process"
                " (hardware busy), skipping.\n", ctx_state->device_id);
        return DLB_BACKEND_ERROR;
    }
    else if (ret != CUPTI_SUCCESS) {
        const char *error_string;
        cuptiGetResultString(ret, &error_string);
        PLUGIN_ERROR(
                "%s:%d: Function %s failed with error (%d): %s.\n",
                __FILE__, __LINE__, "cuptiRangeProfilerStart", ret, error_string);

        return DLB_BACKEND_ERROR;
    }

    CHECK_CUPTI(cuptiRangeProfilerStart(&startRangeProfiler));

    // Push range
    CUpti_RangeProfiler_PushRange_Params pushRangeParams = {
        .structSize = CUpti_RangeProfiler_PushRange_Params_STRUCT_SIZE,
        .pRangeProfilerObject = ctx_state->range_profiler_object,
        .pRangeName = "Global",
    };
    CHECK_CUPTI(cuptiRangeProfilerPushRange(&pushRangeParams));

    ctx_state->status = CTX_STARTED;

    return DLB_BACKEND_SUCCESS;
}

static int range_profiler_start_ctx(ctx_profiling_state_t *ctx_state) {

    bool pushed = false;
    CUcontext prev = NULL;
    cuda_drv.get_current(&prev);
    if (prev != ctx_state->ctx) {
        if (cuda_drv.push_current(ctx_state->ctx) != CUDA_SUCCESS) {
            return DLB_BACKEND_ERROR;
        }
        pushed = true;
    }

    int ret = range_profiler_start_ctx_locked(ctx_state);

    if (pushed) {
        CUcontext dummy;
        cuda_drv.pop_current(&dummy);
    }

    return ret;
}

static int range_profiler_stop_ctx(ctx_profiling_state_t *ctx_state) {

    if (ctx_state->status != CTX_STARTED) return DLB_BACKEND_SUCCESS;

    // pop range
    CUpti_RangeProfiler_PopRange_Params popRangeParams = {
        .structSize = CUpti_RangeProfiler_PopRange_Params_STRUCT_SIZE,
        .pRangeProfilerObject = ctx_state->range_profiler_object,
    };
    CHECK_CUPTI(cuptiRangeProfilerPopRange(&popRangeParams));

    // stop
    CUpti_RangeProfiler_Stop_Params stopRangeProfiler = {
        .structSize = CUpti_RangeProfiler_Stop_Params_STRUCT_SIZE,
        .pRangeProfilerObject = ctx_state->range_profiler_object,
    };
    CHECK_CUPTI(cuptiRangeProfilerStop(&stopRangeProfiler));

    // decode
    CUpti_RangeProfiler_DecodeData_Params decodeDataParams = {
        .structSize = CUpti_RangeProfiler_DecodeData_Params_STRUCT_SIZE,
        .pRangeProfilerObject = ctx_state->range_profiler_object,
    };
    CHECK_CUPTI(cuptiRangeProfilerDecodeData(&decodeDataParams));

    double metric_values[num_metrics];
    CUpti_Profiler_Host_EvaluateToGpuValues_Params evalauateToGpuValuesParams  = {
        .structSize = CUpti_Profiler_Host_EvaluateToGpuValues_Params_STRUCT_SIZE,
        .pHostObject = ctx_state->host_object,
        .pCounterDataImage = ctx_state->counter_data,
        .counterDataImageSize = ctx_state->counter_data_size,
        .ppMetricNames = metrics,
        .numMetrics = num_metrics,
        .rangeIndex = 0,
        .pMetricValues = metric_values,
    };
    CHECK_CUPTI(cuptiProfilerHostEvaluateToGpuValues(&evalauateToGpuValuesParams));

    // The output metric_values array keeps the same order as the input metrics
    ctx_state->gpu_counters.cycles_active += metric_values[0];
    ctx_state->gpu_counters.cycles_elapsed += metric_values[1];
    ctx_state->gpu_counters.instructions += metric_values[2];

    ctx_state->status = CTX_STOPPED;

    return DLB_BACKEND_SUCCESS;
}

// Called only once per context
static int range_profiler_finalize_ctx(ctx_profiling_state_t *ctx_state) {

    if (ctx_state->status == CTX_UNINITIALIZED) return DLB_BACKEND_SUCCESS;

    range_profiler_stop_ctx(ctx_state);

    CUpti_RangeProfiler_Disable_Params disableRangeProfiler = {
        .structSize = CUpti_RangeProfiler_Disable_Params_STRUCT_SIZE,
        .pRangeProfilerObject = ctx_state->range_profiler_object,
    };
    CHECK_CUPTI(cuptiRangeProfilerDisable(&disableRangeProfiler));

    CUpti_Profiler_Host_Deinitialize_Params deinitializeParams = {
        .structSize = CUpti_Profiler_Host_Deinitialize_Params_STRUCT_SIZE,
        .pHostObject = ctx_state->host_object,
    };
    CHECK_CUPTI(cuptiProfilerHostDeinitialize(&deinitializeParams));

    free(ctx_state->config_image);
    free(ctx_state->counter_data);

    ctx_state->status = CTX_UNINITIALIZED;

    return DLB_BACKEND_SUCCESS;
}

void range_profiler_ctx_created(CUcontext ctx) {

    if (!range_profiler_initialized) return;

    if (!lookup_driver_fns()) {
        PLUGIN_WARNING("CUDA driver symbols not found, cannot start range profiler\n");
        return;
    }

    ctx_profiling_state_t *ctx_state = get_ctx_state(ctx);
    if (ctx_state == NULL) {
        PLUGIN_ERROR("Bad ctx %p\n", ctx);
        return;
    }

    range_profiler_start_ctx(ctx_state);
}

void range_profiler_ctx_destroying(CUcontext ctx) {

    if (!range_profiler_initialized) return;

    ctx_profiling_state_t *ctx_state = get_ctx_state(ctx);
    if (ctx_state == NULL) {
        PLUGIN_ERROR("Bad ctx %p\n", ctx);
        return;
    }

    range_profiler_finalize_ctx(ctx_state);
}

void range_profiler_collect_counters(gpu_counters_t *counters_out, size_t capacity) {

    if (!range_profiler_initialized) return;

    pthread_mutex_lock(&ctx_table_lock);
    for (int i = 0; i < ctx_count; ++i) {
        ctx_profiling_state_t *ctx_state = ctx_table[i];
        uint32_t id = ctx_state->device_id;

        if (id >= capacity) continue;
        if (ctx_state->status == CTX_UNAVAILABLE) continue;

        bool was_started = ctx_state->status == CTX_STARTED;
        if (was_started) {
            range_profiler_stop_ctx(ctx_state);
        }

        counters_out[id] = ctx_state->gpu_counters;
        ctx_state->gpu_counters = (gpu_counters_t){0};

        if (was_started) {
            range_profiler_start_ctx(ctx_state);
        }
    }
    pthread_mutex_unlock(&ctx_table_lock);
}

void range_profiler_init(void) {
    range_profiler_initialized = true;
}

void range_profiler_finalize(void) {

    if (!range_profiler_initialized) return;

    /* Stop unfinished contexts */
    pthread_mutex_lock(&ctx_table_lock);
    for (int i = 0; i < ctx_count; ++i) {
        ctx_profiling_state_t *ctx_state = ctx_table[i];
        range_profiler_finalize_ctx(ctx_state);
        free(ctx_state);
    }
    free(ctx_table);
    ctx_table = NULL;
    ctx_count = 0;
    pthread_mutex_unlock(&ctx_table_lock);

    drv_finalize();

    range_profiler_initialized = false;
}

#endif /* HAVE_CUPTI_RANGE_PROFILER_API */
