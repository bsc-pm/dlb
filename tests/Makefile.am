#################################################################################
#  Copyright 2009-2026 Barcelona Supercomputing Center                          #
#                                                                               #
#  This file is part of the DLB library.                                        #
#                                                                               #
#  DLB is free software: you can redistribute it and/or modify                  #
#  it under the terms of the GNU Lesser General Public License as published by  #
#  the Free Software Foundation, either version 3 of the License, or            #
#  (at your option) any later version.                                          #
#                                                                               #
#  DLB is distributed in the hope that it will be useful,                       #
#  but WITHOUT ANY WARRANTY; without even the implied warranty of               #
#  MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the                #
#  GNU Lesser General Public License for more details.                          #
#                                                                               #
#  You should have received a copy of the GNU Lesser General Public License     #
#  along with DLB.  If not, see <https://www.gnu.org/licenses/>.                #
#################################################################################

# GENERATED FILE. DO NOT EDIT.
#
# Generated from the Meson test definitions by scripts/gen_autotools_tests.py.
# To regenerate, run from the top source directory:
#
#     python3 scripts/gen_autotools_tests.py
#

COMMON_CPPFLAGS = -I$(top_builddir) -I$(top_builddir)/src -I$(top_srcdir)/src -I$(top_srcdir)/src/apis -I$(top_srcdir)/tests/unit
COMMON_CFLAGS = $(AC_CFLAGS)
COMMON_FCFLAGS = $(AC_FCFLAGS) -I$(top_srcdir)/src/apis
AM_LDFLAGS = $(AC_LDFLAGS) -static

if HAVE_HWLOC
COMMON_CPPFLAGS += $(HWLOC_CPPFLAGS) -DHWLOC_LIB
AM_LDFLAGS += $(HWLOC_LDFLAGS)
endif

if HAVE_NVTX
COMMON_CPPFLAGS += $(NVTX_CPPFLAGS)
endif

AM_CPPFLAGS = $(COMMON_CPPFLAGS) $(PERFO_CPPFLAGS)
AM_CFLAGS = $(COMMON_CFLAGS) $(PERFO_CFLAGS)
AM_FCFLAGS = $(COMMON_FCFLAGS) $(PERFO_FCFLAGS)
LDADD = $(top_builddir)/libdlb.la

AM_TESTS_ENVIRONMENT = \
  PYTHONPATH='$(abs_top_builddir)/src/apis/python_bindings'; export PYTHONPATH; \
  DLB_ABI_DIR='$(top_srcdir)/tests/abi'; export DLB_ABI_DIR; \
  DLB_LIB_DIR='$(top_builddir)/.libs'; export DLB_LIB_DIR;

check_PROGRAMS =
XFAIL_TESTS =

check_PROGRAMS += array_template_00
array_template_00_SOURCES = unit/00_support/array_template_00.c

check_PROGRAMS += atomic_00
atomic_00_SOURCES = unit/00_support/atomic_00.c

check_PROGRAMS += debug_00
debug_00_SOURCES = unit/00_support/debug_00.c

check_PROGRAMS += env_00
env_00_SOURCES = unit/00_support/env_00.c

check_PROGRAMS += errors_00
errors_00_SOURCES = unit/00_support/errors_00.c

check_PROGRAMS += gtree_00
gtree_00_SOURCES = unit/00_support/gtree_00.c

check_PROGRAMS += mask_00
mask_00_SOURCES = unit/00_support/mask_00.c

check_PROGRAMS += mask_01
mask_01_SOURCES = unit/00_support/mask_01.c

check_PROGRAMS += mask_02
mask_02_SOURCES = unit/00_support/mask_02.c

check_PROGRAMS += mask_03
mask_03_SOURCES = unit/00_support/mask_03.c

check_PROGRAMS += mytime_00
mytime_00_SOURCES = unit/00_support/mytime_00.c

check_PROGRAMS += options_00
options_00_SOURCES = unit/00_support/options_00.c

check_PROGRAMS += queue_template_00
queue_template_00_SOURCES = unit/00_support/queue_template_00.c

check_PROGRAMS += queues_00
queues_00_SOURCES = unit/00_support/queues_00.c

check_PROGRAMS += small_array_00
small_array_00_SOURCES = unit/00_support/small_array_00.c

check_PROGRAMS += talp_output_00
talp_output_00_SOURCES = unit/00_support/talp_output_00.c

check_PROGRAMS += types_00
types_00_SOURCES = unit/00_support/types_00.c

check_PROGRAMS += omptm_free_agents_00
omptm_free_agents_00_SOURCES = unit/01_pm/omptm_free_agents_00.c

check_PROGRAMS += omptm_omp5_00
omptm_omp5_00_SOURCES = unit/01_pm/omptm_omp5_00.c

check_PROGRAMS += omptm_role_shift_00
omptm_role_shift_00_SOURCES = unit/01_pm/omptm_role_shift_00.c

check_PROGRAMS += omptool_00
omptool_00_SOURCES = unit/01_pm/omptool_00.c

check_PROGRAMS += pm_00
pm_00_SOURCES = unit/01_pm/pm_00.c

check_PROGRAMS += async_00
async_00_SOURCES = unit/02_shmem/async_00.c

check_PROGRAMS += barrier_00
barrier_00_SOURCES = unit/02_shmem/barrier_00.c

check_PROGRAMS += barrier_01
barrier_01_SOURCES = unit/02_shmem/barrier_01.c

check_PROGRAMS += cpuinfo_00
cpuinfo_00_SOURCES = unit/02_shmem/cpuinfo_00.c

check_PROGRAMS += cpuinfo_01_async
cpuinfo_01_async_SOURCES = unit/02_shmem/cpuinfo_01.c

check_PROGRAMS += cpuinfo_01_poll
cpuinfo_01_poll_SOURCES = unit/02_shmem/cpuinfo_01.c

check_PROGRAMS += cpuinfo_02_async
cpuinfo_02_async_SOURCES = unit/02_shmem/cpuinfo_02.c

check_PROGRAMS += cpuinfo_02_poll
cpuinfo_02_poll_SOURCES = unit/02_shmem/cpuinfo_02.c

check_PROGRAMS += cpuinfo_03_async
cpuinfo_03_async_SOURCES = unit/02_shmem/cpuinfo_03.c

check_PROGRAMS += cpuinfo_03_poll
cpuinfo_03_poll_SOURCES = unit/02_shmem/cpuinfo_03.c

check_PROGRAMS += cpuinfo_get_binding_00
cpuinfo_get_binding_00_SOURCES = unit/02_shmem/cpuinfo_get_binding_00.c

check_PROGRAMS += cpuinfo_get_binding_01
cpuinfo_get_binding_01_SOURCES = unit/02_shmem/cpuinfo_get_binding_01.c

check_PROGRAMS += cpuinfo_procinfo_sync_00
cpuinfo_procinfo_sync_00_SOURCES = unit/02_shmem/cpuinfo_procinfo_sync_00.c

check_PROGRAMS += cpuinfo_procinfo_sync_01
cpuinfo_procinfo_sync_01_SOURCES = unit/02_shmem/cpuinfo_procinfo_sync_01.c

check_PROGRAMS += printer_00
printer_00_SOURCES = unit/02_shmem/printer_00.c

check_PROGRAMS += procinfo_00
procinfo_00_SOURCES = unit/02_shmem/procinfo_00.c

check_PROGRAMS += procinfo_01
procinfo_01_SOURCES = unit/02_shmem/procinfo_01.c

check_PROGRAMS += procinfo_03
procinfo_03_SOURCES = unit/02_shmem/procinfo_03.c

check_PROGRAMS += procinfo_04
procinfo_04_SOURCES = unit/02_shmem/procinfo_04.c

check_PROGRAMS += shmem_00
shmem_00_SOURCES = unit/02_shmem/shmem_00.c

check_PROGRAMS += shmem_01
shmem_01_SOURCES = unit/02_shmem/shmem_01.c

check_PROGRAMS += shmem_02
shmem_02_SOURCES = unit/02_shmem/shmem_02.c

check_PROGRAMS += shmem_abort_00
shmem_abort_00_SOURCES = unit/02_shmem/shmem_abort_00.c

check_PROGRAMS += shmem_abort_01
shmem_abort_01_SOURCES = unit/02_shmem/shmem_abort_01.c

check_PROGRAMS += shmem_cleanup_00
shmem_cleanup_00_SOURCES = unit/02_shmem/shmem_cleanup_00.c

check_PROGRAMS += shmem_fail_00
shmem_fail_00_SOURCES = unit/02_shmem/shmem_fail_00.c
XFAIL_TESTS += shmem_fail_00

check_PROGRAMS += shmem_fail_01
shmem_fail_01_SOURCES = unit/02_shmem/shmem_fail_01.c
XFAIL_TESTS += shmem_fail_01

check_PROGRAMS += shmem_lewi_async_00
shmem_lewi_async_00_SOURCES = unit/02_shmem/shmem_lewi_async_00.c

check_PROGRAMS += shmem_lewi_async_01
shmem_lewi_async_01_SOURCES = unit/02_shmem/shmem_lewi_async_01.c

check_PROGRAMS += shmem_mngo_01
shmem_mngo_01_SOURCES = unit/02_shmem/shmem_mngo_01.c

check_PROGRAMS += shmem_size_00
shmem_size_00_SOURCES = unit/02_shmem/shmem_size_00.c

check_PROGRAMS += shmem_talp_00
shmem_talp_00_SOURCES = unit/02_shmem/talp_00.c

check_PROGRAMS += shmem_versions_00
shmem_versions_00_SOURCES = unit/02_shmem/shmem_versions_00.c

check_PROGRAMS += lewi_async_00
lewi_async_00_SOURCES = unit/03_policies/lewi_async_00.c

check_PROGRAMS += lewi_async_01
lewi_async_01_SOURCES = unit/03_policies/lewi_async_01.c

check_PROGRAMS += lewi_classic_00
lewi_classic_00_SOURCES = unit/03_policies/lewi_00.c

check_PROGRAMS += lewi_mask_00
lewi_mask_00_SOURCES = unit/03_policies/lewi_mask_00.c

check_PROGRAMS += lewi_mask_01_async
lewi_mask_01_async_SOURCES = unit/03_policies/lewi_mask_01.c

check_PROGRAMS += lewi_mask_01_poll
lewi_mask_01_poll_SOURCES = unit/03_policies/lewi_mask_01.c

check_PROGRAMS += lewi_mask_02
lewi_mask_02_SOURCES = unit/03_policies/lewi_mask_02.c

check_PROGRAMS += lewi_mask_smt_00_async
lewi_mask_smt_00_async_SOURCES = unit/03_policies/lewi_mask_smt_00.c

check_PROGRAMS += lewi_mask_smt_00_poll
lewi_mask_smt_00_poll_SOURCES = unit/03_policies/lewi_mask_smt_00.c

check_PROGRAMS += drom_00
drom_00_SOURCES = unit/04_core/drom_00.c

check_PROGRAMS += lewi_00_async
lewi_00_async_SOURCES = unit/04_core/lewi_00.c

check_PROGRAMS += lewi_00_poll
lewi_00_poll_SOURCES = unit/04_core/lewi_00.c

check_PROGRAMS += mngo_00
mngo_00_SOURCES = unit/04_core/mngo_00.c

check_PROGRAMS += mngo_balancer_00
mngo_balancer_00_SOURCES = unit/04_core/mngo_balancer_00.c

check_PROGRAMS += mngo_drom_00
mngo_drom_00_SOURCES = unit/04_core/mngo_drom_00.c

check_PROGRAMS += mngo_metrics_00
mngo_metrics_00_SOURCES = unit/04_core/mngo_metrics_00.c

check_PROGRAMS += mngo_regions_00
mngo_regions_00_SOURCES = unit/04_core/mngo_regions_00.c

check_PROGRAMS += mngo_resources_00
mngo_resources_00_SOURCES = unit/04_core/mngo_resources_00.c

check_PROGRAMS += mngo_talp_00
mngo_talp_00_SOURCES = unit/04_core/mngo_talp_00.c

check_PROGRAMS += node_barrier_00
node_barrier_00_SOURCES = unit/04_core/node_barrier_00.c

check_PROGRAMS += node_barrier_01
node_barrier_01_SOURCES = unit/04_core/node_barrier_01.c

check_PROGRAMS += spd_00
spd_00_SOURCES = unit/04_core/spd_00.c

check_PROGRAMS += talp_00
talp_00_SOURCES = unit/04_core/talp_00.c

check_PROGRAMS += talp_01
talp_01_SOURCES = unit/04_core/talp_01.c

check_PROGRAMS += talp_01_lewi
talp_01_lewi_SOURCES = unit/04_core/talp_01.c

check_PROGRAMS += talp_02
talp_02_SOURCES = unit/04_core/talp_02.c

check_PROGRAMS += talp_03
talp_03_SOURCES = unit/04_core/talp_03.c

check_PROGRAMS += api_00
api_00_SOURCES = unit/05_api/api_00.c

check_PROGRAMS += api_01
api_01_SOURCES = unit/05_api/api_01.c

check_PROGRAMS += api_02
api_02_SOURCES = unit/05_api/api_02.c

check_PROGRAMS += api_barrier_00
api_barrier_00_SOURCES = unit/05_api/api_barrier_00.c

check_PROGRAMS += api_drom_00
api_drom_00_SOURCES = unit/05_api/api_drom_00.c

check_PROGRAMS += api_drom_01
api_drom_01_SOURCES = unit/05_api/api_drom_01.c

check_PROGRAMS += api_drom_02
api_drom_02_SOURCES = unit/05_api/api_drom_02.c

check_PROGRAMS += api_monitor_00
api_monitor_00_SOURCES = unit/05_api/api_monitor_00.c

check_PROGRAMS += api_monitor_01
api_monitor_01_SOURCES = unit/05_api/api_monitor_01.c

check_PROGRAMS += api_sp_00
api_sp_00_SOURCES = unit/05_api/api_sp_00.c

check_PROGRAMS += api_sp_01_async
api_sp_01_async_SOURCES = unit/05_api/api_sp_01.c

check_PROGRAMS += api_sp_01_poll
api_sp_01_poll_SOURCES = unit/05_api/api_sp_01.c

check_PROGRAMS += api_sp_03_async
api_sp_03_async_SOURCES = unit/05_api/api_sp_03.c

check_PROGRAMS += api_sp_03_poll
api_sp_03_poll_SOURCES = unit/05_api/api_sp_03.c

check_PROGRAMS += api_sp_04
api_sp_04_SOURCES = unit/05_api/api_sp_04.c

check_PROGRAMS += api_talp_00
api_talp_00_SOURCES = unit/05_api/api_talp_00.c

check_PROGRAMS += api_talp_attach_00
api_talp_attach_00_SOURCES = unit/05_api/api_talp_attach_00.c

check_PROGRAMS += api_talp_nvtx_00
api_talp_nvtx_00_SOURCES = unit/05_api/api_talp_nvtx_00.c

check_PROGRAMS += api_talp_versions_00
api_talp_versions_00_SOURCES = unit/05_api/api_talp_versions_00.c

if HAVE_FORTRAN

check_PROGRAMS += fortran_api_00
fortran_api_00_SOURCES = unit/05_api/fortran_api_00.f90

check_PROGRAMS += fortran_api_barrier_00
fortran_api_barrier_00_SOURCES = unit/05_api/fortran_api_barrier_00.f90

check_PROGRAMS += fortran_api_drom_00
fortran_api_drom_00_SOURCES = unit/05_api/fortran_api_drom_00.f90

check_PROGRAMS += fortran_api_talp_00
fortran_api_talp_00_SOURCES = unit/05_api/fortran_api_talp_00.f90

endif # HAVE_FORTRAN

if DEBUG_LIB
DEBUG_LD_ADD = $(top_builddir)/libdlb_dbg.la

check_PROGRAMS += array_template_00_dbg
array_template_00_dbg_CPPFLAGS = $(COMMON_CPPFLAGS) $(DEBUG_CPPFLAGS)
array_template_00_dbg_CFLAGS = $(COMMON_CFLAGS) $(DEBUG_CFLAGS)
array_template_00_dbg_SOURCES = unit/00_support/array_template_00.c
array_template_00_dbg_LDADD = $(DEBUG_LD_ADD)

check_PROGRAMS += atomic_00_dbg
atomic_00_dbg_CPPFLAGS = $(COMMON_CPPFLAGS) $(DEBUG_CPPFLAGS)
atomic_00_dbg_CFLAGS = $(COMMON_CFLAGS) $(DEBUG_CFLAGS)
atomic_00_dbg_SOURCES = unit/00_support/atomic_00.c
atomic_00_dbg_LDADD = $(DEBUG_LD_ADD)

check_PROGRAMS += debug_00_dbg
debug_00_dbg_CPPFLAGS = $(COMMON_CPPFLAGS) $(DEBUG_CPPFLAGS)
debug_00_dbg_CFLAGS = $(COMMON_CFLAGS) $(DEBUG_CFLAGS)
debug_00_dbg_SOURCES = unit/00_support/debug_00.c
debug_00_dbg_LDADD = $(DEBUG_LD_ADD)

check_PROGRAMS += env_00_dbg
env_00_dbg_CPPFLAGS = $(COMMON_CPPFLAGS) $(DEBUG_CPPFLAGS)
env_00_dbg_CFLAGS = $(COMMON_CFLAGS) $(DEBUG_CFLAGS)
env_00_dbg_SOURCES = unit/00_support/env_00.c
env_00_dbg_LDADD = $(DEBUG_LD_ADD)

check_PROGRAMS += errors_00_dbg
errors_00_dbg_CPPFLAGS = $(COMMON_CPPFLAGS) $(DEBUG_CPPFLAGS)
errors_00_dbg_CFLAGS = $(COMMON_CFLAGS) $(DEBUG_CFLAGS)
errors_00_dbg_SOURCES = unit/00_support/errors_00.c
errors_00_dbg_LDADD = $(DEBUG_LD_ADD)

check_PROGRAMS += gtree_00_dbg
gtree_00_dbg_CPPFLAGS = $(COMMON_CPPFLAGS) $(DEBUG_CPPFLAGS)
gtree_00_dbg_CFLAGS = $(COMMON_CFLAGS) $(DEBUG_CFLAGS)
gtree_00_dbg_SOURCES = unit/00_support/gtree_00.c
gtree_00_dbg_LDADD = $(DEBUG_LD_ADD)

check_PROGRAMS += mask_00_dbg
mask_00_dbg_CPPFLAGS = $(COMMON_CPPFLAGS) $(DEBUG_CPPFLAGS)
mask_00_dbg_CFLAGS = $(COMMON_CFLAGS) $(DEBUG_CFLAGS)
mask_00_dbg_SOURCES = unit/00_support/mask_00.c
mask_00_dbg_LDADD = $(DEBUG_LD_ADD)

check_PROGRAMS += mask_01_dbg
mask_01_dbg_CPPFLAGS = $(COMMON_CPPFLAGS) $(DEBUG_CPPFLAGS)
mask_01_dbg_CFLAGS = $(COMMON_CFLAGS) $(DEBUG_CFLAGS)
mask_01_dbg_SOURCES = unit/00_support/mask_01.c
mask_01_dbg_LDADD = $(DEBUG_LD_ADD)

check_PROGRAMS += mask_02_dbg
mask_02_dbg_CPPFLAGS = $(COMMON_CPPFLAGS) $(DEBUG_CPPFLAGS)
mask_02_dbg_CFLAGS = $(COMMON_CFLAGS) $(DEBUG_CFLAGS)
mask_02_dbg_SOURCES = unit/00_support/mask_02.c
mask_02_dbg_LDADD = $(DEBUG_LD_ADD)

check_PROGRAMS += mask_03_dbg
mask_03_dbg_CPPFLAGS = $(COMMON_CPPFLAGS) $(DEBUG_CPPFLAGS)
mask_03_dbg_CFLAGS = $(COMMON_CFLAGS) $(DEBUG_CFLAGS)
mask_03_dbg_SOURCES = unit/00_support/mask_03.c
mask_03_dbg_LDADD = $(DEBUG_LD_ADD)

check_PROGRAMS += mytime_00_dbg
mytime_00_dbg_CPPFLAGS = $(COMMON_CPPFLAGS) $(DEBUG_CPPFLAGS)
mytime_00_dbg_CFLAGS = $(COMMON_CFLAGS) $(DEBUG_CFLAGS)
mytime_00_dbg_SOURCES = unit/00_support/mytime_00.c
mytime_00_dbg_LDADD = $(DEBUG_LD_ADD)

check_PROGRAMS += options_00_dbg
options_00_dbg_CPPFLAGS = $(COMMON_CPPFLAGS) $(DEBUG_CPPFLAGS)
options_00_dbg_CFLAGS = $(COMMON_CFLAGS) $(DEBUG_CFLAGS)
options_00_dbg_SOURCES = unit/00_support/options_00.c
options_00_dbg_LDADD = $(DEBUG_LD_ADD)

check_PROGRAMS += queue_template_00_dbg
queue_template_00_dbg_CPPFLAGS = $(COMMON_CPPFLAGS) $(DEBUG_CPPFLAGS)
queue_template_00_dbg_CFLAGS = $(COMMON_CFLAGS) $(DEBUG_CFLAGS)
queue_template_00_dbg_SOURCES = unit/00_support/queue_template_00.c
queue_template_00_dbg_LDADD = $(DEBUG_LD_ADD)

check_PROGRAMS += queues_00_dbg
queues_00_dbg_CPPFLAGS = $(COMMON_CPPFLAGS) $(DEBUG_CPPFLAGS)
queues_00_dbg_CFLAGS = $(COMMON_CFLAGS) $(DEBUG_CFLAGS)
queues_00_dbg_SOURCES = unit/00_support/queues_00.c
queues_00_dbg_LDADD = $(DEBUG_LD_ADD)

check_PROGRAMS += small_array_00_dbg
small_array_00_dbg_CPPFLAGS = $(COMMON_CPPFLAGS) $(DEBUG_CPPFLAGS)
small_array_00_dbg_CFLAGS = $(COMMON_CFLAGS) $(DEBUG_CFLAGS)
small_array_00_dbg_SOURCES = unit/00_support/small_array_00.c
small_array_00_dbg_LDADD = $(DEBUG_LD_ADD)

check_PROGRAMS += talp_output_00_dbg
talp_output_00_dbg_CPPFLAGS = $(COMMON_CPPFLAGS) $(DEBUG_CPPFLAGS)
talp_output_00_dbg_CFLAGS = $(COMMON_CFLAGS) $(DEBUG_CFLAGS)
talp_output_00_dbg_SOURCES = unit/00_support/talp_output_00.c
talp_output_00_dbg_LDADD = $(DEBUG_LD_ADD)

check_PROGRAMS += types_00_dbg
types_00_dbg_CPPFLAGS = $(COMMON_CPPFLAGS) $(DEBUG_CPPFLAGS)
types_00_dbg_CFLAGS = $(COMMON_CFLAGS) $(DEBUG_CFLAGS)
types_00_dbg_SOURCES = unit/00_support/types_00.c
types_00_dbg_LDADD = $(DEBUG_LD_ADD)

check_PROGRAMS += omptm_free_agents_00_dbg
omptm_free_agents_00_dbg_CPPFLAGS = $(COMMON_CPPFLAGS) $(DEBUG_CPPFLAGS)
omptm_free_agents_00_dbg_CFLAGS = $(COMMON_CFLAGS) $(DEBUG_CFLAGS)
omptm_free_agents_00_dbg_SOURCES = unit/01_pm/omptm_free_agents_00.c
omptm_free_agents_00_dbg_LDADD = $(DEBUG_LD_ADD)

check_PROGRAMS += omptm_omp5_00_dbg
omptm_omp5_00_dbg_CPPFLAGS = $(COMMON_CPPFLAGS) $(DEBUG_CPPFLAGS)
omptm_omp5_00_dbg_CFLAGS = $(COMMON_CFLAGS) $(DEBUG_CFLAGS)
omptm_omp5_00_dbg_SOURCES = unit/01_pm/omptm_omp5_00.c
omptm_omp5_00_dbg_LDADD = $(DEBUG_LD_ADD)

check_PROGRAMS += omptm_role_shift_00_dbg
omptm_role_shift_00_dbg_CPPFLAGS = $(COMMON_CPPFLAGS) $(DEBUG_CPPFLAGS)
omptm_role_shift_00_dbg_CFLAGS = $(COMMON_CFLAGS) $(DEBUG_CFLAGS)
omptm_role_shift_00_dbg_SOURCES = unit/01_pm/omptm_role_shift_00.c
omptm_role_shift_00_dbg_LDADD = $(DEBUG_LD_ADD)

check_PROGRAMS += omptool_00_dbg
omptool_00_dbg_CPPFLAGS = $(COMMON_CPPFLAGS) $(DEBUG_CPPFLAGS)
omptool_00_dbg_CFLAGS = $(COMMON_CFLAGS) $(DEBUG_CFLAGS)
omptool_00_dbg_SOURCES = unit/01_pm/omptool_00.c
omptool_00_dbg_LDADD = $(DEBUG_LD_ADD)

check_PROGRAMS += pm_00_dbg
pm_00_dbg_CPPFLAGS = $(COMMON_CPPFLAGS) $(DEBUG_CPPFLAGS)
pm_00_dbg_CFLAGS = $(COMMON_CFLAGS) $(DEBUG_CFLAGS)
pm_00_dbg_SOURCES = unit/01_pm/pm_00.c
pm_00_dbg_LDADD = $(DEBUG_LD_ADD)

check_PROGRAMS += async_00_dbg
async_00_dbg_CPPFLAGS = $(COMMON_CPPFLAGS) $(DEBUG_CPPFLAGS)
async_00_dbg_CFLAGS = $(COMMON_CFLAGS) $(DEBUG_CFLAGS)
async_00_dbg_SOURCES = unit/02_shmem/async_00.c
async_00_dbg_LDADD = $(DEBUG_LD_ADD)

check_PROGRAMS += barrier_00_dbg
barrier_00_dbg_CPPFLAGS = $(COMMON_CPPFLAGS) $(DEBUG_CPPFLAGS)
barrier_00_dbg_CFLAGS = $(COMMON_CFLAGS) $(DEBUG_CFLAGS)
barrier_00_dbg_SOURCES = unit/02_shmem/barrier_00.c
barrier_00_dbg_LDADD = $(DEBUG_LD_ADD)

check_PROGRAMS += barrier_01_dbg
barrier_01_dbg_CPPFLAGS = $(COMMON_CPPFLAGS) $(DEBUG_CPPFLAGS)
barrier_01_dbg_CFLAGS = $(COMMON_CFLAGS) $(DEBUG_CFLAGS)
barrier_01_dbg_SOURCES = unit/02_shmem/barrier_01.c
barrier_01_dbg_LDADD = $(DEBUG_LD_ADD)

check_PROGRAMS += cpuinfo_00_dbg
cpuinfo_00_dbg_CPPFLAGS = $(COMMON_CPPFLAGS) $(DEBUG_CPPFLAGS)
cpuinfo_00_dbg_CFLAGS = $(COMMON_CFLAGS) $(DEBUG_CFLAGS)
cpuinfo_00_dbg_SOURCES = unit/02_shmem/cpuinfo_00.c
cpuinfo_00_dbg_LDADD = $(DEBUG_LD_ADD)

check_PROGRAMS += cpuinfo_01_async_dbg
cpuinfo_01_async_dbg_CPPFLAGS = $(COMMON_CPPFLAGS) $(DEBUG_CPPFLAGS)
cpuinfo_01_async_dbg_CFLAGS = $(COMMON_CFLAGS) $(DEBUG_CFLAGS)
cpuinfo_01_async_dbg_SOURCES = unit/02_shmem/cpuinfo_01.c
cpuinfo_01_async_dbg_LDADD = $(DEBUG_LD_ADD)

check_PROGRAMS += cpuinfo_01_poll_dbg
cpuinfo_01_poll_dbg_CPPFLAGS = $(COMMON_CPPFLAGS) $(DEBUG_CPPFLAGS)
cpuinfo_01_poll_dbg_CFLAGS = $(COMMON_CFLAGS) $(DEBUG_CFLAGS)
cpuinfo_01_poll_dbg_SOURCES = unit/02_shmem/cpuinfo_01.c
cpuinfo_01_poll_dbg_LDADD = $(DEBUG_LD_ADD)

check_PROGRAMS += cpuinfo_02_async_dbg
cpuinfo_02_async_dbg_CPPFLAGS = $(COMMON_CPPFLAGS) $(DEBUG_CPPFLAGS)
cpuinfo_02_async_dbg_CFLAGS = $(COMMON_CFLAGS) $(DEBUG_CFLAGS)
cpuinfo_02_async_dbg_SOURCES = unit/02_shmem/cpuinfo_02.c
cpuinfo_02_async_dbg_LDADD = $(DEBUG_LD_ADD)

check_PROGRAMS += cpuinfo_02_poll_dbg
cpuinfo_02_poll_dbg_CPPFLAGS = $(COMMON_CPPFLAGS) $(DEBUG_CPPFLAGS)
cpuinfo_02_poll_dbg_CFLAGS = $(COMMON_CFLAGS) $(DEBUG_CFLAGS)
cpuinfo_02_poll_dbg_SOURCES = unit/02_shmem/cpuinfo_02.c
cpuinfo_02_poll_dbg_LDADD = $(DEBUG_LD_ADD)

check_PROGRAMS += cpuinfo_03_async_dbg
cpuinfo_03_async_dbg_CPPFLAGS = $(COMMON_CPPFLAGS) $(DEBUG_CPPFLAGS)
cpuinfo_03_async_dbg_CFLAGS = $(COMMON_CFLAGS) $(DEBUG_CFLAGS)
cpuinfo_03_async_dbg_SOURCES = unit/02_shmem/cpuinfo_03.c
cpuinfo_03_async_dbg_LDADD = $(DEBUG_LD_ADD)

check_PROGRAMS += cpuinfo_03_poll_dbg
cpuinfo_03_poll_dbg_CPPFLAGS = $(COMMON_CPPFLAGS) $(DEBUG_CPPFLAGS)
cpuinfo_03_poll_dbg_CFLAGS = $(COMMON_CFLAGS) $(DEBUG_CFLAGS)
cpuinfo_03_poll_dbg_SOURCES = unit/02_shmem/cpuinfo_03.c
cpuinfo_03_poll_dbg_LDADD = $(DEBUG_LD_ADD)

check_PROGRAMS += cpuinfo_get_binding_00_dbg
cpuinfo_get_binding_00_dbg_CPPFLAGS = $(COMMON_CPPFLAGS) $(DEBUG_CPPFLAGS)
cpuinfo_get_binding_00_dbg_CFLAGS = $(COMMON_CFLAGS) $(DEBUG_CFLAGS)
cpuinfo_get_binding_00_dbg_SOURCES = unit/02_shmem/cpuinfo_get_binding_00.c
cpuinfo_get_binding_00_dbg_LDADD = $(DEBUG_LD_ADD)

check_PROGRAMS += cpuinfo_get_binding_01_dbg
cpuinfo_get_binding_01_dbg_CPPFLAGS = $(COMMON_CPPFLAGS) $(DEBUG_CPPFLAGS)
cpuinfo_get_binding_01_dbg_CFLAGS = $(COMMON_CFLAGS) $(DEBUG_CFLAGS)
cpuinfo_get_binding_01_dbg_SOURCES = unit/02_shmem/cpuinfo_get_binding_01.c
cpuinfo_get_binding_01_dbg_LDADD = $(DEBUG_LD_ADD)

check_PROGRAMS += cpuinfo_procinfo_sync_00_dbg
cpuinfo_procinfo_sync_00_dbg_CPPFLAGS = $(COMMON_CPPFLAGS) $(DEBUG_CPPFLAGS)
cpuinfo_procinfo_sync_00_dbg_CFLAGS = $(COMMON_CFLAGS) $(DEBUG_CFLAGS)
cpuinfo_procinfo_sync_00_dbg_SOURCES = unit/02_shmem/cpuinfo_procinfo_sync_00.c
cpuinfo_procinfo_sync_00_dbg_LDADD = $(DEBUG_LD_ADD)

check_PROGRAMS += cpuinfo_procinfo_sync_01_dbg
cpuinfo_procinfo_sync_01_dbg_CPPFLAGS = $(COMMON_CPPFLAGS) $(DEBUG_CPPFLAGS)
cpuinfo_procinfo_sync_01_dbg_CFLAGS = $(COMMON_CFLAGS) $(DEBUG_CFLAGS)
cpuinfo_procinfo_sync_01_dbg_SOURCES = unit/02_shmem/cpuinfo_procinfo_sync_01.c
cpuinfo_procinfo_sync_01_dbg_LDADD = $(DEBUG_LD_ADD)

check_PROGRAMS += printer_00_dbg
printer_00_dbg_CPPFLAGS = $(COMMON_CPPFLAGS) $(DEBUG_CPPFLAGS)
printer_00_dbg_CFLAGS = $(COMMON_CFLAGS) $(DEBUG_CFLAGS)
printer_00_dbg_SOURCES = unit/02_shmem/printer_00.c
printer_00_dbg_LDADD = $(DEBUG_LD_ADD)

check_PROGRAMS += procinfo_00_dbg
procinfo_00_dbg_CPPFLAGS = $(COMMON_CPPFLAGS) $(DEBUG_CPPFLAGS)
procinfo_00_dbg_CFLAGS = $(COMMON_CFLAGS) $(DEBUG_CFLAGS)
procinfo_00_dbg_SOURCES = unit/02_shmem/procinfo_00.c
procinfo_00_dbg_LDADD = $(DEBUG_LD_ADD)

check_PROGRAMS += procinfo_01_dbg
procinfo_01_dbg_CPPFLAGS = $(COMMON_CPPFLAGS) $(DEBUG_CPPFLAGS)
procinfo_01_dbg_CFLAGS = $(COMMON_CFLAGS) $(DEBUG_CFLAGS)
procinfo_01_dbg_SOURCES = unit/02_shmem/procinfo_01.c
procinfo_01_dbg_LDADD = $(DEBUG_LD_ADD)

check_PROGRAMS += procinfo_03_dbg
procinfo_03_dbg_CPPFLAGS = $(COMMON_CPPFLAGS) $(DEBUG_CPPFLAGS)
procinfo_03_dbg_CFLAGS = $(COMMON_CFLAGS) $(DEBUG_CFLAGS)
procinfo_03_dbg_SOURCES = unit/02_shmem/procinfo_03.c
procinfo_03_dbg_LDADD = $(DEBUG_LD_ADD)

check_PROGRAMS += procinfo_04_dbg
procinfo_04_dbg_CPPFLAGS = $(COMMON_CPPFLAGS) $(DEBUG_CPPFLAGS)
procinfo_04_dbg_CFLAGS = $(COMMON_CFLAGS) $(DEBUG_CFLAGS)
procinfo_04_dbg_SOURCES = unit/02_shmem/procinfo_04.c
procinfo_04_dbg_LDADD = $(DEBUG_LD_ADD)

check_PROGRAMS += shmem_00_dbg
shmem_00_dbg_CPPFLAGS = $(COMMON_CPPFLAGS) $(DEBUG_CPPFLAGS)
shmem_00_dbg_CFLAGS = $(COMMON_CFLAGS) $(DEBUG_CFLAGS)
shmem_00_dbg_SOURCES = unit/02_shmem/shmem_00.c
shmem_00_dbg_LDADD = $(DEBUG_LD_ADD)

check_PROGRAMS += shmem_01_dbg
shmem_01_dbg_CPPFLAGS = $(COMMON_CPPFLAGS) $(DEBUG_CPPFLAGS)
shmem_01_dbg_CFLAGS = $(COMMON_CFLAGS) $(DEBUG_CFLAGS)
shmem_01_dbg_SOURCES = unit/02_shmem/shmem_01.c
shmem_01_dbg_LDADD = $(DEBUG_LD_ADD)

check_PROGRAMS += shmem_02_dbg
shmem_02_dbg_CPPFLAGS = $(COMMON_CPPFLAGS) $(DEBUG_CPPFLAGS)
shmem_02_dbg_CFLAGS = $(COMMON_CFLAGS) $(DEBUG_CFLAGS)
shmem_02_dbg_SOURCES = unit/02_shmem/shmem_02.c
shmem_02_dbg_LDADD = $(DEBUG_LD_ADD)

check_PROGRAMS += shmem_abort_00_dbg
shmem_abort_00_dbg_CPPFLAGS = $(COMMON_CPPFLAGS) $(DEBUG_CPPFLAGS)
shmem_abort_00_dbg_CFLAGS = $(COMMON_CFLAGS) $(DEBUG_CFLAGS)
shmem_abort_00_dbg_SOURCES = unit/02_shmem/shmem_abort_00.c
shmem_abort_00_dbg_LDADD = $(DEBUG_LD_ADD)

check_PROGRAMS += shmem_abort_01_dbg
shmem_abort_01_dbg_CPPFLAGS = $(COMMON_CPPFLAGS) $(DEBUG_CPPFLAGS)
shmem_abort_01_dbg_CFLAGS = $(COMMON_CFLAGS) $(DEBUG_CFLAGS)
shmem_abort_01_dbg_SOURCES = unit/02_shmem/shmem_abort_01.c
shmem_abort_01_dbg_LDADD = $(DEBUG_LD_ADD)

check_PROGRAMS += shmem_cleanup_00_dbg
shmem_cleanup_00_dbg_CPPFLAGS = $(COMMON_CPPFLAGS) $(DEBUG_CPPFLAGS)
shmem_cleanup_00_dbg_CFLAGS = $(COMMON_CFLAGS) $(DEBUG_CFLAGS)
shmem_cleanup_00_dbg_SOURCES = unit/02_shmem/shmem_cleanup_00.c
shmem_cleanup_00_dbg_LDADD = $(DEBUG_LD_ADD)

check_PROGRAMS += shmem_fail_00_dbg
shmem_fail_00_dbg_CPPFLAGS = $(COMMON_CPPFLAGS) $(DEBUG_CPPFLAGS)
shmem_fail_00_dbg_CFLAGS = $(COMMON_CFLAGS) $(DEBUG_CFLAGS)
shmem_fail_00_dbg_SOURCES = unit/02_shmem/shmem_fail_00.c
shmem_fail_00_dbg_LDADD = $(DEBUG_LD_ADD)
XFAIL_TESTS += shmem_fail_00_dbg

check_PROGRAMS += shmem_fail_01_dbg
shmem_fail_01_dbg_CPPFLAGS = $(COMMON_CPPFLAGS) $(DEBUG_CPPFLAGS)
shmem_fail_01_dbg_CFLAGS = $(COMMON_CFLAGS) $(DEBUG_CFLAGS)
shmem_fail_01_dbg_SOURCES = unit/02_shmem/shmem_fail_01.c
shmem_fail_01_dbg_LDADD = $(DEBUG_LD_ADD)
XFAIL_TESTS += shmem_fail_01_dbg

check_PROGRAMS += shmem_lewi_async_00_dbg
shmem_lewi_async_00_dbg_CPPFLAGS = $(COMMON_CPPFLAGS) $(DEBUG_CPPFLAGS)
shmem_lewi_async_00_dbg_CFLAGS = $(COMMON_CFLAGS) $(DEBUG_CFLAGS)
shmem_lewi_async_00_dbg_SOURCES = unit/02_shmem/shmem_lewi_async_00.c
shmem_lewi_async_00_dbg_LDADD = $(DEBUG_LD_ADD)

check_PROGRAMS += shmem_lewi_async_01_dbg
shmem_lewi_async_01_dbg_CPPFLAGS = $(COMMON_CPPFLAGS) $(DEBUG_CPPFLAGS)
shmem_lewi_async_01_dbg_CFLAGS = $(COMMON_CFLAGS) $(DEBUG_CFLAGS)
shmem_lewi_async_01_dbg_SOURCES = unit/02_shmem/shmem_lewi_async_01.c
shmem_lewi_async_01_dbg_LDADD = $(DEBUG_LD_ADD)

check_PROGRAMS += shmem_mngo_01_dbg
shmem_mngo_01_dbg_CPPFLAGS = $(COMMON_CPPFLAGS) $(DEBUG_CPPFLAGS)
shmem_mngo_01_dbg_CFLAGS = $(COMMON_CFLAGS) $(DEBUG_CFLAGS)
shmem_mngo_01_dbg_SOURCES = unit/02_shmem/shmem_mngo_01.c
shmem_mngo_01_dbg_LDADD = $(DEBUG_LD_ADD)

check_PROGRAMS += shmem_size_00_dbg
shmem_size_00_dbg_CPPFLAGS = $(COMMON_CPPFLAGS) $(DEBUG_CPPFLAGS)
shmem_size_00_dbg_CFLAGS = $(COMMON_CFLAGS) $(DEBUG_CFLAGS)
shmem_size_00_dbg_SOURCES = unit/02_shmem/shmem_size_00.c
shmem_size_00_dbg_LDADD = $(DEBUG_LD_ADD)

check_PROGRAMS += shmem_talp_00_dbg
shmem_talp_00_dbg_CPPFLAGS = $(COMMON_CPPFLAGS) $(DEBUG_CPPFLAGS)
shmem_talp_00_dbg_CFLAGS = $(COMMON_CFLAGS) $(DEBUG_CFLAGS)
shmem_talp_00_dbg_SOURCES = unit/02_shmem/talp_00.c
shmem_talp_00_dbg_LDADD = $(DEBUG_LD_ADD)

check_PROGRAMS += shmem_versions_00_dbg
shmem_versions_00_dbg_CPPFLAGS = $(COMMON_CPPFLAGS) $(DEBUG_CPPFLAGS)
shmem_versions_00_dbg_CFLAGS = $(COMMON_CFLAGS) $(DEBUG_CFLAGS)
shmem_versions_00_dbg_SOURCES = unit/02_shmem/shmem_versions_00.c
shmem_versions_00_dbg_LDADD = $(DEBUG_LD_ADD)

check_PROGRAMS += lewi_async_00_dbg
lewi_async_00_dbg_CPPFLAGS = $(COMMON_CPPFLAGS) $(DEBUG_CPPFLAGS)
lewi_async_00_dbg_CFLAGS = $(COMMON_CFLAGS) $(DEBUG_CFLAGS)
lewi_async_00_dbg_SOURCES = unit/03_policies/lewi_async_00.c
lewi_async_00_dbg_LDADD = $(DEBUG_LD_ADD)

check_PROGRAMS += lewi_async_01_dbg
lewi_async_01_dbg_CPPFLAGS = $(COMMON_CPPFLAGS) $(DEBUG_CPPFLAGS)
lewi_async_01_dbg_CFLAGS = $(COMMON_CFLAGS) $(DEBUG_CFLAGS)
lewi_async_01_dbg_SOURCES = unit/03_policies/lewi_async_01.c
lewi_async_01_dbg_LDADD = $(DEBUG_LD_ADD)

check_PROGRAMS += lewi_classic_00_dbg
lewi_classic_00_dbg_CPPFLAGS = $(COMMON_CPPFLAGS) $(DEBUG_CPPFLAGS)
lewi_classic_00_dbg_CFLAGS = $(COMMON_CFLAGS) $(DEBUG_CFLAGS)
lewi_classic_00_dbg_SOURCES = unit/03_policies/lewi_00.c
lewi_classic_00_dbg_LDADD = $(DEBUG_LD_ADD)

check_PROGRAMS += lewi_mask_00_dbg
lewi_mask_00_dbg_CPPFLAGS = $(COMMON_CPPFLAGS) $(DEBUG_CPPFLAGS)
lewi_mask_00_dbg_CFLAGS = $(COMMON_CFLAGS) $(DEBUG_CFLAGS)
lewi_mask_00_dbg_SOURCES = unit/03_policies/lewi_mask_00.c
lewi_mask_00_dbg_LDADD = $(DEBUG_LD_ADD)

check_PROGRAMS += lewi_mask_01_async_dbg
lewi_mask_01_async_dbg_CPPFLAGS = $(COMMON_CPPFLAGS) $(DEBUG_CPPFLAGS)
lewi_mask_01_async_dbg_CFLAGS = $(COMMON_CFLAGS) $(DEBUG_CFLAGS)
lewi_mask_01_async_dbg_SOURCES = unit/03_policies/lewi_mask_01.c
lewi_mask_01_async_dbg_LDADD = $(DEBUG_LD_ADD)

check_PROGRAMS += lewi_mask_01_poll_dbg
lewi_mask_01_poll_dbg_CPPFLAGS = $(COMMON_CPPFLAGS) $(DEBUG_CPPFLAGS)
lewi_mask_01_poll_dbg_CFLAGS = $(COMMON_CFLAGS) $(DEBUG_CFLAGS)
lewi_mask_01_poll_dbg_SOURCES = unit/03_policies/lewi_mask_01.c
lewi_mask_01_poll_dbg_LDADD = $(DEBUG_LD_ADD)

check_PROGRAMS += lewi_mask_02_dbg
lewi_mask_02_dbg_CPPFLAGS = $(COMMON_CPPFLAGS) $(DEBUG_CPPFLAGS)
lewi_mask_02_dbg_CFLAGS = $(COMMON_CFLAGS) $(DEBUG_CFLAGS)
lewi_mask_02_dbg_SOURCES = unit/03_policies/lewi_mask_02.c
lewi_mask_02_dbg_LDADD = $(DEBUG_LD_ADD)

check_PROGRAMS += lewi_mask_smt_00_async_dbg
lewi_mask_smt_00_async_dbg_CPPFLAGS = $(COMMON_CPPFLAGS) $(DEBUG_CPPFLAGS)
lewi_mask_smt_00_async_dbg_CFLAGS = $(COMMON_CFLAGS) $(DEBUG_CFLAGS)
lewi_mask_smt_00_async_dbg_SOURCES = unit/03_policies/lewi_mask_smt_00.c
lewi_mask_smt_00_async_dbg_LDADD = $(DEBUG_LD_ADD)

check_PROGRAMS += lewi_mask_smt_00_poll_dbg
lewi_mask_smt_00_poll_dbg_CPPFLAGS = $(COMMON_CPPFLAGS) $(DEBUG_CPPFLAGS)
lewi_mask_smt_00_poll_dbg_CFLAGS = $(COMMON_CFLAGS) $(DEBUG_CFLAGS)
lewi_mask_smt_00_poll_dbg_SOURCES = unit/03_policies/lewi_mask_smt_00.c
lewi_mask_smt_00_poll_dbg_LDADD = $(DEBUG_LD_ADD)

check_PROGRAMS += drom_00_dbg
drom_00_dbg_CPPFLAGS = $(COMMON_CPPFLAGS) $(DEBUG_CPPFLAGS)
drom_00_dbg_CFLAGS = $(COMMON_CFLAGS) $(DEBUG_CFLAGS)
drom_00_dbg_SOURCES = unit/04_core/drom_00.c
drom_00_dbg_LDADD = $(DEBUG_LD_ADD)

check_PROGRAMS += lewi_00_async_dbg
lewi_00_async_dbg_CPPFLAGS = $(COMMON_CPPFLAGS) $(DEBUG_CPPFLAGS)
lewi_00_async_dbg_CFLAGS = $(COMMON_CFLAGS) $(DEBUG_CFLAGS)
lewi_00_async_dbg_SOURCES = unit/04_core/lewi_00.c
lewi_00_async_dbg_LDADD = $(DEBUG_LD_ADD)

check_PROGRAMS += lewi_00_poll_dbg
lewi_00_poll_dbg_CPPFLAGS = $(COMMON_CPPFLAGS) $(DEBUG_CPPFLAGS)
lewi_00_poll_dbg_CFLAGS = $(COMMON_CFLAGS) $(DEBUG_CFLAGS)
lewi_00_poll_dbg_SOURCES = unit/04_core/lewi_00.c
lewi_00_poll_dbg_LDADD = $(DEBUG_LD_ADD)

check_PROGRAMS += mngo_00_dbg
mngo_00_dbg_CPPFLAGS = $(COMMON_CPPFLAGS) $(DEBUG_CPPFLAGS)
mngo_00_dbg_CFLAGS = $(COMMON_CFLAGS) $(DEBUG_CFLAGS)
mngo_00_dbg_SOURCES = unit/04_core/mngo_00.c
mngo_00_dbg_LDADD = $(DEBUG_LD_ADD)

check_PROGRAMS += mngo_balancer_00_dbg
mngo_balancer_00_dbg_CPPFLAGS = $(COMMON_CPPFLAGS) $(DEBUG_CPPFLAGS)
mngo_balancer_00_dbg_CFLAGS = $(COMMON_CFLAGS) $(DEBUG_CFLAGS)
mngo_balancer_00_dbg_SOURCES = unit/04_core/mngo_balancer_00.c
mngo_balancer_00_dbg_LDADD = $(DEBUG_LD_ADD)

check_PROGRAMS += mngo_drom_00_dbg
mngo_drom_00_dbg_CPPFLAGS = $(COMMON_CPPFLAGS) $(DEBUG_CPPFLAGS)
mngo_drom_00_dbg_CFLAGS = $(COMMON_CFLAGS) $(DEBUG_CFLAGS)
mngo_drom_00_dbg_SOURCES = unit/04_core/mngo_drom_00.c
mngo_drom_00_dbg_LDADD = $(DEBUG_LD_ADD)

check_PROGRAMS += mngo_metrics_00_dbg
mngo_metrics_00_dbg_CPPFLAGS = $(COMMON_CPPFLAGS) $(DEBUG_CPPFLAGS)
mngo_metrics_00_dbg_CFLAGS = $(COMMON_CFLAGS) $(DEBUG_CFLAGS)
mngo_metrics_00_dbg_SOURCES = unit/04_core/mngo_metrics_00.c
mngo_metrics_00_dbg_LDADD = $(DEBUG_LD_ADD)

check_PROGRAMS += mngo_regions_00_dbg
mngo_regions_00_dbg_CPPFLAGS = $(COMMON_CPPFLAGS) $(DEBUG_CPPFLAGS)
mngo_regions_00_dbg_CFLAGS = $(COMMON_CFLAGS) $(DEBUG_CFLAGS)
mngo_regions_00_dbg_SOURCES = unit/04_core/mngo_regions_00.c
mngo_regions_00_dbg_LDADD = $(DEBUG_LD_ADD)

check_PROGRAMS += mngo_resources_00_dbg
mngo_resources_00_dbg_CPPFLAGS = $(COMMON_CPPFLAGS) $(DEBUG_CPPFLAGS)
mngo_resources_00_dbg_CFLAGS = $(COMMON_CFLAGS) $(DEBUG_CFLAGS)
mngo_resources_00_dbg_SOURCES = unit/04_core/mngo_resources_00.c
mngo_resources_00_dbg_LDADD = $(DEBUG_LD_ADD)

check_PROGRAMS += mngo_talp_00_dbg
mngo_talp_00_dbg_CPPFLAGS = $(COMMON_CPPFLAGS) $(DEBUG_CPPFLAGS)
mngo_talp_00_dbg_CFLAGS = $(COMMON_CFLAGS) $(DEBUG_CFLAGS)
mngo_talp_00_dbg_SOURCES = unit/04_core/mngo_talp_00.c
mngo_talp_00_dbg_LDADD = $(DEBUG_LD_ADD)

check_PROGRAMS += node_barrier_00_dbg
node_barrier_00_dbg_CPPFLAGS = $(COMMON_CPPFLAGS) $(DEBUG_CPPFLAGS)
node_barrier_00_dbg_CFLAGS = $(COMMON_CFLAGS) $(DEBUG_CFLAGS)
node_barrier_00_dbg_SOURCES = unit/04_core/node_barrier_00.c
node_barrier_00_dbg_LDADD = $(DEBUG_LD_ADD)

check_PROGRAMS += node_barrier_01_dbg
node_barrier_01_dbg_CPPFLAGS = $(COMMON_CPPFLAGS) $(DEBUG_CPPFLAGS)
node_barrier_01_dbg_CFLAGS = $(COMMON_CFLAGS) $(DEBUG_CFLAGS)
node_barrier_01_dbg_SOURCES = unit/04_core/node_barrier_01.c
node_barrier_01_dbg_LDADD = $(DEBUG_LD_ADD)

check_PROGRAMS += spd_00_dbg
spd_00_dbg_CPPFLAGS = $(COMMON_CPPFLAGS) $(DEBUG_CPPFLAGS)
spd_00_dbg_CFLAGS = $(COMMON_CFLAGS) $(DEBUG_CFLAGS)
spd_00_dbg_SOURCES = unit/04_core/spd_00.c
spd_00_dbg_LDADD = $(DEBUG_LD_ADD)

check_PROGRAMS += talp_00_dbg
talp_00_dbg_CPPFLAGS = $(COMMON_CPPFLAGS) $(DEBUG_CPPFLAGS)
talp_00_dbg_CFLAGS = $(COMMON_CFLAGS) $(DEBUG_CFLAGS)
talp_00_dbg_SOURCES = unit/04_core/talp_00.c
talp_00_dbg_LDADD = $(DEBUG_LD_ADD)

check_PROGRAMS += talp_01_dbg
talp_01_dbg_CPPFLAGS = $(COMMON_CPPFLAGS) $(DEBUG_CPPFLAGS)
talp_01_dbg_CFLAGS = $(COMMON_CFLAGS) $(DEBUG_CFLAGS)
talp_01_dbg_SOURCES = unit/04_core/talp_01.c
talp_01_dbg_LDADD = $(DEBUG_LD_ADD)

check_PROGRAMS += talp_01_lewi_dbg
talp_01_lewi_dbg_CPPFLAGS = $(COMMON_CPPFLAGS) $(DEBUG_CPPFLAGS)
talp_01_lewi_dbg_CFLAGS = $(COMMON_CFLAGS) $(DEBUG_CFLAGS)
talp_01_lewi_dbg_SOURCES = unit/04_core/talp_01.c
talp_01_lewi_dbg_LDADD = $(DEBUG_LD_ADD)

check_PROGRAMS += talp_02_dbg
talp_02_dbg_CPPFLAGS = $(COMMON_CPPFLAGS) $(DEBUG_CPPFLAGS)
talp_02_dbg_CFLAGS = $(COMMON_CFLAGS) $(DEBUG_CFLAGS)
talp_02_dbg_SOURCES = unit/04_core/talp_02.c
talp_02_dbg_LDADD = $(DEBUG_LD_ADD)

check_PROGRAMS += talp_03_dbg
talp_03_dbg_CPPFLAGS = $(COMMON_CPPFLAGS) $(DEBUG_CPPFLAGS)
talp_03_dbg_CFLAGS = $(COMMON_CFLAGS) $(DEBUG_CFLAGS)
talp_03_dbg_SOURCES = unit/04_core/talp_03.c
talp_03_dbg_LDADD = $(DEBUG_LD_ADD)

check_PROGRAMS += api_00_dbg
api_00_dbg_CPPFLAGS = $(COMMON_CPPFLAGS) $(DEBUG_CPPFLAGS)
api_00_dbg_CFLAGS = $(COMMON_CFLAGS) $(DEBUG_CFLAGS)
api_00_dbg_SOURCES = unit/05_api/api_00.c
api_00_dbg_LDADD = $(DEBUG_LD_ADD)

check_PROGRAMS += api_01_dbg
api_01_dbg_CPPFLAGS = $(COMMON_CPPFLAGS) $(DEBUG_CPPFLAGS)
api_01_dbg_CFLAGS = $(COMMON_CFLAGS) $(DEBUG_CFLAGS)
api_01_dbg_SOURCES = unit/05_api/api_01.c
api_01_dbg_LDADD = $(DEBUG_LD_ADD)

check_PROGRAMS += api_02_dbg
api_02_dbg_CPPFLAGS = $(COMMON_CPPFLAGS) $(DEBUG_CPPFLAGS)
api_02_dbg_CFLAGS = $(COMMON_CFLAGS) $(DEBUG_CFLAGS)
api_02_dbg_SOURCES = unit/05_api/api_02.c
api_02_dbg_LDADD = $(DEBUG_LD_ADD)

check_PROGRAMS += api_barrier_00_dbg
api_barrier_00_dbg_CPPFLAGS = $(COMMON_CPPFLAGS) $(DEBUG_CPPFLAGS)
api_barrier_00_dbg_CFLAGS = $(COMMON_CFLAGS) $(DEBUG_CFLAGS)
api_barrier_00_dbg_SOURCES = unit/05_api/api_barrier_00.c
api_barrier_00_dbg_LDADD = $(DEBUG_LD_ADD)

check_PROGRAMS += api_drom_00_dbg
api_drom_00_dbg_CPPFLAGS = $(COMMON_CPPFLAGS) $(DEBUG_CPPFLAGS)
api_drom_00_dbg_CFLAGS = $(COMMON_CFLAGS) $(DEBUG_CFLAGS)
api_drom_00_dbg_SOURCES = unit/05_api/api_drom_00.c
api_drom_00_dbg_LDADD = $(DEBUG_LD_ADD)

check_PROGRAMS += api_drom_01_dbg
api_drom_01_dbg_CPPFLAGS = $(COMMON_CPPFLAGS) $(DEBUG_CPPFLAGS)
api_drom_01_dbg_CFLAGS = $(COMMON_CFLAGS) $(DEBUG_CFLAGS)
api_drom_01_dbg_SOURCES = unit/05_api/api_drom_01.c
api_drom_01_dbg_LDADD = $(DEBUG_LD_ADD)

check_PROGRAMS += api_drom_02_dbg
api_drom_02_dbg_CPPFLAGS = $(COMMON_CPPFLAGS) $(DEBUG_CPPFLAGS)
api_drom_02_dbg_CFLAGS = $(COMMON_CFLAGS) $(DEBUG_CFLAGS)
api_drom_02_dbg_SOURCES = unit/05_api/api_drom_02.c
api_drom_02_dbg_LDADD = $(DEBUG_LD_ADD)

check_PROGRAMS += api_monitor_00_dbg
api_monitor_00_dbg_CPPFLAGS = $(COMMON_CPPFLAGS) $(DEBUG_CPPFLAGS)
api_monitor_00_dbg_CFLAGS = $(COMMON_CFLAGS) $(DEBUG_CFLAGS)
api_monitor_00_dbg_SOURCES = unit/05_api/api_monitor_00.c
api_monitor_00_dbg_LDADD = $(DEBUG_LD_ADD)

check_PROGRAMS += api_monitor_01_dbg
api_monitor_01_dbg_CPPFLAGS = $(COMMON_CPPFLAGS) $(DEBUG_CPPFLAGS)
api_monitor_01_dbg_CFLAGS = $(COMMON_CFLAGS) $(DEBUG_CFLAGS)
api_monitor_01_dbg_SOURCES = unit/05_api/api_monitor_01.c
api_monitor_01_dbg_LDADD = $(DEBUG_LD_ADD)

check_PROGRAMS += api_sp_00_dbg
api_sp_00_dbg_CPPFLAGS = $(COMMON_CPPFLAGS) $(DEBUG_CPPFLAGS)
api_sp_00_dbg_CFLAGS = $(COMMON_CFLAGS) $(DEBUG_CFLAGS)
api_sp_00_dbg_SOURCES = unit/05_api/api_sp_00.c
api_sp_00_dbg_LDADD = $(DEBUG_LD_ADD)

check_PROGRAMS += api_sp_01_async_dbg
api_sp_01_async_dbg_CPPFLAGS = $(COMMON_CPPFLAGS) $(DEBUG_CPPFLAGS)
api_sp_01_async_dbg_CFLAGS = $(COMMON_CFLAGS) $(DEBUG_CFLAGS)
api_sp_01_async_dbg_SOURCES = unit/05_api/api_sp_01.c
api_sp_01_async_dbg_LDADD = $(DEBUG_LD_ADD)

check_PROGRAMS += api_sp_01_poll_dbg
api_sp_01_poll_dbg_CPPFLAGS = $(COMMON_CPPFLAGS) $(DEBUG_CPPFLAGS)
api_sp_01_poll_dbg_CFLAGS = $(COMMON_CFLAGS) $(DEBUG_CFLAGS)
api_sp_01_poll_dbg_SOURCES = unit/05_api/api_sp_01.c
api_sp_01_poll_dbg_LDADD = $(DEBUG_LD_ADD)

check_PROGRAMS += api_sp_03_async_dbg
api_sp_03_async_dbg_CPPFLAGS = $(COMMON_CPPFLAGS) $(DEBUG_CPPFLAGS)
api_sp_03_async_dbg_CFLAGS = $(COMMON_CFLAGS) $(DEBUG_CFLAGS)
api_sp_03_async_dbg_SOURCES = unit/05_api/api_sp_03.c
api_sp_03_async_dbg_LDADD = $(DEBUG_LD_ADD)

check_PROGRAMS += api_sp_03_poll_dbg
api_sp_03_poll_dbg_CPPFLAGS = $(COMMON_CPPFLAGS) $(DEBUG_CPPFLAGS)
api_sp_03_poll_dbg_CFLAGS = $(COMMON_CFLAGS) $(DEBUG_CFLAGS)
api_sp_03_poll_dbg_SOURCES = unit/05_api/api_sp_03.c
api_sp_03_poll_dbg_LDADD = $(DEBUG_LD_ADD)

check_PROGRAMS += api_sp_04_dbg
api_sp_04_dbg_CPPFLAGS = $(COMMON_CPPFLAGS) $(DEBUG_CPPFLAGS)
api_sp_04_dbg_CFLAGS = $(COMMON_CFLAGS) $(DEBUG_CFLAGS)
api_sp_04_dbg_SOURCES = unit/05_api/api_sp_04.c
api_sp_04_dbg_LDADD = $(DEBUG_LD_ADD)

check_PROGRAMS += api_talp_00_dbg
api_talp_00_dbg_CPPFLAGS = $(COMMON_CPPFLAGS) $(DEBUG_CPPFLAGS)
api_talp_00_dbg_CFLAGS = $(COMMON_CFLAGS) $(DEBUG_CFLAGS)
api_talp_00_dbg_SOURCES = unit/05_api/api_talp_00.c
api_talp_00_dbg_LDADD = $(DEBUG_LD_ADD)

check_PROGRAMS += api_talp_attach_00_dbg
api_talp_attach_00_dbg_CPPFLAGS = $(COMMON_CPPFLAGS) $(DEBUG_CPPFLAGS)
api_talp_attach_00_dbg_CFLAGS = $(COMMON_CFLAGS) $(DEBUG_CFLAGS)
api_talp_attach_00_dbg_SOURCES = unit/05_api/api_talp_attach_00.c
api_talp_attach_00_dbg_LDADD = $(DEBUG_LD_ADD)

check_PROGRAMS += api_talp_nvtx_00_dbg
api_talp_nvtx_00_dbg_CPPFLAGS = $(COMMON_CPPFLAGS) $(DEBUG_CPPFLAGS)
api_talp_nvtx_00_dbg_CFLAGS = $(COMMON_CFLAGS) $(DEBUG_CFLAGS)
api_talp_nvtx_00_dbg_SOURCES = unit/05_api/api_talp_nvtx_00.c
api_talp_nvtx_00_dbg_LDADD = $(DEBUG_LD_ADD)

check_PROGRAMS += api_talp_versions_00_dbg
api_talp_versions_00_dbg_CPPFLAGS = $(COMMON_CPPFLAGS) $(DEBUG_CPPFLAGS)
api_talp_versions_00_dbg_CFLAGS = $(COMMON_CFLAGS) $(DEBUG_CFLAGS)
api_talp_versions_00_dbg_SOURCES = unit/05_api/api_talp_versions_00.c
api_talp_versions_00_dbg_LDADD = $(DEBUG_LD_ADD)

if HAVE_FORTRAN

check_PROGRAMS += fortran_api_00_dbg
fortran_api_00_dbg_CPPFLAGS = $(COMMON_CPPFLAGS) $(DEBUG_CPPFLAGS)
fortran_api_00_dbg_FCFLAGS = $(COMMON_FCFLAGS) $(DEBUG_FCFLAGS)
fortran_api_00_dbg_SOURCES = unit/05_api/fortran_api_00.f90
fortran_api_00_dbg_LDADD = $(DEBUG_LD_ADD)

check_PROGRAMS += fortran_api_barrier_00_dbg
fortran_api_barrier_00_dbg_CPPFLAGS = $(COMMON_CPPFLAGS) $(DEBUG_CPPFLAGS)
fortran_api_barrier_00_dbg_FCFLAGS = $(COMMON_FCFLAGS) $(DEBUG_FCFLAGS)
fortran_api_barrier_00_dbg_SOURCES = unit/05_api/fortran_api_barrier_00.f90
fortran_api_barrier_00_dbg_LDADD = $(DEBUG_LD_ADD)

check_PROGRAMS += fortran_api_drom_00_dbg
fortran_api_drom_00_dbg_CPPFLAGS = $(COMMON_CPPFLAGS) $(DEBUG_CPPFLAGS)
fortran_api_drom_00_dbg_FCFLAGS = $(COMMON_FCFLAGS) $(DEBUG_FCFLAGS)
fortran_api_drom_00_dbg_SOURCES = unit/05_api/fortran_api_drom_00.f90
fortran_api_drom_00_dbg_LDADD = $(DEBUG_LD_ADD)

check_PROGRAMS += fortran_api_talp_00_dbg
fortran_api_talp_00_dbg_CPPFLAGS = $(COMMON_CPPFLAGS) $(DEBUG_CPPFLAGS)
fortran_api_talp_00_dbg_FCFLAGS = $(COMMON_FCFLAGS) $(DEBUG_FCFLAGS)
fortran_api_talp_00_dbg_SOURCES = unit/05_api/fortran_api_talp_00.f90
fortran_api_talp_00_dbg_LDADD = $(DEBUG_LD_ADD)

endif # HAVE_FORTRAN

endif # DEBUG_LIB

SCRIPT_TESTS =

if HAVE_PYTHON36

SCRIPT_TESTS += unit/05_api/python_api_00.py
SCRIPT_TESTS += unit/05_api/python_api_barrier_00.py
SCRIPT_TESTS += unit/05_api/python_api_drom_00.py
SCRIPT_TESTS += unit/05_api/python_api_talp_00.py

endif # HAVE_PYTHON36

TESTS = $(check_PROGRAMS) $(SCRIPT_TESTS)
EXTRA_DIST = run-test.sh $(SCRIPT_TESTS)

TEST_EXTENSIONS = .py
LOG_COMPILER = $(SHELL) $(srcdir)/run-test.sh
PY_LOG_COMPILER = $(SHELL) $(srcdir)/run-test.sh $(PYTHON)
