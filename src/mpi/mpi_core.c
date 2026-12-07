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

#ifdef HAVE_CONFIG_H
#include <config.h>
#endif

#ifdef MPI_LIB

#include "mpi/mpi_core.h"

#include "LB_core/DLB_kernel.h"
#include "LB_core/spd.h"
#include "apis/dlb.h"
#include "mpi/mpi_calls_coded.h"
#include "mpi/mpi_comm.h"
#include "support/atomic.h"
#include "support/debug.h"
#include "support/options.h"
#include "support/tracing.h"
#include "support/types.h"
#include "talp/talp_mpi.h"
#include "mngo/mngo.h"

#include <mpi.h>
#include <unistd.h>
#include <limits.h>
#include <pthread.h>
#include <string.h>

// MPI Globals
int _mpi_rank = -1;
int _mpi_size = -1;
int _mpis_per_node = -1;
int _node_id = -1;
int _num_nodes = -1;
int _process_id = -1;

static bool init_from_mpi = false;          /* DLB was init'd from MPI */
static bool world_active = false;           /* between MPI_Init and MPI_Finalize */
static int sessions_active = 0;             /* live MPI sessions */
static atomic_bool mpi_ready = false;       /* world or session model initialized */

static mpi_set_t lewi_mpi_calls = MPISET_ALL;

static MPI_Datatype mpi_int64_type;     /* MPI datatype representing int64_t */
static MPI_Datatype mpi_uint64_type;    /* MPI datatype representing uint64_t */

static pthread_mutex_t state_lock   = PTHREAD_MUTEX_INITIALIZER;
static pthread_once_t  types_once   = PTHREAD_ONCE_INIT;
static pthread_once_t  version_once = PTHREAD_ONCE_INIT;


static void check_mpi_version(void) {
#if MPI_VERSION >= 3 && defined(MPI_LIBRARY_VERSION)
    /* If MPI-3, compare the library version with the MPI detected at configure time
     * (only if --debug-opts=warn-mpi-version) */
    debug_opts_t debug_opts;
    options_parse_entry("--debug-opts", &debug_opts);
    if (debug_opts & DBG_WARNMPI) {
        char version[MPI_MAX_LIBRARY_VERSION_STRING];
        int resultlen;
        PMPI_Get_library_version(version, &resultlen);
        char *newline = strchr(version, '\n');
        if (newline) *newline = '\0'; /* MPI_LIBRARY_VERSION only contains the first line */
        if (strcmp(version, MPI_LIBRARY_VERSION) != 0) {
            if (newline) *newline = '\n'; /* put back the newline if printing */
            warning("MPI library versions differ:\n"
                    "  Configured with: %s\n"
                    "  Executed with  : %s",
                    MPI_LIBRARY_VERSION, version);
        }
    }
#endif
}

/* Compute global, local ids and create the node communicator */
static void get_world_info(void) {

    /* Create custom world, node, and internode communicators */
    const comm_topology_t *world_topology = mpi_comm__get_world_topology();
    if (world_topology == NULL) {
        warning("Error while getting MPI world info");
        return;
    }

    /* Set globals */
    _mpi_rank = world_topology->rank;
    _mpi_size = world_topology->size;
    _process_id = world_topology->local_rank;
    _mpis_per_node = world_topology->local_size;
    _node_id = world_topology->node_id;
    _num_nodes = world_topology->num_nodes;
}

static void init_mpi_types(void) {

    /* Initialize MPI type */
#if MPI_VERSION >= 3
    mpi_int64_type = MPI_INT64_T;
    mpi_uint64_type = MPI_UINT64_T;
#else
    PMPI_Type_match_size(MPI_TYPECLASS_INTEGER, sizeof(int64_t), &mpi_int64_type);
    PMPI_Type_match_size(MPI_TYPECLASS_INTEGER, sizeof(uint64_t), &mpi_uint64_type);
#endif
}


/* --- Helpers to initialize DLB: call with state_lock held ---  */

static void start_dlb_locked(void) {

    if (DLB_ATOMIC_LD_ACQ(&mpi_ready)) return;

    if (DLB_Init(0, NULL, NULL) == DLB_SUCCESS) {
        init_from_mpi = true;
    } else {
        // Re-initialize debug again to possibly update the verbose format string
        debug_init(&thread_spd->options);
    }

    if (thread_spd->options.talp & (TALP_COMPONENT_DEFAULT | TALP_COMPONENT_MPI)) {
        talp_mpi_init(thread_spd);
    }

    // Initialize MNGO
    if (thread_spd->options.mngo){
      mngo_init(thread_spd);
    } else {
      thread_spd->mngo_info = NULL;
    }

    lewi_mpi_calls = thread_spd->options.lewi_mpi_calls;

    DLB_ATOMIC_ST_REL(&mpi_ready, true);
}

static void stop_dlb_locked(void) {

    if (world_active || sessions_active > 0) return;

    bool was_mpi_ready = DLB_ATOMIC_EXCH(&mpi_ready, false);
    if (was_mpi_ready) {

        mngo_fini(thread_spd);
        talp_mpi_finalize(thread_spd);

        if (init_from_mpi) {
            init_from_mpi = false;
            DLB_Finalize();
        }
    }
}


/* --- Both models --- */

static void before_init(void) {
    pthread_once(&version_once, check_mpi_version);
}

static void after_finalize(void) {}


/* --- world model --- */

static void after_init(void) {
    pthread_mutex_lock(&state_lock);
    if (!world_active) {
        world_active = true;
        get_world_info();
        pthread_once(&types_once, init_mpi_types);
        start_dlb_locked();
    }
    pthread_mutex_unlock(&state_lock);
}

static void before_finalize(void) {
    pthread_mutex_lock(&state_lock);
    if (world_active) {
        world_active = false;
        stop_dlb_locked();
        mpi_comm__free_world_topology();
    }
    pthread_mutex_unlock(&state_lock);

    /* Extrae will likely be finalized after this call.
     * Regardless of DLB's state, finalize the module now to prevent
     * any further Extrae calls. */
    instrument_finalize();
}


/* --- session model --- */

static void after_session_init(void) {
    pthread_mutex_lock(&state_lock);
    ++sessions_active;
    pthread_once(&types_once, init_mpi_types);
    start_dlb_locked();
    pthread_mutex_unlock(&state_lock);
}

static void before_session_finalize(void) {
    pthread_mutex_lock(&state_lock);
    if (sessions_active > 0) {
        --sessions_active;
        stop_dlb_locked();
    }
    pthread_mutex_unlock(&state_lock);
}


/* ---  public functions --- */

void before_mpi(mpi_call_t mpi_call) {

    if (mpi_call & (MPI_SEMANTIC_INIT | MPI_SEMANTIC_SESSION_INIT)) {
        before_init();
    }

    else if (mpi_call & MPI_SEMANTIC_FINALIZE) {
        before_finalize();
    }

    else if (mpi_call & MPI_SEMANTIC_SESSION_FINALIZE) {
        before_session_finalize();
    }

    else if(DLB_ATOMIC_LD_ACQ(&mpi_ready)) {
        instrument_event(RUNTIME_EVENT, EVENT_INTO_MPI, EVENT_BEGIN);

        bool is_blocking = is_mpi_blocking(mpi_call);
        bool is_collective = is_mpi_collective(mpi_call);
        sync_call_flags_t flags = (const sync_call_flags_t) {
            .is_mpi = true,
            .is_blocking = is_blocking,
            .is_collective = is_collective,
            .do_lewi = is_blocking && (
                        lewi_mpi_calls == MPISET_ALL
                        || (lewi_mpi_calls == MPISET_BARRIER && mpi_call == Barrier)
                        || (lewi_mpi_calls == MPISET_COLLECTIVES && is_collective)),
        };
        into_sync_call(flags);

        instrument_event(RUNTIME_EVENT, EVENT_INTO_MPI, EVENT_END);
    }
}

void after_mpi(mpi_call_t mpi_call) {

    if (mpi_call & MPI_SEMANTIC_INIT) {
        after_init();
    }

    else if (mpi_call & (MPI_SEMANTIC_FINALIZE | MPI_SEMANTIC_SESSION_FINALIZE)) {
        after_finalize();
    }

    else if (mpi_call & MPI_SEMANTIC_SESSION_INIT) {
        after_session_init();
    }

    else if (DLB_ATOMIC_LD_ACQ(&mpi_ready)) {
        instrument_event(RUNTIME_EVENT, EVENT_OUTOF_MPI, EVENT_BEGIN);

        bool is_blocking = is_mpi_blocking(mpi_call);
        bool is_collective = is_mpi_collective(mpi_call);
        sync_call_flags_t flags = (const sync_call_flags_t) {
            .is_mpi = true,
            .is_blocking = is_blocking,
            .is_collective = is_collective,
            .do_lewi = is_blocking && (
                    lewi_mpi_calls == MPISET_ALL
                    || (lewi_mpi_calls == MPISET_BARRIER && mpi_call == Barrier)
                    || (lewi_mpi_calls == MPISET_COLLECTIVES && is_collective)),
        };
        out_of_sync_call(flags);

        instrument_event(RUNTIME_EVENT, EVENT_OUTOF_MPI, EVENT_END);

        // Poll DROM and update mask if necessary
        DLB_PollDROM_Update();
    }
}


/* Finalize MPI variables and other modules in case DLB_Finalize is called preemptively */
void mpi_core_finalize(void) {
    init_from_mpi = false;
    bool was_mpi_ready = DLB_ATOMIC_EXCH(&mpi_ready, false);
    if (was_mpi_ready) {
        mngo_fini(thread_spd);
        talp_mpi_finalize(thread_spd);
    }
}

void mpi_core__atfork_prepare(void) {
    pthread_mutex_lock(&state_lock);
}

void mpi_core__atfork_parent(void) {
    pthread_mutex_unlock(&state_lock);
}

void mpi_core__atfork_child(void) {
    DLB_ATOMIC_ST_REL(&mpi_ready, false);
    init_from_mpi = false;
    world_active = false;
    sessions_active = false;
    _mpi_rank = _mpi_size = _mpis_per_node = _node_id = _num_nodes = _process_id = -1;
    mpi_comm__free_world_topology();
    pthread_mutex_unlock(&state_lock);
}


MPI_Datatype get_mpi_int64_type(void) {
    return mpi_int64_type;
}

MPI_Datatype get_mpi_uint64_type(void) {
    return mpi_uint64_type;
}

#endif /* MPI_LIB */
