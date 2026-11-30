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

/*<testinfo>
    test_generator="gens/basic-generator"
</testinfo>*/

#include "unique_shmem.h"

#include "apis/dlb.h"
#include "apis/dlb_talp.h"

#include <pthread.h>
#include <sched.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <assert.h>

/* Test Monitoring Regions registered concurrently from several threads */

enum { NUM_THREADS = 8 };
enum { NUM_ITERATIONS = 200 };
enum { NAME_LEN = 64 };

static pthread_barrier_t barrier;
static dlb_monitor_t *registered[NUM_ITERATIONS][NUM_THREADS];

static void register_region(int iter, int tid) {
    char name[NAME_LEN];
    snprintf(name, NAME_LEN, "Region %d", iter);
    registered[iter][tid] = DLB_MonitoringRegionRegister(name);
}

static void* worker(void *arg) {
    int tid = (int)(intptr_t)arg;
    for (int iter = 0; iter < NUM_ITERATIONS; ++iter) {
        pthread_barrier_wait(&barrier);
        register_region(iter, tid);
        pthread_barrier_wait(&barrier);
    }
    return NULL;
}

int main(int argc, char **argv) {
    cpu_set_t process_mask;
    CPU_ZERO(&process_mask);
    CPU_SET(0, &process_mask);
    CPU_SET(1, &process_mask);

    char options[64] = "--talp --shm-key=";
    strcat(options, SHMEM_KEY);
    assert( DLB_Init(0, &process_mask, options) == DLB_SUCCESS );

    dlb_monitor_t *outer = DLB_MonitoringRegionRegister("Outer");
    assert( outer != NULL );

    assert( pthread_barrier_init(&barrier, NULL, NUM_THREADS) == 0 );

    pthread_t threads[NUM_THREADS];
    for (int t = 1; t < NUM_THREADS; ++t) {
        assert( pthread_create(&threads[t], NULL, worker, (void*)(intptr_t)t) == 0 );
    }

    for (int iter = 0; iter < NUM_ITERATIONS; ++iter) {
        /* All threads register the same name concurrently */
        pthread_barrier_wait(&barrier);
        register_region(iter, 0);
        pthread_barrier_wait(&barrier);

        /* Every thread must have obtained the same monitor */
        dlb_monitor_t *monitor = registered[iter][0];
        assert( monitor != NULL );
        for (int t = 1; t < NUM_THREADS; ++t) {
            assert( registered[iter][t] == monitor );
        }

        /* ... and it must still be the registered one (not freed and replaced) */
        char name[NAME_LEN];
        snprintf(name, NAME_LEN, "Region %d", iter);
        assert( DLB_MonitoringRegionRegister(name) == monitor );
        assert( strcmp(monitor->name, name) == 0 );

        /* Leave it open; starting another region aggregates into all open regions */
        assert( DLB_MonitoringRegionStart(monitor) == DLB_SUCCESS );
        assert( DLB_MonitoringRegionStart(outer) == DLB_SUCCESS );
        assert( DLB_MonitoringRegionStop(outer) == DLB_SUCCESS );
    }

    for (int t = 1; t < NUM_THREADS; ++t) {
        assert( pthread_join(threads[t], NULL) == 0 );
    }
    assert( pthread_barrier_destroy(&barrier) == 0 );

    /* Stop open regions */
    for (int iter = 0; iter < NUM_ITERATIONS; ++iter) {
        assert( DLB_MonitoringRegionStop(registered[iter][0]) == DLB_SUCCESS );
    }

    assert( DLB_Finalize() == DLB_SUCCESS );

    return 0;
}
