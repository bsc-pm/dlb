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

#ifndef DLB_API_MPI_H
#define DLB_API_MPI_H

#include "dlb_talp.h"
#include <mpi.h>

/*! \brief Perform an MPI collective communication to collect POP metrics.
 *  \param[in] monitor Monitoring handle that identifies the region,
 *                     or DLB_GLOBAL_REGION macro (NULL) if global application-wide region
 *  \param[in] comm MPI communicator to use for the reduction
 *  \param[out] pop_metrics Allocated structure where the collected metrics will be stored
 *  \return DLB_SUCCESS on success
 *  \return DLB_ERR_NOTALP if TALP is not enabled
 *  \return DLB_ERR_NOCOMP if there is an error with the communicator
 */
int DLB_TALP_CollectPOPMetrics_Comm(dlb_monitor_t *monitor, MPI_Comm comm,
        dlb_pop_metrics_t *pop_metrics);

#ifdef __cplusplus
}
#endif

#endif /* DLB_API_MPI_H */
