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

#include "mpi/mpi_comm.h"
#include "support/atomic.h"

#include <limits.h>
#include <string.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

static comm_topology_t world_topology = {0};
static atomic_bool world_ready = false;


#if MPI_VERSION < 3
/* Same result on every rank, no root, no Scatter. */
static int node_color_from_hostnames(MPI_Comm comm, int *color)
{
    enum { N = HOST_NAME_MAX + 1 };
    int rank, size;
    PMPI_Comm_rank(comm, &rank);
    PMPI_Comm_size(comm, &size);

    char host[N] = {0};
    if (gethostname(host, N - 1) < 0) {
        snprintf(host, N, "unknown-%d", rank);
    }
    host[N - 1] = '\0';

    char (*all)[N] = malloc((size_t)size * sizeof(*all));
    int *reps      = malloc((size_t)size * sizeof(*reps));   /* first rank of each node */
    if (!all || !reps) {
        /* can't return: the others would hang */
        warning("out of memory in %s", __func__);
    }

    int err = PMPI_Allgather(host, N, MPI_CHAR, all, N, MPI_CHAR, comm);
    if (err == MPI_SUCCESS) {
        int nnodes = 0;
        for (int i = 0; i < size; ++i) {
            all[i][N - 1] = '\0';
            int j = 0;
            while (j < nnodes && strcmp(all[i], all[reps[j]]) != 0) j++;
            if (j == nnodes) reps[nnodes++] = i;
            if (i == rank) *color = j;
        }
    }

    free(all);
    free(reps);

    return err;
}
#endif

int mpi_comm__topology_create(MPI_Comm comm, comm_topology_t *t)
{
    if (comm == MPI_COMM_NULL) return !MPI_SUCCESS;

    *t = (comm_topology_t){
        .app_comm = MPI_COMM_NULL,
        .node_comm = MPI_COMM_NULL,
        .internode_comm = MPI_COMM_NULL,
        .rank = -1,
        .size = -1,
        .local_rank = -1,
        .local_size = -1,
        .node_id = -1,
        .num_nodes = -1,
    };

    int err;

    /* For now we don't support intercommunicators */
    int flag;
    if ((err = PMPI_Comm_test_inter(comm, &flag)) != MPI_SUCCESS) goto fail;
    if (flag) goto fail;

    /* App communicator */
    if ((err = PMPI_Comm_dup(comm, &t->app_comm)) != MPI_SUCCESS) goto fail;
    if ((err = PMPI_Comm_rank(t->app_comm, &t->rank)) != MPI_SUCCESS) goto fail;
    if ((err = PMPI_Comm_size(t->app_comm, &t->size)) != MPI_SUCCESS) goto fail;

    /* Node communicator */
#if MPI_VERSION >= 3
    err = PMPI_Comm_split_type(t->app_comm, MPI_COMM_TYPE_SHARED, 0 /* key */,
            MPI_INFO_NULL, &t->node_comm);
#else
    int color = 0;
    err = node_color_from_hostnames(t->app_comm, &color);
    if (err == MPI_SUCCESS) err = PMPI_Comm_split(t->app_comm, color, 0, &t->node_comm);
#endif
    if (err != MPI_SUCCESS) goto fail;

    if ((err = PMPI_Comm_rank(t->node_comm, &t->local_rank)) != MPI_SUCCESS) goto fail;
    if ((err = PMPI_Comm_size(t->node_comm, &t->local_size)) != MPI_SUCCESS) goto fail;

    /* Internode comm */
    int leader = (t->local_rank == 0);
    err = PMPI_Comm_split(t->app_comm, leader ? 0 : MPI_UNDEFINED, 0, &t->internode_comm);
    if (err != MPI_SUCCESS) goto fail;

    /* Node id and node count, known by leaders and broadcast to their node */
    int ids[2] = { -1, -1 };
    if (leader) {
        PMPI_Comm_rank(t->internode_comm, &ids[0]);
        PMPI_Comm_size(t->internode_comm, &ids[1]);
    }
    if ((err = PMPI_Bcast(ids, 2, MPI_INT, 0, t->node_comm)) != MPI_SUCCESS) goto fail;
    t->node_id = ids[0];
    t->num_nodes = ids[1];

    return MPI_SUCCESS;

fail:
    mpi_comm__topology_free(t);
    return err;
}

void mpi_comm__topology_free(comm_topology_t *t)
{
    if (t->app_comm       != MPI_COMM_NULL) PMPI_Comm_free(&t->app_comm);
    if (t->node_comm      != MPI_COMM_NULL) PMPI_Comm_free(&t->node_comm);
    if (t->internode_comm != MPI_COMM_NULL) PMPI_Comm_free(&t->internode_comm);
}

/* Concurrent MPI initialization can happen but it's handled in mpi_core */
const comm_topology_t* mpi_comm__get_world_topology(void)
{
    if (!DLB_ATOMIC_LD_ACQ(&world_ready)) {
        int err = mpi_comm__topology_create(MPI_COMM_WORLD, &world_topology);
        if (err != MPI_SUCCESS) return NULL;
        DLB_ATOMIC_ST_REL(&world_ready, true);
    }

    return &world_topology;
}

void mpi_comm__free_world_topology(void)
{
    DLB_ATOMIC_ST_REL(&world_ready, false);
    mpi_comm__topology_free(&world_topology);
    world_topology = (comm_topology_t){0};
}

MPI_Comm mpi_comm__get_world(void) {
    return DLB_ATOMIC_LD_ACQ(&world_ready) ? world_topology.app_comm : MPI_COMM_NULL;
}

MPI_Comm mpi_comm__get_node(void) {
    return DLB_ATOMIC_LD_ACQ(&world_ready) ? world_topology.node_comm : MPI_COMM_NULL;
}

MPI_Comm mpi_comm__get_internode(void) {
    return DLB_ATOMIC_LD_ACQ(&world_ready) ? world_topology.internode_comm : MPI_COMM_NULL;
}

bool mpi_comm__is_world_ready(void) {
    return DLB_ATOMIC_LD_ACQ(&world_ready);
}
