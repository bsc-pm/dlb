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

#ifdef HAVE_CONFIG_H
#include <config.h>
#endif

#ifdef HAVE_NVTX3_NVTOOLSEXT_H

#include "unique_shmem.h"

#include "apis/dlb.h"
#include "apis/dlb_talp.h"
#include "talp/regions.h"

#include <nvtx3/nvToolsExt.h>

#include <assert.h>
#include <pthread.h>
#include <string.h>

/* The test is statically linked with DLB, so NVTX attaches to it through the
 * static injection symbol. Nothing else references DLB's NVTX object, so
 * reference its entry point to make sure the linker pulls it from the archive. */
int InitializeInjectionNvtx2(NvtxGetExportTableFunc_t getExportTable);
static void (*volatile force_nvtx_injection_link)(void) =
    (void (*)(void))InitializeInjectionNvtx2;

static nvtxEventAttributes_t registered_attr(nvtxStringHandle_t string) {
    nvtxEventAttributes_t attr = {0};
    attr.version = NVTX_VERSION;
    attr.size = NVTX_EVENT_ATTRIB_STRUCT_SIZE;
    attr.messageType = NVTX_MESSAGE_TYPE_REGISTERED;
    attr.message.registered = string;
    return attr;
}

static nvtxEventAttributes_t ascii_attr(const char *message) {
    nvtxEventAttributes_t attr = {0};
    attr.version = NVTX_VERSION;
    attr.size = NVTX_EVENT_ATTRIB_STRUCT_SIZE;
    attr.messageType = NVTX_MESSAGE_TYPE_ASCII;
    attr.message.ascii = message;
    return attr;
}

static void* unknown_thread(void *arg) {
    /* Unknown threads cannot start regions, but push/pop must be balanced */
    assert( nvtxRangePushA("thread") == 0 );
    assert( nvtxRangePop() == 0 );
    return NULL;
}

int main(int argc, char *argv[]) {

    /* NVTX ranges as TALP regions */
    {
        char options[64] = "--talp --shm-key=";
        strcat(options, SHMEM_KEY);
        assert( DLB_Init(0, NULL, options) == DLB_SUCCESS );

        /* Pop without push */
        assert( nvtxRangePop() < 0 );

        /* Simple range */
        assert( nvtxRangePushA("a") == 0 );
        dlb_monitor_t *region_a = DLB_MonitoringRegionRegister("a");
        assert( region_a != NULL );
        assert( region_is_started(region_a) );
        assert( nvtxRangePop() == 0 );
        assert( !region_is_started(region_a) );
        assert( region_a->num_measurements == 1 );

        /* Recursive range with the same name: only the outermost one counts */
        assert( nvtxRangePushA("a") == 0 );
        assert( nvtxRangePushA("a") == 1 );
        assert( nvtxRangePop() == 1 );
        assert( region_is_started(region_a) );
        assert( nvtxRangePop() == 0 );
        assert( !region_is_started(region_a) );
        assert( region_a->num_measurements == 2 );

        /* nvtxRangePushEx */
        nvtxEventAttributes_t attr = ascii_attr("b");
        assert( nvtxRangePushEx(&attr) == 0 );
        assert( nvtxRangePop() == 0 );
        dlb_monitor_t *region_b = DLB_MonitoringRegionRegister("b");
        assert( region_b->num_measurements == 1 );

        /* Domains: region names are prefixed with the domain name */
        nvtxDomainHandle_t domain = nvtxDomainCreateA("lib");
        assert( domain != NULL );
        nvtxStringHandle_t string = nvtxDomainRegisterStringA(domain, "k");
        assert( string != NULL );

        /* Pop on a domain without any range */
        assert( nvtxDomainRangePop(domain) < 0 );

        /* Domains and the default domain have independent stacks */
        assert( nvtxRangePushA("outer") == 0 );
        attr = registered_attr(string);
        assert( nvtxDomainRangePushEx(domain, &attr) == 0 );
        attr = ascii_attr("m");
        assert( nvtxDomainRangePushEx(domain, &attr) == 1 );
        dlb_monitor_t *region_outer = DLB_MonitoringRegionRegister("outer");
        dlb_monitor_t *region_lib_k = DLB_MonitoringRegionRegister("lib/k");
        dlb_monitor_t *region_lib_m = DLB_MonitoringRegionRegister("lib/m");
        assert( region_is_started(region_outer) );
        assert( region_is_started(region_lib_k) );
        assert( region_is_started(region_lib_m) );
        assert( nvtxRangePop() == 0 );
        assert( !region_is_started(region_outer) );
        assert( region_is_started(region_lib_k) );
        assert( nvtxDomainRangePop(domain) == 1 );
        assert( !region_is_started(region_lib_m) );
        assert( nvtxDomainRangePop(domain) == 0 );
        assert( !region_is_started(region_lib_k) );
        assert( nvtxDomainRangePop(domain) < 0 );
        assert( region_outer->num_measurements == 1 );
        assert( region_lib_k->num_measurements == 1 );
        assert( region_lib_m->num_measurements == 1 );
        nvtxDomainDestroy(domain);

        /* Destroy a domain that never pushed any range */
        nvtxDomainHandle_t unused_domain = nvtxDomainCreateA("unused");
        assert( unused_domain != NULL );
        nvtxDomainDestroy(unused_domain);

        /* Deep nesting, beyond the initial stack capacity */
        enum { DEPTH = 100 };
        for (int i = 0; i < DEPTH; ++i) {
            assert( nvtxRangePushA("deep") == i );
        }
        for (int i = DEPTH - 1; i >= 0; --i) {
            assert( nvtxRangePop() == i );
        }
        assert( DLB_MonitoringRegionRegister("deep")->num_measurements == 1 );

        /* Long recursion of the same range, collapsed into a single entry */
        enum { RECURSION = 1000 };
        dlb_monitor_t *region_rec = DLB_MonitoringRegionRegister("rec");
        for (int i = 0; i < RECURSION; ++i) {
            assert( nvtxRangePushA("rec") == i );
        }
        for (int i = RECURSION - 1; i >= 0; --i) {
            assert( region_is_started(region_rec) );
            assert( nvtxRangePop() == i );
        }
        assert( !region_is_started(region_rec) );
        assert( region_rec->num_measurements == 1 );

        /* Interleaved recursion: the inner range must not close the outer one */
        dlb_monitor_t *region_x = DLB_MonitoringRegionRegister("x");
        dlb_monitor_t *region_y = DLB_MonitoringRegionRegister("y");
        assert( nvtxRangePushA("x") == 0 );
        assert( nvtxRangePushA("y") == 1 );
        assert( nvtxRangePushA("x") == 2 );
        assert( nvtxRangePop() == 2 );
        assert( region_is_started(region_x) );
        assert( region_is_started(region_y) );
        assert( nvtxRangePop() == 1 );
        assert( region_is_started(region_x) );
        assert( !region_is_started(region_y) );
        assert( nvtxRangePop() == 0 );
        assert( !region_is_started(region_x) );
        assert( region_x->num_measurements == 1 );
        assert( region_y->num_measurements == 1 );

        /* Unicode messages are not supported, but are still balanced */
        attr = (nvtxEventAttributes_t) {
            .version = NVTX_VERSION,
            .size = NVTX_EVENT_ATTRIB_STRUCT_SIZE,
            .messageType = NVTX_MESSAGE_TYPE_UNICODE,
            .message.unicode = L"unicode",
        };
        assert( nvtxRangePushEx(&attr) == 0 );
        assert( nvtxRangePop() == 0 );

        /* Unknown threads */
        pthread_t thread;
        pthread_create(&thread, NULL, unknown_thread, NULL);
        pthread_join(thread, NULL);
        dlb_monitor_t *region_thread = DLB_MonitoringRegionRegister("thread");
        assert( region_thread->num_measurements == 0 );

        assert( DLB_Finalize() == DLB_SUCCESS );
    }

    /* DLB initialized without TALP: ranges are ignored but still balanced */
    {
        char options[64] = "--shm-key=";
        strcat(options, SHMEM_KEY);
        assert( DLB_Init(0, NULL, options) == DLB_SUCCESS );

        assert( nvtxRangePushA("a") == 0 );
        assert( nvtxRangePop() == 0 );
        assert( DLB_MonitoringRegionRegister("a") == NULL );

        assert( DLB_Finalize() == DLB_SUCCESS );
    }

    /* TALP initialized again */
    {
        char options[64] = "--talp --shm-key=";
        strcat(options, SHMEM_KEY);
        assert( DLB_Init(0, NULL, options) == DLB_SUCCESS );

        assert( nvtxRangePushA("a") == 0 );
        assert( nvtxRangePop() == 0 );
        dlb_monitor_t *region_a = DLB_MonitoringRegionRegister("a");
        assert( region_a != NULL );
        assert( region_a->num_measurements == 1 );

        assert( DLB_Finalize() == DLB_SUCCESS );
    }

    /* DLB not initialized */
    {
        assert( nvtxRangePushA("a") == 0 );
        assert( nvtxRangePop() == 0 );
    }

    return 0;
}

#else

int main(int argc, char *argv[]) {
    return 0;
}

#endif /* HAVE_NVTX3_NVTOOLSEXT_H */
