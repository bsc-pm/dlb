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

// This file contains portions derived from CUDA library.
// Original copyright:

/*
 * Copyright 2024 NVIDIA Corporation. All rights reserved.
 *
 * NOTICE TO LICENSEE:
 *
 * This source code and/or documentation ("Licensed Deliverables") are
 * subject to NVIDIA intellectual property rights under U.S. and
 * international Copyright laws.
 *
 * These Licensed Deliverables contained herein is PROPRIETARY and
 * CONFIDENTIAL to NVIDIA and is being provided under the terms and
 * conditions of a form of NVIDIA software license agreement by and
 * between NVIDIA and Licensee ("License Agreement") or electronically
 * accepted by Licensee.  Notwithstanding any terms or conditions to
 * the contrary in the License Agreement, reproduction or disclosure
 * of the Licensed Deliverables to any third party without the express
 * written consent of NVIDIA is prohibited.
 *
 * NOTWITHSTANDING ANY TERMS OR CONDITIONS TO THE CONTRARY IN THE
 * LICENSE AGREEMENT, NVIDIA MAKES NO REPRESENTATION ABOUT THE
 * SUITABILITY OF THESE LICENSED DELIVERABLES FOR ANY PURPOSE.  IT IS
 * PROVIDED "AS IS" WITHOUT EXPRESS OR IMPLIED WARRANTY OF ANY KIND.
 * NVIDIA DISCLAIMS ALL WARRANTIES WITH REGARD TO THESE LICENSED
 * DELIVERABLES, INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY,
 * NONINFRINGEMENT, AND FITNESS FOR A PARTICULAR PURPOSE.
 * NOTWITHSTANDING ANY TERMS OR CONDITIONS TO THE CONTRARY IN THE
 * LICENSE AGREEMENT, IN NO EVENT SHALL NVIDIA BE LIABLE FOR ANY
 * SPECIAL, INDIRECT, INCIDENTAL, OR CONSEQUENTIAL DAMAGES, OR ANY
 * DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS,
 * WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS
 * ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE
 * OF THESE LICENSED DELIVERABLES.
 *
 * U.S. Government End Users.  These Licensed Deliverables are a
 * "commercial item" as that term is defined at 48 C.F.R. 2.101 (OCT
 * 1995), consisting of "commercial computer software" and "commercial
 * computer software documentation" as such terms are used in 48
 * C.F.R. 12.212 (SEPT 1995) and is provided to the U.S. Government
 * only as a commercial end item.  Consistent with 48 C.F.R.12.212 and
 * 48 C.F.R. 227.7202-1 through 227.7202-4 (JUNE 1995), all
 * U.S. Government End Users acquire the Licensed Deliverables with
 * only those rights set forth herein.
 *
 * Any use of the Licensed Deliverables in individual and commercial
 * software must include, in the user documentation and internal
 * comments to the code, the above Disclaimer and U.S. Government End
 * Users Notice.
 */


#ifndef CUPTI_PROFILER_HOST_H
#define CUPTI_PROFILER_HOST_H

#ifndef CUPTI_PROFILER_STRUCT_SIZE
#define CUPTI_PROFILER_STRUCT_SIZE(type_, lastfield_) \
    (offsetof(type_, lastfield_) + sizeof(((type_*)0)->lastfield_))
#endif

typedef struct CUpti_Profiler_Host_Object CUpti_Profiler_Host_Object;

typedef enum CUpti_ProfilerType
{
    CUPTI_PROFILER_TYPE_RANGE_PROFILER,
    CUPTI_PROFILER_TYPE_PM_SAMPLING,
    CUPTI_PROFILER_TYPE_PROFILER_INVALID
} CUpti_ProfilerType;

typedef struct CUpti_Profiler_Host_Initialize_Params
{
    /// [in] Size of the data structure.
    size_t structSize;
    /// [in] Assign to NULL
    void* pPriv;
    /// [in] the profiler kind one from CUpti_ProfilerType
    CUpti_ProfilerType profilerType;
    /// [in] accepted for chips supported at the time-of-release.
    const char* pChipName;
    /// [in] buffer with counter availability image - required for future chip support
    const uint8_t* pCounterAvailabilityImage;
    /// [out] binary blob allocated by CUPTI and operations associated with this object.
    CUpti_Profiler_Host_Object* pHostObject;
    /// [in] the single pass metric set name, single pass metric set supported for a chip can be
    /// found using cuptiProfilerHostGetSinglePassSets API.
    /// Only valid for PM sampling, this can be set to NULL for range profiler.
    const char* pSinglePassMetricSetName;
} CUpti_Profiler_Host_Initialize_Params;
#define CUpti_Profiler_Host_Initialize_Params_STRUCT_SIZE \
    CUPTI_PROFILER_STRUCT_SIZE(CUpti_Profiler_Host_Initialize_Params, pSinglePassMetricSetName)

CUptiResult cuptiProfilerHostInitialize(CUpti_Profiler_Host_Initialize_Params* pParams);

typedef struct CUpti_Profiler_Host_Deinitialize_Params
{
    /// [in] Size of the data structure.
    size_t structSize;
    /// [in] Assign to NULL
    void* pPriv;
    /// [in] reference to the profiler host object allocated by CUPTI in cuptiProfilerHostInitialize
    struct CUpti_Profiler_Host_Object* pHostObject;
} CUpti_Profiler_Host_Deinitialize_Params;
#define CUpti_Profiler_Host_Deinitialize_Params_STRUCT_SIZE \
    CUPTI_PROFILER_STRUCT_SIZE(CUpti_Profiler_Host_Deinitialize_Params, pHostObject)

CUptiResult cuptiProfilerHostDeinitialize(CUpti_Profiler_Host_Deinitialize_Params* pParams);

typedef struct CUpti_Profiler_Host_EvaluateToGpuValues_Params
{
    /// [in] Size of the data structure.
    size_t structSize;
    /// [in] Assign to NULL
    void* pPriv;
    /// [in] reference to the profiler host object allocated by CUPTI in cuptiProfilerHostInitialize
    CUpti_Profiler_Host_Object* pHostObject;
    /// [in] the counter data image where profiling data has been decoded
    const uint8_t* pCounterDataImage;
    /// [in] size of counter data image
    size_t counterDataImageSize;
    /// [in] range index for which the range name will be queried
    size_t rangeIndex;
    /// [in] the metrics for which GPU values will be evaluated for the range
    const char** ppMetricNames;
    /// [in] number of metrics
    size_t numMetrics;
    /// [out] output value for given metric and range index
    double* pMetricValues;
} CUpti_Profiler_Host_EvaluateToGpuValues_Params;
#define CUpti_Profiler_Host_EvaluateToGpuValues_Params_STRUCT_SIZE \
    CUPTI_PROFILER_STRUCT_SIZE(CUpti_Profiler_Host_EvaluateToGpuValues_Params, pMetricValues)

CUptiResult cuptiProfilerHostEvaluateToGpuValues(
        CUpti_Profiler_Host_EvaluateToGpuValues_Params* pParams);

typedef struct CUpti_Profiler_Host_ConfigAddMetrics_Params
{
    /// [in] Size of the data structure.
    size_t structSize;
    /// [in] Assign to NULL
    void* pPriv;
    /// [in] reference to the profiler host object allocated by CUPTI in cuptiProfilerHostInitialize
    struct CUpti_Profiler_Host_Object* pHostObject;
    /// [in] metric names for which config image will be generated
    const char** ppMetricNames;
    /// [in] number of metrics
    size_t numMetrics;
} CUpti_Profiler_Host_ConfigAddMetrics_Params;
#define CUpti_Profiler_Host_ConfigAddMetrics_Params_STRUCT_SIZE \
    CUPTI_PROFILER_STRUCT_SIZE(CUpti_Profiler_Host_ConfigAddMetrics_Params, numMetrics)

CUptiResult cuptiProfilerHostConfigAddMetrics(
        CUpti_Profiler_Host_ConfigAddMetrics_Params* pParams);

typedef struct CUpti_Profiler_Host_GetConfigImageSize_Params
{
    /// [in] Size of the data structure.
    size_t structSize;
    /// [in] Assign to NULL
    void* pPriv;
    /// [in] reference to the profiler host object allocated by CUPTI in cuptiProfilerHostInitialize
    CUpti_Profiler_Host_Object* pHostObject;
    /// [out] the size of config image, users need to allocate the buffer for storing
    size_t configImageSize;
} CUpti_Profiler_Host_GetConfigImageSize_Params;
#define CUpti_Profiler_Host_GetConfigImageSize_Params_STRUCT_SIZE \
    CUPTI_PROFILER_STRUCT_SIZE(CUpti_Profiler_Host_GetConfigImageSize_Params, configImageSize)

CUptiResult cuptiProfilerHostGetConfigImageSize(
        CUpti_Profiler_Host_GetConfigImageSize_Params* pParams);

typedef struct CUpti_Profiler_Host_GetConfigImage_Params
{
    /// [in] Size of the data structure.
    size_t structSize;
    /// [in] Assign to NULL
    void* pPriv;
    /// [in] reference to the profiler host object allocated by CUPTI in cuptiProfilerHostInitialize
    CUpti_Profiler_Host_Object* pHostObject;
    /// [in] Number of bytes allocated for pBuffer
    size_t configImageSize;
    /// [out] Buffer receiving the config image
    uint8_t* pConfigImage;
} CUpti_Profiler_Host_GetConfigImage_Params;
#define CUpti_Profiler_Host_GetConfigImage_Params_STRUCT_SIZE \
    CUPTI_PROFILER_STRUCT_SIZE(CUpti_Profiler_Host_GetConfigImage_Params, pConfigImage)

CUptiResult cuptiProfilerHostGetConfigImage(
        CUpti_Profiler_Host_GetConfigImage_Params* pParams);

typedef struct CUpti_Profiler_Host_GetNumOfPasses_Params
{
    /// [in] Size of the data structure.
    size_t structSize;
    /// [in] Assign to NULL
    void* pPriv;
    /// [in] Number of bytes allocated for pConfigImage
    size_t configImageSize;
    /// [in] the config image buffer
    uint8_t* pConfigImage;
    /// [out] number of passes required for profiling scheduled metrics in the config image
    size_t numOfPasses;
} CUpti_Profiler_Host_GetNumOfPasses_Params;
#define CUpti_Profiler_Host_GetNumOfPasses_Params_STRUCT_SIZE \
    CUPTI_PROFILER_STRUCT_SIZE(CUpti_Profiler_Host_GetNumOfPasses_Params, numOfPasses)

CUptiResult cuptiProfilerHostGetNumOfPasses(
        CUpti_Profiler_Host_GetNumOfPasses_Params* pParams);

#endif /* CUPTI_PROFILER_HOST_H */
