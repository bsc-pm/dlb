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

#ifndef DLB_CUPTI_RANGE_H
#define DLB_CUPTI_RANGE_H

#include <cupti.h>

/* CUPTI Range Profiling API only available since CUDA Toolkit 2.6 */
#if CUPTI_API_VERSION >= 24

#define HAVE_CUPTI_RANGE_PROFILER_API

#include "talp/backend.h"
#include <stddef.h>

void range_profiler_ctx_created(CUcontext ctx);
void range_profiler_ctx_destroying(CUcontext ctx);
void range_profiler_collect_counters(gpu_counters_t *counters_out, size_t capacity);
void range_profiler_init(void);
void range_profiler_finalize(void);

#else

#define range_profiler_ctx_created(ctx)
#define range_profiler_ctx_destroying(ctx)
#define range_profiler_collect_counters(counters_out, capacity)
#define range_profiler_init()
#define range_profiler_finalize()

#endif /* CUPTI_API_VERSION */

#endif /* DLB_CUPTI_RANGE_H */
