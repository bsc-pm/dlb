#!/bin/sh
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
# Used as LOG_COMPILER by Automake's test harness: $1 is the test program and
# the remaining arguments are passed through to it. Sets the per-test
# environment, then runs the test.

set_env() {
  case "$1" in
  array_template_00|array_template_00_dbg)
    DLB_ARGS=--debug-opts=wall; export DLB_ARGS
    ;;
  atomic_00|atomic_00_dbg)
    DLB_ARGS=--debug-opts=wall; export DLB_ARGS
    ;;
  debug_00|debug_00_dbg)
    DLB_ARGS=--debug-opts=wall; export DLB_ARGS
    ;;
  env_00|env_00_dbg)
    DLB_ARGS=--debug-opts=wall; export DLB_ARGS
    ;;
  errors_00|errors_00_dbg)
    DLB_ARGS=--debug-opts=wall; export DLB_ARGS
    ;;
  gtree_00|gtree_00_dbg)
    DLB_ARGS=--debug-opts=wall; export DLB_ARGS
    ;;
  mask_00|mask_00_dbg)
    DLB_ARGS=--debug-opts=wall; export DLB_ARGS
    ;;
  mask_01|mask_01_dbg)
    DLB_ARGS=--debug-opts=wall; export DLB_ARGS
    ;;
  mask_02|mask_02_dbg)
    DLB_ARGS=--debug-opts=wall; export DLB_ARGS
    ;;
  mask_03|mask_03_dbg)
    DLB_ARGS=--debug-opts=wall; export DLB_ARGS
    ;;
  mytime_00|mytime_00_dbg)
    DLB_ARGS=--debug-opts=wall; export DLB_ARGS
    ;;
  options_00|options_00_dbg)
    DLB_ARGS=--debug-opts=wall; export DLB_ARGS
    ;;
  queue_template_00|queue_template_00_dbg)
    DLB_ARGS=--debug-opts=wall; export DLB_ARGS
    ;;
  queues_00|queues_00_dbg)
    DLB_ARGS=--debug-opts=wall; export DLB_ARGS
    ;;
  small_array_00|small_array_00_dbg)
    DLB_ARGS=--debug-opts=wall; export DLB_ARGS
    ;;
  talp_output_00|talp_output_00_dbg)
    DLB_ARGS=--debug-opts=wall; export DLB_ARGS
    ;;
  types_00|types_00_dbg)
    DLB_ARGS=--debug-opts=wall; export DLB_ARGS
    ;;
  omptm_free_agents_00|omptm_free_agents_00_dbg)
    DLB_ARGS=--debug-opts=wall; export DLB_ARGS
    ;;
  omptm_omp5_00|omptm_omp5_00_dbg)
    DLB_ARGS=--debug-opts=wall; export DLB_ARGS
    ;;
  omptm_role_shift_00|omptm_role_shift_00_dbg)
    DLB_ARGS=--debug-opts=wall; export DLB_ARGS
    ;;
  omptool_00|omptool_00_dbg)
    DLB_ARGS=--debug-opts=wall; export DLB_ARGS
    ;;
  pm_00|pm_00_dbg)
    DLB_ARGS=--debug-opts=wall; export DLB_ARGS
    ;;
  async_00|async_00_dbg)
    DLB_ARGS=--debug-opts=wall; export DLB_ARGS
    ;;
  barrier_00|barrier_00_dbg)
    DLB_ARGS=--debug-opts=wall; export DLB_ARGS
    ;;
  barrier_01|barrier_01_dbg)
    DLB_ARGS=--debug-opts=wall; export DLB_ARGS
    ;;
  cpuinfo_00|cpuinfo_00_dbg)
    DLB_ARGS=--debug-opts=wall; export DLB_ARGS
    ;;
  cpuinfo_01_async|cpuinfo_01_async_dbg)
    DLB_ARGS='--debug-opts=wall --mode=async'; export DLB_ARGS
    ;;
  cpuinfo_01_poll|cpuinfo_01_poll_dbg)
    DLB_ARGS='--debug-opts=wall --mode=polling'; export DLB_ARGS
    ;;
  cpuinfo_02_async|cpuinfo_02_async_dbg)
    DLB_ARGS='--debug-opts=wall --mode=async'; export DLB_ARGS
    ;;
  cpuinfo_02_poll|cpuinfo_02_poll_dbg)
    DLB_ARGS='--debug-opts=wall --mode=polling'; export DLB_ARGS
    ;;
  cpuinfo_03_async|cpuinfo_03_async_dbg)
    DLB_ARGS='--debug-opts=wall --mode=async'; export DLB_ARGS
    ;;
  cpuinfo_03_poll|cpuinfo_03_poll_dbg)
    DLB_ARGS='--debug-opts=wall --mode=polling'; export DLB_ARGS
    ;;
  cpuinfo_get_binding_00|cpuinfo_get_binding_00_dbg)
    DLB_ARGS=--debug-opts=wall; export DLB_ARGS
    ;;
  cpuinfo_get_binding_01|cpuinfo_get_binding_01_dbg)
    DLB_ARGS=--debug-opts=wall; export DLB_ARGS
    ;;
  cpuinfo_procinfo_sync_00|cpuinfo_procinfo_sync_00_dbg)
    DLB_ARGS=--debug-opts=wall; export DLB_ARGS
    ;;
  cpuinfo_procinfo_sync_01|cpuinfo_procinfo_sync_01_dbg)
    DLB_ARGS=--debug-opts=wall; export DLB_ARGS
    ;;
  printer_00|printer_00_dbg)
    DLB_ARGS=--debug-opts=wall; export DLB_ARGS
    ;;
  procinfo_00|procinfo_00_dbg)
    DLB_ARGS=--debug-opts=wall; export DLB_ARGS
    ;;
  procinfo_01|procinfo_01_dbg)
    DLB_ARGS=--debug-opts=wall; export DLB_ARGS
    ;;
  procinfo_03|procinfo_03_dbg)
    DLB_ARGS=--debug-opts=wall; export DLB_ARGS
    ;;
  procinfo_04|procinfo_04_dbg)
    DLB_ARGS=--debug-opts=wall; export DLB_ARGS
    ;;
  shmem_00|shmem_00_dbg)
    DLB_ARGS=--debug-opts=wall; export DLB_ARGS
    ;;
  shmem_01|shmem_01_dbg)
    DLB_ARGS=--debug-opts=wall; export DLB_ARGS
    ;;
  shmem_02|shmem_02_dbg)
    DLB_ARGS=--debug-opts=wall; export DLB_ARGS
    ;;
  shmem_abort_00|shmem_abort_00_dbg)
    DLB_ARGS=--debug-opts=wall; export DLB_ARGS
    ;;
  shmem_abort_01|shmem_abort_01_dbg)
    DLB_ARGS=--debug-opts=wall; export DLB_ARGS
    ;;
  shmem_cleanup_00|shmem_cleanup_00_dbg)
    DLB_ARGS=--debug-opts=wall; export DLB_ARGS
    ;;
  shmem_fail_00|shmem_fail_00_dbg)
    DLB_ARGS=--debug-opts=wall; export DLB_ARGS
    ;;
  shmem_fail_01|shmem_fail_01_dbg)
    DLB_ARGS=--debug-opts=wall; export DLB_ARGS
    ;;
  shmem_lewi_async_00|shmem_lewi_async_00_dbg)
    DLB_ARGS=--debug-opts=wall; export DLB_ARGS
    ;;
  shmem_lewi_async_01|shmem_lewi_async_01_dbg)
    DLB_ARGS=--debug-opts=wall; export DLB_ARGS
    ;;
  shmem_mngo_01|shmem_mngo_01_dbg)
    DLB_ARGS=--debug-opts=wall; export DLB_ARGS
    ;;
  shmem_size_00|shmem_size_00_dbg)
    DLB_ARGS=--debug-opts=wall; export DLB_ARGS
    ;;
  shmem_talp_00|shmem_talp_00_dbg)
    DLB_ARGS=--debug-opts=wall; export DLB_ARGS
    ;;
  shmem_versions_00|shmem_versions_00_dbg)
    DLB_ARGS=--debug-opts=wall; export DLB_ARGS
    ;;
  lewi_async_00|lewi_async_00_dbg)
    DLB_ARGS=--debug-opts=wall; export DLB_ARGS
    ;;
  lewi_async_01|lewi_async_01_dbg)
    DLB_ARGS=--debug-opts=wall; export DLB_ARGS
    ;;
  lewi_classic_00|lewi_classic_00_dbg)
    DLB_ARGS=--debug-opts=wall; export DLB_ARGS
    ;;
  lewi_mask_00|lewi_mask_00_dbg)
    DLB_ARGS=--debug-opts=wall; export DLB_ARGS
    ;;
  lewi_mask_01_async|lewi_mask_01_async_dbg)
    DLB_ARGS='--debug-opts=wall --mode=async'; export DLB_ARGS
    ;;
  lewi_mask_01_poll|lewi_mask_01_poll_dbg)
    DLB_ARGS='--debug-opts=wall --mode=polling'; export DLB_ARGS
    ;;
  lewi_mask_02|lewi_mask_02_dbg)
    DLB_ARGS=--debug-opts=wall; export DLB_ARGS
    ;;
  lewi_mask_smt_00_async|lewi_mask_smt_00_async_dbg)
    DLB_ARGS='--debug-opts=wall --mode=async'; export DLB_ARGS
    ;;
  lewi_mask_smt_00_poll|lewi_mask_smt_00_poll_dbg)
    DLB_ARGS='--debug-opts=wall --mode=polling'; export DLB_ARGS
    ;;
  drom_00|drom_00_dbg)
    DLB_ARGS=--debug-opts=wall; export DLB_ARGS
    ;;
  lewi_00_async|lewi_00_async_dbg)
    DLB_ARGS='--debug-opts=wall --mode=async'; export DLB_ARGS
    ;;
  lewi_00_poll|lewi_00_poll_dbg)
    DLB_ARGS='--debug-opts=wall --mode=polling'; export DLB_ARGS
    ;;
  mngo_00|mngo_00_dbg)
    DLB_ARGS=--debug-opts=wall; export DLB_ARGS
    ;;
  mngo_balancer_00|mngo_balancer_00_dbg)
    DLB_ARGS=--debug-opts=wall; export DLB_ARGS
    ;;
  mngo_drom_00|mngo_drom_00_dbg)
    DLB_ARGS=--debug-opts=wall; export DLB_ARGS
    ;;
  mngo_metrics_00|mngo_metrics_00_dbg)
    DLB_ARGS=--debug-opts=wall; export DLB_ARGS
    ;;
  mngo_regions_00|mngo_regions_00_dbg)
    DLB_ARGS=--debug-opts=wall; export DLB_ARGS
    ;;
  mngo_resources_00|mngo_resources_00_dbg)
    DLB_ARGS=--debug-opts=wall; export DLB_ARGS
    ;;
  mngo_talp_00|mngo_talp_00_dbg)
    DLB_ARGS=--debug-opts=wall; export DLB_ARGS
    ;;
  node_barrier_00|node_barrier_00_dbg)
    DLB_ARGS=--debug-opts=wall; export DLB_ARGS
    ;;
  node_barrier_01|node_barrier_01_dbg)
    DLB_ARGS=--debug-opts=wall; export DLB_ARGS
    ;;
  spd_00|spd_00_dbg)
    DLB_ARGS=--debug-opts=wall; export DLB_ARGS
    ;;
  talp_00|talp_00_dbg)
    DLB_ARGS=--debug-opts=wall; export DLB_ARGS
    ;;
  talp_01|talp_01_dbg)
    DLB_ARGS=--debug-opts=wall; export DLB_ARGS
    ;;
  talp_01_lewi|talp_01_lewi_dbg)
    DLB_ARGS='--debug-opts=wall --lewi'; export DLB_ARGS
    ;;
  talp_02|talp_02_dbg)
    DLB_ARGS=--debug-opts=wall; export DLB_ARGS
    ;;
  talp_03|talp_03_dbg)
    DLB_ARGS=--debug-opts=wall; export DLB_ARGS
    ;;
  api_00|api_00_dbg)
    DLB_ARGS=--debug-opts=wall; export DLB_ARGS
    ;;
  api_01|api_01_dbg)
    DLB_ARGS=--debug-opts=wall; export DLB_ARGS
    ;;
  api_02|api_02_dbg)
    DLB_ARGS=--debug-opts=wall; export DLB_ARGS
    ;;
  api_barrier_00|api_barrier_00_dbg)
    DLB_ARGS=--debug-opts=wall; export DLB_ARGS
    ;;
  api_drom_00|api_drom_00_dbg)
    DLB_ARGS=--debug-opts=wall; export DLB_ARGS
    ;;
  api_drom_01|api_drom_01_dbg)
    DLB_ARGS=--debug-opts=wall; export DLB_ARGS
    ;;
  api_drom_02|api_drom_02_dbg)
    DLB_ARGS=--debug-opts=wall; export DLB_ARGS
    ;;
  api_monitor_00|api_monitor_00_dbg)
    DLB_ARGS=--debug-opts=wall; export DLB_ARGS
    ;;
  api_monitor_01|api_monitor_01_dbg)
    DLB_ARGS=--debug-opts=wall; export DLB_ARGS
    ;;
  api_sp_00|api_sp_00_dbg)
    DLB_ARGS=--debug-opts=wall; export DLB_ARGS
    ;;
  api_sp_01_async|api_sp_01_async_dbg)
    DLB_ARGS='--debug-opts=wall --mode=async'; export DLB_ARGS
    ;;
  api_sp_01_poll|api_sp_01_poll_dbg)
    DLB_ARGS='--debug-opts=wall --mode=polling'; export DLB_ARGS
    ;;
  api_sp_03_async|api_sp_03_async_dbg)
    DLB_ARGS='--debug-opts=wall --mode=async'; export DLB_ARGS
    ;;
  api_sp_03_poll|api_sp_03_poll_dbg)
    DLB_ARGS='--debug-opts=wall --mode=polling'; export DLB_ARGS
    ;;
  api_sp_04|api_sp_04_dbg)
    DLB_ARGS=--debug-opts=wall; export DLB_ARGS
    ;;
  api_talp_00|api_talp_00_dbg)
    DLB_ARGS=--debug-opts=wall; export DLB_ARGS
    ;;
  api_talp_attach_00|api_talp_attach_00_dbg)
    DLB_ARGS=--debug-opts=wall; export DLB_ARGS
    ;;
  api_talp_nvtx_00|api_talp_nvtx_00_dbg)
    DLB_ARGS=--debug-opts=wall; export DLB_ARGS
    ;;
  api_talp_versions_00|api_talp_versions_00_dbg)
    DLB_ARGS=--debug-opts=wall; export DLB_ARGS
    ;;
  fortran_api_00|fortran_api_00_dbg)
    DLB_ARGS=--debug-opts=wall; export DLB_ARGS
    ;;
  fortran_api_barrier_00|fortran_api_barrier_00_dbg)
    DLB_ARGS=--debug-opts=wall; export DLB_ARGS
    ;;
  fortran_api_drom_00|fortran_api_drom_00_dbg)
    DLB_ARGS=--debug-opts=wall; export DLB_ARGS
    ;;
  fortran_api_talp_00|fortran_api_talp_00_dbg)
    DLB_ARGS=--debug-opts=wall; export DLB_ARGS
    ;;
  python_api_00.py|python_api_00.py_dbg)
    DLB_ARGS=--debug-opts=wall; export DLB_ARGS
    ;;
  python_api_barrier_00.py|python_api_barrier_00.py_dbg)
    DLB_ARGS=--debug-opts=wall; export DLB_ARGS
    ;;
  python_api_drom_00.py|python_api_drom_00.py_dbg)
    DLB_ARGS=--debug-opts=wall; export DLB_ARGS
    ;;
  python_api_talp_00.py|python_api_talp_00.py_dbg)
    DLB_ARGS=--debug-opts=wall; export DLB_ARGS
    ;;
esac
}

for arg in "$@"; do
  set_env "$(basename "$arg")"
done

if command -v timeout >/dev/null 2>&1; then
  exec timeout -k 5 30 "$@"
fi
exec "$@"