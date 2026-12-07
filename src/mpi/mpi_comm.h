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

#ifndef HANDLE_MPI_COMM_H
#define HANDLE_MPI_COMM_H

#include <mpi.h>
#include <stdbool.h>

typedef struct comm_topology_t {
    MPI_Comm app_comm;
    MPI_Comm node_comm;
    MPI_Comm internode_comm;
    int rank;
    int size;
    int local_rank;
    int local_size;
    int node_id;
    int num_nodes;
} comm_topology_t;

int  mpi_comm__topology_create(MPI_Comm comm, comm_topology_t *t);
void mpi_comm__topology_free(comm_topology_t *t);

const comm_topology_t* mpi_comm__get_world_topology(void);
void mpi_comm__free_world_topology(void);

MPI_Comm mpi_comm__get_world(void);
MPI_Comm mpi_comm__get_node(void);
MPI_Comm mpi_comm__get_internode(void);

bool mpi_comm__is_world_ready(void);

#endif /* HANDLE_MPI_COMM_H */
