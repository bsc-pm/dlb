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

/* NVTX injection: NVTX ranges (push/pop) are reported as TALP monitoring regions.
 *
 * NVTX is header-only; each module using it calls InitializeInjectionNvtx2 of
 * the library pointed by NVTX_INJECTION64_PATH upon its first NVTX call.
 * It is the user's responsibility to set this variable to the DLB library. */

#ifdef HAVE_CONFIG_H
#include <config.h>
#endif

#include "LB_core/spd.h"
#include "apis/dlb_errors.h"
#include "apis/dlb_talp.h"
#include "support/atomic.h"
#include "support/debug.h"
#include "support/dlb_common.h"
#include "support/gtree.h"
#include "support/queues.h"
#include "talp/regions.h"

#define NVTX_NO_IMPL
#include <nvtx3/nvToolsExt.h>

#include <limits.h>
#include <pthread.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>

enum { NVTX_ERROR = -1 };


/*********************************************************************************/
/*    NVTX opaque handles                                                        */
/*********************************************************************************/

struct nvtxDomainRegistration_st {
    char *name;
};

/* Registered strings already contain the domain prefix, if any */
struct nvtxStringRegistration_st {
    char *string;
};


/*********************************************************************************/
/*    Registered strings                                                         */
/*********************************************************************************/

/* Registered string handles must be valid during the whole execution; they are
 * kept here and never freed. The queue stores pointers to the handles since
 * the queue storage may be reallocated. */
static queue_t *registered_strings = NULL;
static pthread_mutex_t registered_strings_mutex = PTHREAD_MUTEX_INITIALIZER;


/*********************************************************************************/
/*    Per-thread range stacks                                                    */
/*********************************************************************************/

/* Consecutive pushes of the same region are collapsed into a single entry */
typedef struct range_entry_t {
    dlb_monitor_t   *monitor;   /* region of the range, NULL if none */
    unsigned int    count;      /* number of consecutive pushes in this entry */
    bool            must_close; /* this entry started the region and must stop it */
} range_entry_t;

typedef struct domain_stack_t {
    queue_t         *entries;   /* stack of range_entry_t */
    uint64_t        depth;      /* NVTX nesting level, i.e., the sum of all counts */
} domain_stack_t;

/* Each thread keeps one stack per domain (key: domain handle, NULL for the
 * default domain) */
static __thread GTree *domain_stacks = NULL;

static gint domain_compare(gconstpointer a, gconstpointer b, gpointer user_data) {
    return (uintptr_t)a < (uintptr_t)b ? -1 : (uintptr_t)a > (uintptr_t)b;
}

static void domain_stack_destroy(void *data) {
    domain_stack_t *stack = data;
    queue__destroy(stack->entries);
    free(stack);
}

static domain_stack_t* get_domain_stack(nvtxDomainHandle_t domain, bool create) {

    if (domain_stacks == NULL) {
        if (!create) return NULL;
        domain_stacks = g_tree_new_full(domain_compare, NULL, NULL,
                domain_stack_destroy);
    }

    domain_stack_t *stack = g_tree_lookup(domain_stacks, domain);
    if (stack == NULL && create) {
        enum { INITIAL_STACK_CAPACITY = 8 };
        stack = malloc(sizeof(domain_stack_t));
        *stack = (const domain_stack_t) {
            .entries = queue__init(sizeof(range_entry_t), INITIAL_STACK_CAPACITY,
                    NULL, QUEUE_ALLOC_REALLOC),
            .depth = 0,
        };
        g_tree_insert(domain_stacks, domain, stack);
    }

    return stack;
}

/* A push can be collapsed into the head entry if it is the same region and
 * the counter does not saturate */
static bool can_collapse(const range_entry_t *head, const dlb_monitor_t *monitor) {
    return head->monitor == monitor && head->count < UINT_MAX;
}

/* NVTX levels are int, saturate them instead of wrapping around */
static int nvtx_level(uint64_t level) {
    return level < INT_MAX ? (int)level : INT_MAX;
}


/*********************************************************************************/
/*    Region management                                                          */
/*********************************************************************************/

static bool talp_nvtx_enabled(void) {
    spd_enter_dlb(thread_spd);
    return thread_spd->talp_info != NULL;
}

static void get_region_name(nvtxDomainHandle_t domain, const char *message,
        char region_name[DLB_MONITOR_NAME_MAX]) {
    if (domain != NULL) {
        snprintf(region_name, DLB_MONITOR_NAME_MAX, "%s/%s", domain->name, message);
    } else {
        snprintf(region_name, DLB_MONITOR_NAME_MAX, "%s", message);
    }
}

/* Get the region name from the event attributes. Returns false if the message
 * type is not supported. */
static bool get_region_name_from_attributes(nvtxDomainHandle_t domain,
        const nvtxEventAttributes_t *attr, char region_name[DLB_MONITOR_NAME_MAX]) {

    if (attr == NULL) return false;

    switch (attr->messageType) {
        case NVTX_MESSAGE_TYPE_ASCII:
            if (attr->message.ascii == NULL) return false;
            get_region_name(domain, attr->message.ascii, region_name);
            return true;
        case NVTX_MESSAGE_TYPE_REGISTERED:
            if (attr->message.registered == NULL) return false;
            snprintf(region_name, DLB_MONITOR_NAME_MAX, "%s",
                    attr->message.registered->string);
            return true;
        case NVTX_MESSAGE_UNKNOWN:
        case NVTX_MESSAGE_TYPE_UNICODE:
        default:
            return false;
    }
}

/* Start the region (if any) and push the range. Only the entry that started
 * the region stops it when popped (e.g., a recursive range with the same name
 * would not start it), so that pops and pushes are always balanced. */
static int range_push(nvtxDomainHandle_t domain, const char *region_name) {

    dlb_monitor_t *monitor = NULL;
    bool started = false;

    if (region_name != NULL && talp_nvtx_enabled()) {
        monitor = region_register(thread_spd, region_name);
        started = monitor != NULL
            && region_start(thread_spd, monitor) == DLB_SUCCESS;
    }

    domain_stack_t *stack = get_domain_stack(domain, true);

    range_entry_t *head = NULL;
    if (!started
            && queue__peek_head(stack->entries, (void**)&head) == DLB_SUCCESS
            && can_collapse(head, monitor)) {
        ++head->count;
    } else {
        const range_entry_t entry = {
            .monitor = monitor,
            .count = 1,
            .must_close = started,
        };
        if (queue__push_head(stack->entries, &entry) == NULL) {
            if (started) region_stop(thread_spd, monitor);
            return NVTX_ERROR;
        }
    }

    /* Return the zero-based level of the pushed range */
    return nvtx_level(stack->depth++);
}

/* Returns the zero-based level of the popped range, or NVTX_ERROR if there is
 * no range to pop in this domain */
static int range_pop(nvtxDomainHandle_t domain) {

    domain_stack_t *stack = get_domain_stack(domain, false);
    range_entry_t *head = NULL;
    if (stack == NULL
            || queue__peek_head(stack->entries, (void**)&head) != DLB_SUCCESS) {
        return NVTX_ERROR;
    }

    if (--head->count == 0) {
        range_entry_t entry;
        queue__take_head(stack->entries, &entry);
        if (entry.must_close && talp_nvtx_enabled()) {
            region_stop(thread_spd, entry.monitor);
        }
    }

    return nvtx_level(--stack->depth);
}


/*********************************************************************************/
/*    NVTX callbacks                                                             */
/*********************************************************************************/

static int NVTX_API DLB_RangePushA(const char *message) {
    char region_name[DLB_MONITOR_NAME_MAX];
    if (message == NULL) return range_push(NULL, NULL);
    get_region_name(NULL, message, region_name);
    return range_push(NULL, region_name);
}

static int NVTX_API DLB_RangePushEx(const nvtxEventAttributes_t *attr) {
    char region_name[DLB_MONITOR_NAME_MAX];
    bool valid = get_region_name_from_attributes(NULL, attr, region_name);
    return range_push(NULL, valid ? region_name : NULL);
}

static int NVTX_API DLB_RangePop(void) {
    return range_pop(NULL);
}

static int NVTX_API DLB_DomainRangePushEx(nvtxDomainHandle_t domain,
        const nvtxEventAttributes_t *attr) {
    char region_name[DLB_MONITOR_NAME_MAX];
    bool valid = get_region_name_from_attributes(domain, attr, region_name);
    return range_push(domain, valid ? region_name : NULL);
}

static int NVTX_API DLB_DomainRangePop(nvtxDomainHandle_t domain) {
    return range_pop(domain);
}

static nvtxDomainHandle_t NVTX_API DLB_DomainCreateA(const char *name) {
    nvtxDomainHandle_t domain = malloc(sizeof(nvtxDomainRegistration));
    if (domain == NULL) return NULL;
    domain->name = strdup(name != NULL ? name : "");
    return domain;
}

/* Only the stack of the calling thread can be removed. Stacks of other threads
 * for this domain remain, which only matters if they still had open ranges. */
static void NVTX_API DLB_DomainDestroy(nvtxDomainHandle_t domain) {
    if (domain == NULL) return;
    if (domain_stacks != NULL) {
        g_tree_remove(domain_stacks, domain);
    }
    free(domain->name);
    free(domain);
}

static nvtxStringHandle_t NVTX_API DLB_DomainRegisterStringA(nvtxDomainHandle_t domain,
        const char *string) {
    if (string == NULL) return NULL;
    nvtxStringHandle_t handle = malloc(sizeof(nvtxStringRegistration));
    if (handle == NULL) return NULL;
    char region_name[DLB_MONITOR_NAME_MAX];
    get_region_name(domain, string, region_name);
    handle->string = strdup(region_name);

    pthread_mutex_lock(&registered_strings_mutex);
    {
        if (registered_strings == NULL) {
            enum { INITIAL_STRINGS_CAPACITY = 16 };
            registered_strings = queue__init(sizeof(nvtxStringHandle_t),
                    INITIAL_STRINGS_CAPACITY, NULL, QUEUE_ALLOC_REALLOC);
        }
        queue__push_tail(registered_strings, &handle);
    }
    pthread_mutex_unlock(&registered_strings_mutex);

    return handle;
}


/*********************************************************************************/
/*    NVTX injection                                                             */
/*********************************************************************************/

static void set_callback(NvtxFunctionTable table, unsigned int table_size,
        unsigned int cbid, NvtxFunctionPointer function) {
    if (cbid < table_size && table[cbid] != NULL) {
        *table[cbid] = function;
    }
}

/* Invoked by NVTX once per module that uses NVTX */
DLB_EXPORT_SYMBOL
int InitializeInjectionNvtx2(NvtxGetExportTableFunc_t getExportTable) {

    const NvtxExportTableCallbacks *callbacks =
        (const NvtxExportTableCallbacks*)getExportTable(NVTX_ETID_CALLBACKS);
    if (callbacks == NULL || callbacks->struct_size < sizeof(*callbacks)) {
        return 0;
    }

    NvtxFunctionTable table = NULL;
    unsigned int table_size = 0;

    /* Core (non-domain) API */
    if (!callbacks->GetModuleFunctionTable(NVTX_CB_MODULE_CORE, &table, &table_size)
            || table == NULL) {
        return 0;
    }
    set_callback(table, table_size, NVTX_CBID_CORE_RangePushA,
            (NvtxFunctionPointer)DLB_RangePushA);
    set_callback(table, table_size, NVTX_CBID_CORE_RangePushEx,
            (NvtxFunctionPointer)DLB_RangePushEx);
    set_callback(table, table_size, NVTX_CBID_CORE_RangePop,
            (NvtxFunctionPointer)DLB_RangePop);

    /* Domain API */
    if (!callbacks->GetModuleFunctionTable(NVTX_CB_MODULE_CORE2, &table, &table_size)
            || table == NULL) {
        return 0;
    }
    set_callback(table, table_size, NVTX_CBID_CORE2_DomainCreateA,
            (NvtxFunctionPointer)DLB_DomainCreateA);
    set_callback(table, table_size, NVTX_CBID_CORE2_DomainDestroy,
            (NvtxFunctionPointer)DLB_DomainDestroy);
    set_callback(table, table_size, NVTX_CBID_CORE2_DomainRegisterStringA,
            (NvtxFunctionPointer)DLB_DomainRegisterStringA);
    set_callback(table, table_size, NVTX_CBID_CORE2_DomainRangePushEx,
            (NvtxFunctionPointer)DLB_DomainRangePushEx);
    set_callback(table, table_size, NVTX_CBID_CORE2_DomainRangePop,
            (NvtxFunctionPointer)DLB_DomainRangePop);

    static atomic_bool nvtx_enabled_info_printed = false;
    if (DLB_ATOMIC_EXCH_RLX(&nvtx_enabled_info_printed, true) == false) {
        verbose0(VB_TALP, "TALP: NVTX ranges will be reported as monitoring regions");
    }

    return 1;
}

/* Static injection, only used if DLB is statically linked into the module
 * using NVTX (e.g., unit tests) and NVTX_INJECTION64_PATH is not set. It has
 * no effect when DLB is a shared library, since NVTX binds this symbol at
 * link time of each module. */
NvtxInitializeInjectionNvtxFunc_t InitializeInjectionNvtx2_fnptr = InitializeInjectionNvtx2;
