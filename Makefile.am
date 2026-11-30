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

ACLOCAL_AMFLAGS=-I m4

SUBDIRS = . tests

bin_PROGRAMS =
lib_LTLIBRARIES =
noinst_LTLIBRARIES =
BUILT_SOURCES =
CLEANFILES =
EXTRA_DIST =
END =

if SUPPORTED_SILENT_RULES
PYGEN_verbose = $(PYGEN_verbose_@AM_V@)
PYGEN_verbose_ = $(PYGEN_verbose_@AM_DEFAULT_V@)
PYGEN_verbose_0 = @echo "  PYGEN   " $@;

GEN_verbose = $(GEN_verbose_@AM_V@)
GEN_verbose_ = $(GEN_verbose_@AM_DEFAULT_V@)
GEN_verbose_0 = @echo "  GEN     " $@;

DOXYMAN1_verbose = $(DOXYMAN1_verbose_@AM_V@)
DOXYMAN1_verbose_ = $(DOXYMAN1_verbose_@AM_DEFAULT_V@)
DOXYMAN1_verbose_0 = @echo "  DOXYGEN  man1 pages";

DOXYMAN3_verbose = $(DOXYMAN3_verbose_@AM_V@)
DOXYMAN3_verbose_ = $(DOXYMAN3_verbose_@AM_DEFAULT_V@)
DOXYMAN3_verbose_0 = @echo "  DOXYGEN  man3 pages";

PANDOC_verbose = $(PANDOC_verbose_@AM_V@)
PANDOC_verbose_ = $(PANDOC_verbose_@AM_DEFAULT_V@)
PANDOC_verbose_0 = @echo "  PANDOC  " $@;
endif

AM_CPPFLAGS = -I$(top_srcdir)/src -I$(top_srcdir)/src/apis -I$(top_builddir)/src
AM_CFLAGS = $(AC_CFLAGS)
AM_FCFLAGS = $(AC_FCFLAGS) -I$(top_srcdir)/src/apis
AM_LDFLAGS = $(AC_LDFLAGS) -avoid-version

if HAVE_HWLOC
AM_CPPFLAGS += $(HWLOC_CPPFLAGS) -DHWLOC_LIB
AM_LDFLAGS += $(HWLOC_LDFLAGS)
endif

if HAVE_NVTX
AM_CPPFLAGS += $(NVTX_CPPFLAGS)
endif

if HAVE_MPI
AM_MPI_CPPFLAGS = $(MPI_CPPFLAGS) -DMPI_LIB
AM_MPI_FCFLAGS = $(MPI_FCFLAGS) -DMPI_LIB
AM_MPI_LDFLAGS = $(MPI_LDFLAGS)
AM_MPIF_LDFLAGS = $(MPIF_LDFLAGS)
endif

#################################################################################
### src                                                                       ###
#################################################################################
#********************************************************************************
# Headers
#********************************************************************************
dlb_c_headers =                      \
	src/apis/dlb.h               \
	src/apis/dlb_drom.h          \
	src/apis/dlb_errors.h        \
	src/apis/dlb_mngo.h          \
	src/apis/dlb_sp.h            \
	src/apis/dlb_stats.h         \
	src/apis/dlb_talp.h          \
	src/apis/dlb_types.h         \
	$(END)

if HAVE_FORTRAN
dlb_fortran_headers =                \
	src/apis/dlbf-errors.h       \
	src/apis/dlbf.h              \
	src/apis/dlbf_drom.h         \
	src/apis/dlbf_mngo.h         \
	src/apis/dlbf_talp.h         \
	src/apis/dlbf_types.h        \
	$(END)
endif

dist_include_HEADERS = $(dlb_c_headers) $(dlb_fortran_headers)

if HAVE_MPI
nodist_include_HEADERS =             \
	src/mpi/dlb_mpi_hooks_c.h    \
	src/mpi/dlb_mpi_hooks_f.h    \
	$(END)
endif

#********************************************************************************
# Built Sources
#********************************************************************************
PYGEN = $(top_srcdir)/scripts/pygen.py
MPI_GENERATOR = $(PYTHON) $(PYGEN)
MPI_CALLS_METADATA = $(top_srcdir)/src/mpi/mpi_calls_metadata.json
MPI_CALLS_BINDINGS = $(top_srcdir)/src/mpi/mpi_calls_bindings.json

EXTRA_DIST += \
	$(PYGEN)                          \
	$(MPI_CALLS_METADATA)             \
	$(MPI_CALLS_BINDINGS)             \
	src/mpi/config_mpi.h.in           \
	src/mpi/dlb_mpi_hooks_c.c.in      \
	src/mpi/dlb_mpi_hooks_c.h.in      \
	src/mpi/dlb_mpi_hooks_cdesc.c.in  \
	src/mpi/dlb_mpi_hooks_f.c.in      \
	src/mpi/dlb_mpi_hooks_f.h.in      \
	src/mpi/mpi_calls_coded.c.in      \
	src/mpi/mpi_calls_coded.h.in      \
	src/mpi/mpi_wrappers_c.c.in       \
	src/mpi/mpi_wrappers_f.c.in       \
	src/mpi/mpi_wrappers_f08.F90.in   \
	src/mpi/mpi_wrappers_f08ts.F90.in \
	$(END)

CLEANFILES += \
	src/mpi/config_mpi.h              \
	src/mpi/dlb_mpi_hooks_c.c         \
	src/mpi/dlb_mpi_hooks_c.h         \
	src/mpi/dlb_mpi_hooks_cdesc.c     \
	src/mpi/dlb_mpi_hooks_f.c         \
	src/mpi/dlb_mpi_hooks_f.h         \
	src/mpi/mpi_calls_coded.c         \
	src/mpi/mpi_calls_coded.h         \
	src/mpi/mpi_wrappers_c.c          \
	src/mpi/mpi_wrappers_f.c          \
	src/mpi/mpi_wrappers_f08.F90      \
	src/mpi/mpi_wrappers_f08ts.F90    \
	$(END)

# Automake requires the built headers to be generated before any other rule,
# so they need be in here even though MPI is not used
if HAVE_MPI
BUILT_SOURCES += \
	src/mpi/config_mpi.h              \
	src/mpi/dlb_mpi_hooks_c.h         \
	src/mpi/dlb_mpi_hooks_f.h         \
	src/mpi/mpi_calls_coded.h         \
	$(END)
endif

pygen_opts =
if HAVE_MPI_VERSION
pygen_opts += -s $(MPI_VERSION)
endif
if HAVE_MPI_LIBRARY_VERSION
pygen_opts += -l "$(MPI_LIBRARY_VERSION)"
endif

SUFFIXES = .c.in .c .h.in .h .F90.in .F90

.c.in.c:
	$(PYGEN_verbose)$(MPI_GENERATOR) \
		--input-file "$<" --output-file "$@" \
		--mpi-calls-bindings "$(MPI_CALLS_BINDINGS)" \
		--mpi-calls-metadata "$(MPI_CALLS_METADATA)" \
		$(pygen_opts)

.h.in.h:
	$(PYGEN_verbose)$(MPI_GENERATOR) \
		--input-file "$<" --output-file "$@" \
		--mpi-calls-bindings "$(MPI_CALLS_BINDINGS)" \
		--mpi-calls-metadata "$(MPI_CALLS_METADATA)" \
		$(pygen_opts)

.F90.in.F90:
	$(PYGEN_verbose)$(MPI_GENERATOR) \
		--input-file "$<" --output-file "$@" \
		--mpi-calls-bindings "$(MPI_CALLS_BINDINGS)" \
		--mpi-calls-metadata "$(MPI_CALLS_METADATA)" \
		$(pygen_opts)


src/mpi/config_mpi.h: $(top_srcdir)/src/mpi/config_mpi.h.in $(MPICALLS_DB)
	$(PYGEN_verbose)$(MPI_GENERATOR) \
		--input-file "$<" --output-file "$@" \
		--mpi-calls-bindings "$(MPI_CALLS_BINDINGS)" \
		--mpi-calls-metadata "$(MPI_CALLS_METADATA)" \
		--mpi-fortran-wrapper "$(MPIFC)" \
		$(pygen_opts)

#********************************************************************************
# libdlb_common.la
#********************************************************************************
# These sources do not depend on any MPI nor instrumentation version, only debug
COMMON_SRCS = \
	$(dlb_c_headers)                        \
	src/support/array_template.h            \
	src/support/atomic.h                    \
	src/support/dlb_common.h                \
	src/support/env.c                       \
	src/support/env.h                       \
	src/support/error.c                     \
	src/support/error.h                     \
	src/support/gpu_mask_utils.h            \
	src/support/gslist.c                    \
	src/support/gslist.h                    \
	src/support/gtree.c                     \
	src/support/gtree.h                     \
	src/support/gtypes.h                    \
	src/support/mask_utils.c                \
	src/support/mask_utils.h                \
	src/support/mytime.c                    \
	src/support/mytime.h                    \
	src/support/options.c                   \
	src/support/options.h                   \
	src/support/queue_template.h            \
	src/support/queues.c                    \
	src/support/queues.h                    \
	src/support/small_array.h               \
	src/support/small_array_template.h      \
	src/support/types.c                     \
	src/support/types.h                     \
	src/talp/backend.h                      \
	src/talp/backend_manager.c              \
	src/talp/backend_manager.h              \
	src/talp/talp_energy.c                  \
	src/talp/talp_energy.h                  \
	src/talp/talp_gpu.c                     \
	src/talp/talp_gpu.h                     \
	src/talp/talp_hwc.c                     \
	src/talp/talp_hwc.h                     \
	src/talp/talp_openmp.c                  \
	src/talp/talp_openmp.h                  \
	src/talp/talp_output.c                  \
	src/talp/talp_output.h                  \
	src/talp/talp_types.h                   \
	src/mngo/mngo_balancer.c                \
	src/mngo/mngo_balancer.h                \
	src/mngo/mngo_talp.c                    \
	src/mngo/mngo_talp.h                    \
	src/mngo/mngo_drom.c                    \
	src/mngo/mngo_drom.h                    \
	src/mngo/mngo_regions.c                 \
	src/mngo/mngo_regions.h                 \
	src/mngo/mngo_resources.c               \
	src/mngo/mngo_resources.h               \
	src/mngo/mngo_metrics.c                 \
	src/mngo/mngo_metrics.h                 \
	src/LB_comm/shmem.c                     \
	src/LB_comm/shmem.h                     \
	src/LB_comm/shmem_async.c               \
	src/LB_comm/shmem_async.h               \
	src/LB_comm/shmem_barrier.c             \
	src/LB_comm/shmem_barrier.h             \
	src/LB_comm/shmem_talp.c                \
	src/LB_comm/shmem_talp.h                \
	src/LB_core/lb_funcs.c                  \
	src/LB_core/lb_funcs.h                  \
	src/LB_core/spd.c                       \
	src/LB_core/spd.h                       \
	src/LB_core/thread_ctx.c                \
	src/LB_core/thread_ctx.h                \
	src/LB_numThreads/omp-tools.h           \
	src/LB_numThreads/ompt-multiplex.h      \
	src/apis/DLB_interface.c                \
	src/apis/DLB_interfaceF.c               \
	src/apis/DLB_interface_drom.c           \
	src/apis/DLB_interface_sp.c             \
	src/apis/DLB_interface_stats.c          \
	src/apis/DLB_interface_talp.c           \
	src/apis/DLB_interface_mngo.c           \
	$(END)

# If rocprofiler-sdk plugin is enabled, we need to add the configure symbol
# to the main library, since it cannot be part of the plugin.
if ROCM_ROCPROFSDK_PLUGIN
COMMON_SRCS += src/talp/rocprofiler_sdk_configure.c
endif

# NVTX injection is part of the main library
if HAVE_NVTX
COMMON_SRCS += src/talp/nvtx.c
endif

noinst_LTLIBRARIES += libdlb_common.la
libdlb_common_la_CPPFLAGS = $(PERFO_CPPFLAGS) $(AM_CPPFLAGS)
libdlb_common_la_CFLAGS = $(PERFO_CFLAGS) $(AM_CFLAGS)
libdlb_common_la_LDFLAGS = $(AM_LDFLAGS)
libdlb_common_la_SOURCES = $(COMMON_SRCS)

DLB_CONVENIENCE_LIBS = libdlb_common.la

if DEBUG_LIB
noinst_LTLIBRARIES += libdlb_common_dbg.la
libdlb_common_dbg_la_CPPFLAGS = $(DEBUG_CPPFLAGS) $(AM_CPPFLAGS)
libdlb_common_dbg_la_CFLAGS = $(DEBUG_CFLAGS) $(AM_CFLAGS)
libdlb_common_dbg_la_LDFLAGS = $(AM_LDFLAGS)
libdlb_common_dbg_la_SOURCES = $(COMMON_SRCS)

DLB_CONVENIENCE_LIBS_DBG = libdlb_common_dbg.la
endif

#********************************************************************************
# libdlb_fortran_mods.la
#********************************************************************************
# Convenience library to ensure Fortran mods are only built once.
if HAVE_FORTRAN
FORTRAN_MODULES_SRCS = \
	src/support/mod_string.f90              \
	$(END)

CLEANFILES += mod_string.mod

# The .mod is a side effect of compiling the object. This rule makes it a real target.
mod_string.mod: src/support/libdlb_fortran_mods_la-mod_string.lo
	@test -f $@ || { rm -f $<; $(MAKE) $(AM_MAKEFLAGS) $<; }

# Every consumer (convenience libs AND the real lib) depends on the .mod
FORTRAN_MOD_CONSUMERS = \
	src/bindings/fortran/wrappers.lo                              \
	src/bindings/fortran/libdlb_common_fortran_la-wrappers.lo     \
	src/bindings/fortran/libdlb_common_fortran_dbg_la-wrappers.lo \
	src/mpi/libdlb_mpi_la-mpi_wrappers_f08_comm_spawn.lo          \
	src/mpi/libdlb_mpi_dbg_la-mpi_wrappers_f08_comm_spawn.lo      \
	src/mpi/libdlb_mpif_la-mpi_wrappers_f08_comm_spawn.lo         \
	src/mpi/libdlb_mpif_dbg_la-mpi_wrappers_f08_comm_spawn.lo     \
	$(END)

$(FORTRAN_MOD_CONSUMERS) : mod_string.mod

noinst_LTLIBRARIES += libdlb_fortran_mods.la
libdlb_fortran_mods_la_FCFLAGS = $(PERFO_FCFLAGS) $(AM_FCFLAGS)
libdlb_fortran_mods_la_LDFLAGS = $(AM_LDFLAGS)
libdlb_fortran_mods_la_SOURCES = $(FORTRAN_MODULES_SRCS)

endif # HAVE_FORTRAN

#********************************************************************************
# libdlb_common_fortran.la
#********************************************************************************
# Same as libdlb_common.la but for Fortran sources only.
# The split is needed to ensure that libdlb_mpic does not contain any Fortran symbol.
if HAVE_FORTRAN
FORTRAN_COMMON_SRCS = \
	src/bindings/fortran/wrappers.f90       \
	$(END)

noinst_LTLIBRARIES += libdlb_common_fortran.la
libdlb_common_fortran_la_FCFLAGS = $(PERFO_FCFLAGS) $(AM_FCFLAGS)
libdlb_common_fortran_la_LDFLAGS = $(AM_LDFLAGS)
libdlb_common_fortran_la_SOURCES = $(FORTRAN_COMMON_SRCS)
libdlb_common_fortran_la_LIBADD = libdlb_fortran_mods.la

DLB_CONVENIENCE_LIBS += libdlb_common_fortran.la

if DEBUG_LIB
noinst_LTLIBRARIES += libdlb_common_fortran_dbg.la
libdlb_common_fortran_dbg_la_FCFLAGS = $(DEBUG_FCFLAGS) $(AM_FCFLAGS)
libdlb_common_fortran_dbg_la_LDFLAGS = $(AM_LDFLAGS)
libdlb_common_fortran_dbg_la_SOURCES = $(FORTRAN_COMMON_SRCS)
libdlb_common_fortran_dbg_la_LIBADD = libdlb_fortran_mods.la

DLB_CONVENIENCE_LIBS_DBG += libdlb_common_fortran_dbg.la

endif # DEBUG_LIB
endif # HAVE_FORTRAN

#********************************************************************************
# libdlb.so
#********************************************************************************
SRCS = \
	src/support/debug.c                     \
	src/support/debug.h                     \
	src/support/tracing.c                   \
	src/support/tracing.h                   \
	src/talp/perf_metrics.c                 \
	src/talp/perf_metrics.h                 \
	src/talp/regions.c                      \
	src/talp/regions.h                      \
	src/talp/sample.c                       \
	src/talp/sample.h                       \
	src/talp/talp.c                         \
	src/talp/talp.h                         \
	src/talp/talp_mpi.c                     \
	src/talp/talp_mpi.h                     \
	src/talp/talp_record.c                  \
	src/talp/talp_record.h                  \
	src/mngo/mngo.c                         \
	src/mngo/mngo.h                         \
	src/LB_numThreads/numThreads.c          \
	src/LB_numThreads/numThreads.h          \
	src/LB_numThreads/omptm_omp5.c          \
	src/LB_numThreads/omptm_omp5.h          \
	src/LB_numThreads/omptm_free_agents.c   \
	src/LB_numThreads/omptm_free_agents.h   \
	src/LB_numThreads/omptm_role_shift.c    \
	src/LB_numThreads/omptm_role_shift.h    \
	src/LB_numThreads/omptool.c             \
	src/LB_numThreads/omptool.h             \
	src/LB_comm/shmem_cpuinfo.c             \
	src/LB_comm/shmem_cpuinfo.h             \
	src/LB_comm/shmem_lewi_async.c          \
	src/LB_comm/shmem_lewi_async.h          \
	src/LB_comm/shmem_lewi_light.c          \
	src/LB_comm/shmem_lewi_light.h          \
	src/LB_comm/shmem_mngo.c                \
	src/LB_comm/shmem_mngo.h                \
	src/LB_comm/shmem_procinfo.c            \
	src/LB_comm/shmem_procinfo.h            \
	src/LB_policies/lewi.c                  \
	src/LB_policies/lewi.h                  \
	src/LB_policies/lewi_async.c            \
	src/LB_policies/lewi_async.h            \
	src/LB_policies/lewi_mask.c             \
	src/LB_policies/lewi_mask.h             \
	src/LB_core/DLB_kernel.c                \
	src/LB_core/DLB_kernel.h                \
	src/LB_core/fork_handler.c              \
	src/LB_core/fork_handler.h              \
	src/LB_core/node_barrier.c              \
	src/LB_core/node_barrier.h              \
	$(END)

lib_LTLIBRARIES += libdlb.la
libdlb_la_CPPFLAGS = $(PERFO_CPPFLAGS) $(AM_CPPFLAGS)
libdlb_la_CFLAGS = $(PERFO_CFLAGS) $(AM_CFLAGS)
libdlb_la_LDFLAGS = $(AM_LDFLAGS)
libdlb_la_SOURCES = $(SRCS)
libdlb_la_LIBADD = $(DLB_CONVENIENCE_LIBS)
if HAVE_FORTRAN
# Override Automake linker selection:
# We don't know if DLB_CONVENIENCE_LIBS contains some Fortran symbol so we need to
# force C or Fortran link depening on whether we have Fortran enabled.
libdlb_la_LINK = $(LIBTOOL) $(AM_V_lt) --tag=FC $(AM_LIBTOOLFLAGS) \
                 $(LIBTOOLFLAGS) --mode=link $(FCLD) $(libdlb_la_FCFLAGS) \
                 $(FCFLAGS) $(libdlb_la_LDFLAGS) $(LDFLAGS) -o $@
AM_V_libdlb_la_LINK = $(AM_V_FCLD)
else
libdlb_la_LINK = $(LIBTOOL) $(AM_V_lt) --tag=CC $(AM_LIBTOOLFLAGS) \
                 $(LIBTOOLFLAGS) --mode=link $(CCLD) $(libdlb_la_CFLAGS) \
                 $(CFLAGS) $(libdlb_la_LDFLAGS) $(LDFLAGS) -o $@
AM_V_libdlb_la_LINK = $(AM_V_CCLD)
endif

if DEBUG_LIB
lib_LTLIBRARIES += libdlb_dbg.la
libdlb_dbg_la_CPPFLAGS = $(DEBUG_CPPFLAGS) $(AM_CPPFLAGS)
libdlb_dbg_la_CFLAGS = $(DEBUG_CFLAGS) $(AM_CFLAGS)
libdlb_dbg_la_LDFLAGS = $(AM_LDFLAGS)
libdlb_dbg_la_SOURCES = $(SRCS)
libdlb_dbg_la_LIBADD = $(DLB_CONVENIENCE_LIBS_DBG)
if HAVE_FORTRAN
libdlb_dbg_la_LINK = $(LIBTOOL) $(AM_V_lt) --tag=FC $(AM_LIBTOOLFLAGS) \
                     $(LIBTOOLFLAGS) --mode=link $(FCLD) $(libdlb_dbg_la_FCFLAGS) \
                     $(FCFLAGS) $(libdlb_dbg_la_LDFLAGS) $(LDFLAGS) -o $@
AM_V_libdlb_dbg_la_LINK = $(AM_V_FCLD)
else
libdlb_dbg_la_LINK = $(LIBTOOL) $(AM_V_lt) --tag=CC $(AM_LIBTOOLFLAGS) \
                     $(LIBTOOLFLAGS) --mode=link $(CCLD) $(libdlb_dbg_la_CFLAGS) \
                     $(CFLAGS) $(libdlb_dbg_la_LDFLAGS) $(LDFLAGS) -o $@
AM_V_libdlb_dbg_la_LINK = $(AM_V_CCLD)
endif
endif

if INSTRUMENTATION_LIB
lib_LTLIBRARIES += libdlb_instr.la
libdlb_instr_la_CPPFLAGS = $(INSTR_CPPFLAGS) $(AM_CPPFLAGS)
libdlb_instr_la_CFLAGS = $(INSTR_CFLAGS) $(AM_CFLAGS)
libdlb_instr_la_LDFLAGS = $(AM_LDFLAGS)
libdlb_instr_la_SOURCES = $(SRCS)
libdlb_instr_la_LIBADD = $(DLB_CONVENIENCE_LIBS)
if HAVE_FORTRAN
libdlb_instr_la_LINK = $(LIBTOOL) $(AM_V_lt) --tag=FC $(AM_LIBTOOLFLAGS) \
                       $(LIBTOOLFLAGS) --mode=link $(FCLD) $(libdlb_instr_la_FCFLAGS) \
                       $(FCFLAGS) $(libdlb_instr_la_LDFLAGS) $(LDFLAGS) -o $@
AM_V_libdlb_instr_la_LINK = $(AM_V_FCLD)
else
libdlb_instr_la_LINK = $(LIBTOOL) $(AM_V_lt) --tag=CC $(AM_LIBTOOLFLAGS) \
                       $(LIBTOOLFLAGS) --mode=link $(CCLD) $(libdlb_instr_la_CFLAGS) \
                       $(CFLAGS) $(libdlb_instr_la_LDFLAGS) $(LDFLAGS) -o $@
AM_V_libdlb_instr_la_LINK = $(AM_V_CCLD)
endif
endif

if INSTRUMENTATION_DEBUG_LIB
lib_LTLIBRARIES += libdlb_instr_dbg.la
libdlb_instr_dbg_la_CPPFLAGS = $(INSTR_DEBUG_CPPFLAGS) $(AM_CPPFLAGS)
libdlb_instr_dbg_la_CFLAGS = $(INSTR_DEBUG_CFLAGS) $(AM_CFLAGS)
libdlb_instr_dbg_la_LDFLAGS = $(AM_LDFLAGS)
libdlb_instr_dbg_la_SOURCES = $(SRCS)
libdlb_instr_dbg_la_LIBADD = $(DLB_CONVENIENCE_LIBS_DBG)
if HAVE_FORTRAN
libdlb_instr_dbg_la_LINK = $(LIBTOOL) $(AM_V_lt) --tag=FC $(AM_LIBTOOLFLAGS) \
                           $(LIBTOOLFLAGS) --mode=link $(FCLD) $(libdlb_instr_dbg_la_FCFLAGS) \
                           $(FCFLAGS) $(libdlb_instr_dbg_la_LDFLAGS) $(LDFLAGS) -o $@
AM_V_libdlb_instr_dbg_la_LINK = $(AM_V_FCLD)
else
libdlb_instr_dbg_la_LINK = $(LIBTOOL) $(AM_V_lt) --tag=CC $(AM_LIBTOOLFLAGS) \
                           $(LIBTOOLFLAGS) --mode=link $(CCLD) $(libdlb_instr_dbg_la_CFLAGS) \
                           $(CFLAGS) $(libdlb_instr_dbg_la_LDFLAGS) $(LDFLAGS) -o $@
AM_V_libdlb_instr_dbg_la_LINK = $(AM_V_CCLD)
endif
endif

#********************************************************************************
# libdlb_mpi.so
#********************************************************************************
if BUILD_MPI_LIB
MPI_SRCS = \
	src/mpi/mpi_core.c           \
	src/mpi/mpi_core.h           \
	$(END)

MPI_SRCS_NODIST = \
	src/mpi/config_mpi.h           \
	src/mpi/dlb_mpi_hooks_c.c      \
	src/mpi/dlb_mpi_hooks_c.h      \
	src/mpi/dlb_mpi_hooks_f.c      \
	src/mpi/dlb_mpi_hooks_f.h      \
	src/mpi/mpi_calls_coded.c      \
	src/mpi/mpi_calls_coded.h      \
	$(END)

if MPI_F08TS
MPI_SRCS_NODIST += \
	src/mpi/dlb_mpi_hooks_cdesc.c  \
	$(END)
endif

if MPI_F08
MPI_WRAPPERS = \
	src/mpi/mpi_wrappers_f08_init.F90        \
	src/mpi/mpi_wrappers_f08_comm_spawn.F90  \
	$(END)
endif

MPI_WRAPPERS_NODIST = \
	src/mpi/mpi_wrappers_c.c        \
	src/mpi/mpi_wrappers_f.c        \
	$(END)

if MPI_F08
MPI_WRAPPERS_NODIST += \
	src/mpi/mpi_wrappers_f08.F90    \
	$(END)
endif

if MPI_F08TS
MPI_WRAPPERS_NODIST += \
	src/mpi/mpi_wrappers_f08ts.F90  \
	$(END)
endif

lib_LTLIBRARIES += libdlb_mpi.la
libdlb_mpi_la_CPPFLAGS = $(PERFO_CPPFLAGS) $(AM_CPPFLAGS) $(AM_MPI_CPPFLAGS)
libdlb_mpi_la_CFLAGS = $(PERFO_CFLAGS) $(AM_CFLAGS)
libdlb_mpi_la_FCFLAGS = $(PERFO_FCFLAGS) $(AM_FCFLAGS) $(AM_MPI_FCFLAGS)
libdlb_mpi_la_LDFLAGS = $(AM_LDFLAGS) $(AM_MPIF_LDFLAGS)
libdlb_mpi_la_SOURCES = $(SRCS) $(MPI_SRCS) $(MPI_WRAPPERS)
nodist_libdlb_mpi_la_SOURCES = $(MPI_SRCS_NODIST) $(MPI_WRAPPERS_NODIST)
libdlb_mpi_la_LIBADD = $(DLB_CONVENIENCE_LIBS)
if HAVE_FORTRAN
libdlb_mpi_la_LINK = $(LIBTOOL) $(AM_V_lt) --tag=FC $(AM_LIBTOOLFLAGS) \
                     $(LIBTOOLFLAGS) --mode=link $(FCLD) $(libdlb_mpi_la_FCFLAGS) \
                     $(FCFLAGS) $(libdlb_mpi_la_LDFLAGS) $(LDFLAGS) -o $@
AM_V_libdlb_mpi_la_LINK = $(AM_V_FCLD)
else
libdlb_mpi_la_LINK = $(LIBTOOL) $(AM_V_lt) --tag=CC $(AM_LIBTOOLFLAGS) \
                     $(LIBTOOLFLAGS) --mode=link $(CCLD) $(libdlb_mpi_la_CFLAGS) \
                     $(CFLAGS) $(libdlb_mpi_la_LDFLAGS) $(LDFLAGS) -o $@
AM_V_libdlb_mpi_la_LINK = $(AM_V_CCLD)
endif

if DEBUG_LIB
lib_LTLIBRARIES += libdlb_mpi_dbg.la
libdlb_mpi_dbg_la_CPPFLAGS = $(DEBUG_CPPFLAGS) $(AM_CPPFLAGS) $(AM_MPI_CPPFLAGS)
libdlb_mpi_dbg_la_CFLAGS = $(DEBUG_CFLAGS) $(AM_CFLAGS)
libdlb_mpi_dbg_la_FCFLAGS = $(DEBUG_FCFLAGS) $(AM_FCFLAGS) $(AM_MPI_FCFLAGS)
libdlb_mpi_dbg_la_LDFLAGS = $(AM_LDFLAGS) $(AM_MPIF_LDFLAGS)
libdlb_mpi_dbg_la_SOURCES = $(SRCS) $(MPI_SRCS) $(MPI_WRAPPERS)
nodist_libdlb_mpi_dbg_la_SOURCES = $(MPI_SRCS_NODIST) $(MPI_WRAPPERS_NODIST)
libdlb_mpi_dbg_la_LIBADD = $(DLB_CONVENIENCE_LIBS_DBG)
if HAVE_FORTRAN
libdlb_mpi_dbg_la_LINK = $(LIBTOOL) $(AM_V_lt) --tag=FC $(AM_LIBTOOLFLAGS) \
                         $(LIBTOOLFLAGS) --mode=link $(FCLD) $(libdlb_mpi_dbg_la_FCFLAGS) \
                         $(FCFLAGS) $(libdlb_mpi_dbg_la_LDFLAGS) $(LDFLAGS) -o $@
AM_V_libdlb_mpi_dbg_la_LINK = $(AM_V_FCLD)
else
libdlb_mpi_dbg_la_LINK = $(LIBTOOL) $(AM_V_lt) --tag=CC $(AM_LIBTOOLFLAGS) \
                         $(LIBTOOLFLAGS) --mode=link $(CCLD) $(libdlb_mpi_dbg_la_CFLAGS) \
                         $(CFLAGS) $(libdlb_mpi_dbg_la_LDFLAGS) $(LDFLAGS) -o $@
AM_V_libdlb_mpi_dbg_la_LINK = $(AM_V_CCLD)
endif # HAVE_FORTRAN
endif # DEBUG_LIB

if INSTRUMENTATION_LIB
lib_LTLIBRARIES += libdlb_mpi_instr.la
libdlb_mpi_instr_la_CPPFLAGS = $(INSTR_CPPFLAGS) $(AM_CPPFLAGS) $(AM_MPI_CPPFLAGS)
libdlb_mpi_instr_la_CFLAGS = $(INSTR_CFLAGS) $(AM_CFLAGS)
libdlb_mpi_instr_la_FCFLAGS = $(INSTR_FCFLAGS) $(AM_FCFLAGS) $(AM_MPI_FCFLAGS)
libdlb_mpi_instr_la_LDFLAGS = $(AM_LDFLAGS) $(AM_MPIF_LDFLAGS)
libdlb_mpi_instr_la_SOURCES = $(SRCS) $(MPI_SRCS)
nodist_libdlb_mpi_instr_la_SOURCES = $(MPI_SRCS_NODIST)
libdlb_mpi_instr_la_LIBADD = $(DLB_CONVENIENCE_LIBS)
if HAVE_FORTRAN
libdlb_mpi_instr_la_LINK = $(LIBTOOL) $(AM_V_lt) --tag=FC $(AM_LIBTOOLFLAGS) \
                           $(LIBTOOLFLAGS) --mode=link $(FCLD) $(libdlb_mpi_instr_la_FCFLAGS) \
                           $(FCFLAGS) $(libdlb_mpi_instr_la_LDFLAGS) $(LDFLAGS) -o $@
AM_V_libdlb_mpi_instr_la_LINK = $(AM_V_FCLD)
else
libdlb_mpi_instr_la_LINK = $(LIBTOOL) $(AM_V_lt) --tag=CC $(AM_LIBTOOLFLAGS) \
                           $(LIBTOOLFLAGS) --mode=link $(CCLD) $(libdlb_mpi_instr_la_CFLAGS) \
                           $(CFLAGS) $(libdlb_mpi_instr_la_LDFLAGS) $(LDFLAGS) -o $@
AM_V_libdlb_mpi_instr_la_LINK = $(AM_V_CCLD)
endif # HAVE_FORTRAN
endif # INSTRUMENTATION_LIB

if INSTRUMENTATION_DEBUG_LIB
lib_LTLIBRARIES += libdlb_mpi_instr_dbg.la
libdlb_mpi_instr_dbg_la_CPPFLAGS = $(INSTR_DEBUG_CPPFLAGS) $(AM_CPPFLAGS) $(AM_MPI_CPPFLAGS)
libdlb_mpi_instr_dbg_la_CFLAGS = $(INSTR_DEBUG_CFLAGS) $(AM_CFLAGS)
libdlb_mpi_instr_dbg_la_FCFLAGS = $(INSTR_DEBUG_FCFLAGS) $(AM_FCFLAGS) $(AM_MPI_FCFLAGS)
libdlb_mpi_instr_dbg_la_LDFLAGS = $(AM_LDFLAGS) $(AM_MPIF_LDFLAGS)
libdlb_mpi_instr_dbg_la_SOURCES = $(SRCS) $(MPI_SRCS)
nodist_libdlb_mpi_instr_dbg_la_SOURCES = $(MPI_SRCS_NODIST)
libdlb_mpi_instr_dbg_la_LIBADD = $(DLB_CONVENIENCE_LIBS_DBG)
if HAVE_FORTRAN
libdlb_mpi_instr_dbg_la_LINK = $(LIBTOOL) $(AM_V_lt) --tag=FC $(AM_LIBTOOLFLAGS) \
                               $(LIBTOOLFLAGS) --mode=link $(FCLD) $(libdlb_mpi_instr_dbg_la_FCFLAGS) \
                               $(FCFLAGS) $(libdlb_mpi_instr_dbg_la_LDFLAGS) $(LDFLAGS) -o $@
AM_V_libdlb_mpi_instr_dbg_la_LINK = $(AM_V_FCLD)
else
libdlb_mpi_instr_dbg_la_LINK = $(LIBTOOL) $(AM_V_lt) --tag=CC $(AM_LIBTOOLFLAGS) \
                               $(LIBTOOLFLAGS) --mode=link $(CCLD) $(libdlb_mpi_instr_dbg_la_CFLAGS) \
                               $(CFLAGS) $(libdlb_mpi_instr_dbg_la_LDFLAGS) $(LDFLAGS) -o $@
AM_V_libdlb_mpi_instr_dbg_la_LINK = $(AM_V_CCLD)
endif # HAVE_FORTRAN
endif # INSTRUMENTATION_DEBUG_LIB
endif # BUILD_MPI_LIB

#********************************************************************************
# libdlb_mpic.so
#********************************************************************************
if BUILD_MPIC_LIB
MPIC_SRCS = \
	src/mpi/mpi_core.c           \
	src/mpi/mpi_core.h           \
	$(END)

MPIC_SRCS_NODIST = \
	src/mpi/mpi_calls_coded.c    \
	src/mpi/mpi_calls_coded.h    \
	src/mpi/dlb_mpi_hooks_c.c    \
	src/mpi/dlb_mpi_hooks_c.h    \
	$(END)

MPIC_WRAPPERS_NODIST = \
	src/mpi/mpi_wrappers_c.c     \
	$(END)

lib_LTLIBRARIES += libdlb_mpic.la
libdlb_mpic_la_CPPFLAGS = $(PERFO_CPPFLAGS) $(AM_CPPFLAGS) $(AM_MPI_CPPFLAGS)
libdlb_mpic_la_CFLAGS = $(PERFO_CFLAGS) $(AM_CFLAGS)
libdlb_mpic_la_LDFLAGS = $(AM_LDFLAGS) $(AM_MPI_LDFLAGS)
libdlb_mpic_la_SOURCES = $(SRCS) $(MPIC_SRCS)
nodist_libdlb_mpic_la_SOURCES = $(MPIC_SRCS_NODIST) $(MPIC_WRAPPERS_NODIST)
libdlb_mpic_la_LIBADD = libdlb_common.la

if DEBUG_LIB
lib_LTLIBRARIES += libdlb_mpic_dbg.la
libdlb_mpic_dbg_la_CPPFLAGS = $(DEBUG_CPPFLAGS) $(AM_CPPFLAGS) $(AM_MPI_CPPFLAGS)
libdlb_mpic_dbg_la_CFLAGS = $(DEBUG_CFLAGS) $(AM_CFLAGS)
libdlb_mpic_dbg_la_LDFLAGS = $(AM_LDFLAGS) $(AM_MPI_LDFLAGS)
libdlb_mpic_dbg_la_SOURCES = $(SRCS) $(MPIC_SRCS)
nodist_libdlb_mpic_dbg_la_SOURCES = $(MPIC_SRCS_NODIST) $(MPIC_WRAPPERS_NODIST)
libdlb_mpic_dbg_la_LIBADD = libdlb_common_dbg.la
endif

if INSTRUMENTATION_LIB
lib_LTLIBRARIES += libdlb_mpic_instr.la
libdlb_mpic_instr_la_CPPFLAGS = $(INSTR_CPPFLAGS) $(AM_CPPFLAGS) $(AM_MPI_CPPFLAGS)
libdlb_mpic_instr_la_CFLAGS = $(INSTR_CFLAGS) $(AM_CFLAGS)
libdlb_mpic_instr_la_LDFLAGS = $(AM_LDFLAGS) $(AM_MPI_LDFLAGS)
libdlb_mpic_instr_la_SOURCES = $(SRCS) $(MPIC_SRCS)
nodist_libdlb_mpic_instr_la_SOURCES = $(MPIC_SRCS_NODIST)
libdlb_mpic_instr_la_LIBADD = libdlb_common.la
endif

if INSTRUMENTATION_DEBUG_LIB
lib_LTLIBRARIES += libdlb_mpic_instr_dbg.la
libdlb_mpic_instr_dbg_la_CPPFLAGS = $(INSTR_DEBUG_CPPFLAGS) $(AM_CPPFLAGS) $(AM_MPI_CPPFLAGS)
libdlb_mpic_instr_dbg_la_CFLAGS = $(INSTR_DEBUG_CFLAGS) $(AM_CFLAGS)
libdlb_mpic_instr_dbg_la_LDFLAGS = $(AM_LDFLAGS) $(AM_MPI_LDFLAGS)
libdlb_mpic_instr_dbg_la_SOURCES = $(SRCS) $(MPIC_SRCS)
nodist_libdlb_mpic_instr_dbg_la_SOURCES = $(MPIC_SRCS_NODIST)
libdlb_mpic_instr_dbg_la_LIBADD = libdlb_common_dbg.la
endif
endif # BUILD_MPIC_LIB

#********************************************************************************
# libdlb_mpif.so
#********************************************************************************
if BUILD_MPIF_LIB
MPIF_SRCS = \
	src/mpi/mpi_core.c           \
	src/mpi/mpi_core.h           \
	$(END)

MPIF_SRCS_NODIST = \
	src/mpi/config_mpi.h           \
	src/mpi/dlb_mpi_hooks_c.c      \
	src/mpi/dlb_mpi_hooks_c.h      \
	src/mpi/dlb_mpi_hooks_f.c      \
	src/mpi/dlb_mpi_hooks_f.h      \
	src/mpi/mpi_calls_coded.c      \
	src/mpi/mpi_calls_coded.h      \
	$(END)

if MPI_F08TS
MPIF_SRCS_NODIST += \
	src/mpi/dlb_mpi_hooks_cdesc.c  \
	$(END)
endif

if MPI_F08
MPIF_WRAPPERS = \
	src/mpi/mpi_wrappers_f08_init.F90        \
	src/mpi/mpi_wrappers_f08_comm_spawn.F90  \
	$(END)
endif

MPIF_WRAPPERS_NODIST = \
	src/mpi/mpi_wrappers_f.c        \
	$(END)

if MPI_F08
MPIF_WRAPPERS_NODIST += \
	src/mpi/mpi_wrappers_f08.F90    \
	$(END)
endif

if MPI_F08TS
MPIF_WRAPPERS_NODIST += \
	src/mpi/mpi_wrappers_f08ts.F90  \
	$(END)
endif

lib_LTLIBRARIES += libdlb_mpif.la
libdlb_mpif_la_CPPFLAGS = $(PERFO_CPPFLAGS) $(AM_CPPFLAGS) $(AM_MPI_CPPFLAGS)
libdlb_mpif_la_CFLAGS = $(PERFO_CFLAGS) $(AM_CFLAGS)
libdlb_mpif_la_FCFLAGS = $(PERFO_FCFLAGS) $(AM_FCFLAGS) $(AM_MPI_FCFLAGS)
libdlb_mpif_la_LDFLAGS = $(AM_LDFLAGS) $(AM_MPIF_LDFLAGS)
libdlb_mpif_la_SOURCES = $(SRCS) $(MPIF_SRCS) $(MPIF_WRAPPERS)
nodist_libdlb_mpif_la_SOURCES = $(MPIF_SRCS_NODIST) $(MPIF_WRAPPERS_NODIST)
libdlb_mpif_la_LIBADD = $(DLB_CONVENIENCE_LIBS)
# libdlb_mpif.so always needs link overriding since it needs Fortran enabled
libdlb_mpif_la_LINK = $(LIBTOOL) $(AM_V_lt) --tag=FC $(AM_LIBTOOLFLAGS) \
                      $(LIBTOOLFLAGS) --mode=link $(FCLD) $(libdlb_mpif_la_FCFLAGS) \
                      $(FCFLAGS) $(libdlb_mpif_la_LDFLAGS) $(LDFLAGS) -o $@
AM_V_libdlb_mpif_la_LINK = $(AM_V_FCLD)

if DEBUG_LIB
lib_LTLIBRARIES += libdlb_mpif_dbg.la
libdlb_mpif_dbg_la_CPPFLAGS = $(DEBUG_CPPFLAGS) $(AM_CPPFLAGS) $(AM_MPI_CPPFLAGS)
libdlb_mpif_dbg_la_CFLAGS = $(DEBUG_CFLAGS) $(AM_CFLAGS)
libdlb_mpif_dbg_la_FCFLAGS = $(DEBUG_FCFLAGS) $(AM_FCFLAGS) $(AM_MPI_FCFLAGS)
libdlb_mpif_dbg_la_LDFLAGS = $(AM_LDFLAGS) $(AM_MPIF_LDFLAGS)
libdlb_mpif_dbg_la_SOURCES = $(SRCS) $(MPIF_SRCS) $(MPIF_WRAPPERS)
nodist_libdlb_mpif_dbg_la_SOURCES = $(MPIF_SRCS_NODIST) $(MPIF_WRAPPERS_NODIST)
libdlb_mpif_dbg_la_LIBADD = $(DLB_CONVENIENCE_LIBS_DBG)
libdlb_mpif_dbg_la_LINK = $(LIBTOOL) $(AM_V_lt) --tag=FC $(AM_LIBTOOLFLAGS) \
                          $(LIBTOOLFLAGS) --mode=link $(FCLD) $(libdlb_mpif_dbg_la_FCFLAGS) \
                          $(FCFLAGS) $(libdlb_mpif_dbg_la_LDFLAGS) $(LDFLAGS) -o $@
AM_V_libdlb_mpif_dbg_la_LINK = $(AM_V_FCLD)
endif # DEBUG_LIB

if INSTRUMENTATION_LIB
lib_LTLIBRARIES += libdlb_mpif_instr.la
libdlb_mpif_instr_la_CPPFLAGS = $(INSTR_CPPFLAGS) $(AM_CPPFLAGS) $(AM_MPI_CPPFLAGS)
libdlb_mpif_instr_la_CFLAGS = $(INSTR_CFLAGS) $(AM_CFLAGS)
libdlb_mpif_instr_la_FCFLAGS = $(INSTR_FCFLAGS) $(AM_FCFLAGS) $(AM_MPI_FCFLAGS)
libdlb_mpif_instr_la_LDFLAGS = $(AM_LDFLAGS) $(AM_MPIF_LDFLAGS)
libdlb_mpif_instr_la_SOURCES = $(SRCS) $(MPIF_SRCS)
nodist_libdlb_mpif_instr_la_SOURCES = $(MPIF_SRCS_NODIST)
libdlb_mpif_instr_la_LIBADD = $(DLB_CONVENIENCE_LIBS)
libdlb_mpif_instr_la_LINK = $(LIBTOOL) $(AM_V_lt) --tag=FC $(AM_LIBTOOLFLAGS) \
                            $(LIBTOOLFLAGS) --mode=link $(FCLD) $(libdlb_mpif_instr_la_FCFLAGS) \
                            $(FCFLAGS) $(libdlb_mpif_instr_la_LDFLAGS) $(LDFLAGS) -o $@
AM_V_libdlb_mpif_instr_la_LINK = $(AM_V_FCLD)
endif # INSTRUMENTATION_LIB

if INSTRUMENTATION_DEBUG_LIB
lib_LTLIBRARIES += libdlb_mpif_instr_dbg.la
libdlb_mpif_instr_dbg_la_CPPFLAGS = $(INSTR_DEBUG_CPPFLAGS) $(AM_CPPFLAGS) $(AM_MPI_CPPFLAGS)
libdlb_mpif_instr_dbg_la_CFLAGS = $(INSTR_DEBUG_CFLAGS) $(AM_CFLAGS)
libdlb_mpif_instr_dbg_la_FCFLAGS = $(INSTR_DEBUG_FCFLAGS) $(AM_FCFLAGS) $(AM_MPI_FCFLAGS)
libdlb_mpif_instr_dbg_la_LDFLAGS = $(AM_LDFLAGS) $(AM_MPIF_LDFLAGS)
libdlb_mpif_instr_dbg_la_SOURCES = $(SRCS) $(MPIF_SRCS)
nodist_libdlb_mpif_instr_dbg_la_SOURCES = $(MPIF_SRCS_NODIST)
libdlb_mpif_instr_dbg_la_LIBADD = $(DLB_CONVENIENCE_LIBS_DBG)
libdlb_mpif_instr_dbg_la_LINK = \
        $(LIBTOOL) $(AM_V_lt) --tag=FC $(AM_LIBTOOLFLAGS) \
        $(LIBTOOLFLAGS) --mode=link $(FCLD) $(libdlb_mpif_instr_dbg_la_FCFLAGS) \
        $(FCFLAGS) $(libdlb_mpif_instr_dbg_la_LDFLAGS) $(LDFLAGS) -o $@
AM_V_libdlb_mpif_instr_dbg_la_LINK = $(AM_V_FCLD)
endif # INSTRUMENTATION_DEBUG_LIB
endif # BUILD_MPIF_LIB

#********************************************************************************
# libdlb_cupti.so
#********************************************************************************
if CUPTI_PLUGIN
CUPTI_SRCS = \
	src/talp/backends/backend_utils.h     \
	src/talp/backends/cupti.c             \
	src/talp/backends/dlb_openacc_abi.h   \
	src/talp/backends/gpu_record_utils.c  \
	src/talp/backends/gpu_record_utils.h  \
	src/talp/backends/openacc_hooks.c     \
	src/talp/backends/openacc_hooks.h     \
	$(END)

lib_LTLIBRARIES += libdlb_cupti.la
libdlb_cupti_la_CPPFLAGS = $(PERFO_CPPFLAGS) $(AM_CPPFLAGS) $(CUDA_CPPFLAGS)
libdlb_cupti_la_CFLAGS = $(PERFO_CFLAGS) $(AM_CFLAGS)
libdlb_cupti_la_LDFLAGS = $(AM_LDFLAGS) $(CUDA_LDFLAGS)
libdlb_cupti_la_SOURCES = $(CUPTI_SRCS)
endif #CUPTI_PLUGIN

#********************************************************************************
# libdlb_rocprofilerv2.so
#********************************************************************************
if ROCM_ROCPROFV2_PLUGIN
ROCPROFILERV2_SRCS = \
	src/talp/backends/backend_utils.h     \
	src/talp/backends/rocprofilerv2.c     \
	src/talp/backends/gpu_record_utils.c  \
	src/talp/backends/gpu_record_utils.h  \
	$(END)

lib_LTLIBRARIES += libdlb_rocprofilerv2.la
libdlb_rocprofilerv2_la_CPPFLAGS = $(PERFO_CPPFLAGS) $(AM_CPPFLAGS) $(ROCM_CPPFLAGS)
libdlb_rocprofilerv2_la_CFLAGS = $(PERFO_CFLAGS) $(AM_CFLAGS)
libdlb_rocprofilerv2_la_LDFLAGS = $(AM_LDFLAGS) $(ROCM_ROCPROFV2_LDFLAGS)
libdlb_rocprofilerv2_la_SOURCES = $(ROCPROFILERV2_SRCS)
endif #ROCM_ROCPROFV2_PLUGIN

#********************************************************************************
# libdlb_rocprofiler-sdk.so
#********************************************************************************
if ROCM_ROCPROFSDK_PLUGIN
ROCPROFILER_SDK_SRCS = \
	src/talp/backends/backend_utils.h     \
	src/talp/backends/dlb_openacc_abi.h   \
	src/talp/backends/gpu_record_utils.c  \
	src/talp/backends/gpu_record_utils.h  \
	src/talp/backends/openacc_hooks.c     \
	src/talp/backends/openacc_hooks.h     \
	src/talp/backends/rocprofiler_sdk.c   \
	$(END)

lib_LTLIBRARIES += libdlb_rocprofiler-sdk.la
libdlb_rocprofiler_sdk_la_CPPFLAGS = $(PERFO_CPPFLAGS) $(AM_CPPFLAGS) $(ROCM_CPPFLAGS)
libdlb_rocprofiler_sdk_la_CFLAGS = $(PERFO_CFLAGS) $(AM_CFLAGS)
libdlb_rocprofiler_sdk_la_LDFLAGS = $(AM_LDFLAGS) $(ROCM_ROCPROFSDK_LDFLAGS)
libdlb_rocprofiler_sdk_la_SOURCES = $(ROCPROFILER_SDK_SRCS)
endif #ROCM_ROCPROFSDK_PLUGIN

#********************************************************************************
# libdlb_papi.so
#********************************************************************************
if PAPI_PLUGIN
PAPI_SRCS = \
	src/talp/backends/backend_utils.h     \
	src/talp/backends/papi.c              \
	$(END)

lib_LTLIBRARIES += libdlb_papi.la
libdlb_papi_la_CPPFLAGS = $(PERFO_CPPFLAGS) $(AM_CPPFLAGS) $(PAPI_CPPFLAGS)
libdlb_papi_la_CFLAGS = $(PERFO_CFLAGS) $(AM_CFLAGS)
libdlb_papi_la_LDFLAGS = $(AM_LDFLAGS) $(PAPI_LDFLAGS)
libdlb_papi_la_SOURCES = $(PAPI_SRCS)
endif #PAPI_PLUGIN

#********************************************************************************
# libdlb_perf.so
#********************************************************************************
# Always built: this backend only needs Linux kernel headers, no external
# library to detect/link against. Uses the perf_event_open syscall directly.
PERF_SRCS = \
	src/talp/backends/backend_utils.h     \
	src/talp/backends/perf.c              \
	src/talp/backends/perf_event_syscall.c \
	src/talp/backends/perf_event_syscall.h \
	$(END)

lib_LTLIBRARIES += libdlb_perf.la
libdlb_perf_la_CPPFLAGS = $(PERFO_CPPFLAGS) $(AM_CPPFLAGS)
libdlb_perf_la_CFLAGS = $(PERFO_CFLAGS) $(AM_CFLAGS)
libdlb_perf_la_LDFLAGS = $(AM_LDFLAGS)
libdlb_perf_la_SOURCES = $(PERF_SRCS)

#********************************************************************************
# libdlb_ear.so
#********************************************************************************
if EAR_PLUGIN
EAR_SRCS = \
	src/talp/backends/backend_utils.h     \
	src/talp/backends/ear.c               \
	$(END)

lib_LTLIBRARIES += libdlb_ear.la
libdlb_ear_la_CPPFLAGS = $(PERFO_CPPFLAGS) $(AM_CPPFLAGS) $(EAR_CPPFLAGS)
libdlb_ear_la_CFLAGS = $(PERFO_CFLAGS) $(AM_CFLAGS)
libdlb_ear_la_LDFLAGS = $(AM_LDFLAGS) $(EAR_LDFLAGS)
libdlb_ear_la_SOURCES = $(EAR_SRCS)
endif #EAR_PLUGIN

#********************************************************************************
# libdlb_seanerbus.so
#********************************************************************************
if HAVE_SEANERBUS
SEANERBUS_SRCS = \
	src/talp/backends/backend_utils.h    \
	src/talp/backends/seanerbus.c        \
	$(END)

lib_LTLIBRARIES += libdlb_seanerbus.la
libdlb_seanerbus_la_CPPFLAGS = $(PERFO_CPPFLAGS) $(AM_CPPFLAGS) $(SEANERBUS_CFLAGS)
libdlb_seanerbus_la_CFLAGS = $(PERFO_CFLAGS) $(AM_CFLAGS)
libdlb_seanerbus_la_LDFLAGS = $(AM_LDFLAGS) $(SEANERBUS_LIBS)
libdlb_seanerbus_la_SOURCES = $(SEANERBUS_SRCS)
endif #HAVE_SEANERBUS

#********************************************************************************
# Support binaries
#********************************************************************************
dlb_cmd_impl_sources = \
	src/cli/dlb_cmd_impl.c \
	src/cli/dlb_cmd_impl.h \
	$(END)

bin_PROGRAMS += dlb
dlb_SOURCES = src/cli/dlb.c $(dlb_cmd_impl_sources)
dlb_CPPFLAGS = $(PERFO_CPPFLAGS) $(AM_CPPFLAGS)
dlb_CFLAGS = $(PERFO_CFLAGS) $(AM_CFLAGS)
dlb_LDADD = libdlb.la

bin_PROGRAMS += dlb_run
dlb_run_SOURCES = src/cli/dlb_run.c
dlb_run_CPPFLAGS = $(PERFO_CPPFLAGS) $(AM_CPPFLAGS)
dlb_run_CFLAGS = $(PERFO_CFLAGS) $(AM_CFLAGS)
dlb_run_LDADD = libdlb.la

bin_PROGRAMS += dlb_shm
dlb_shm_SOURCES = src/cli/dlb_shm.c
dlb_shm_CPPFLAGS = $(PERFO_CPPFLAGS) $(AM_CPPFLAGS)
dlb_shm_CFLAGS = $(PERFO_CFLAGS) $(AM_CFLAGS)
dlb_shm_LDADD = libdlb.la

bin_PROGRAMS += dlb_taskset
dlb_taskset_SOURCES = src/cli/dlb_taskset.c
dlb_taskset_CPPFLAGS = $(PERFO_CPPFLAGS) $(AM_CPPFLAGS)
dlb_taskset_CFLAGS = $(PERFO_CFLAGS) $(AM_CFLAGS)
dlb_taskset_LDADD = libdlb.la

if HAVE_OPENMP
bin_PROGRAMS += dlb_tester
dlb_tester_SOURCES = src/cli/dlb_tester.c
dlb_tester_CPPFLAGS = $(PERFO_CPPFLAGS) $(AM_CPPFLAGS)
dlb_tester_CFLAGS = $(PERFO_CFLAGS) $(AM_CFLAGS) $(OPENMP_CFLAGS)
dlb_tester_LDADD = libdlb.la
endif

if HAVE_MPI
bin_PROGRAMS += dlb_mpi
dlb_mpi_SOURCES = src/cli/dlb_mpi.c $(dlb_cmd_impl_sources)
dlb_mpi_CPPFLAGS = $(PERFO_CPPFLAGS) $(AM_CPPFLAGS) $(AM_MPI_CPPFLAGS)
dlb_mpi_CFLAGS = $(PERFO_CFLAGS) $(AM_CFLAGS)
dlb_mpi_LDFLAGS = $(AM_LDFLAGS) $(AM_MPI_LDFLAGS)
dlb_mpi_LDADD = libdlb.la
endif


#********************************************************************************
# cmake
#********************************************************************************
CMAKE_CONFIG_FILE = $(top_srcdir)/cmake/DLBConfig.cmake
CMAKE_VERSION_FILE = $(top_srcdir)/cmake/DLBConfigVersion.cmake.in
CMAKE_VERSION_GEN_FILE = $(builddir)/cmake/DLBConfigVersion.cmake

EXTRA_DIST += \
	$(CMAKE_CONFIG_FILE)  \
	$(CMAKE_VERSION_FILE) \
	$(END)

# needed for install and uninstall rules
CMAKE_FILES_INSTALL_DIR = $(libdir)/cmake
DLB_CMAKE_FILES_INSTALL_DIR = $(CMAKE_FILES_INSTALL_DIR)/DLB
DLB_CMAKE_INSTALLED_FILES = \
	$(DLB_CMAKE_FILES_INSTALL_DIR)/DLBConfig.cmake \
	$(DLB_CMAKE_FILES_INSTALL_DIR)/DLBConfigVersion.cmake \
	$(END)

#################################################################################
### doc                                                                       ###
#################################################################################
#********************************************************************************
# Paraver cfgs
#********************************************************************************
paraver_cfgs = \
	doc/paraver_cfgs/DLB_cpus(4).cfg \
	doc/paraver_cfgs/DLB_cpus(8).cfg \
	doc/paraver_cfgs/DLB_cpus(16).cfg \
	doc/paraver_cfgs/DLB_idle_cpus.cfg \
	doc/paraver_cfgs/DLB_mode.cfg \
	doc/paraver_cfgs/DLB_runtime.cfg \
	doc/paraver_cfgs/DLB_num_threads.cfg \
	doc/paraver_cfgs/DLB_rebind_threads.cfg \
	doc/paraver_cfgs/DLB_thread_binding.cfg \
	doc/paraver_cfgs/DLB_loop.cfg \
	doc/paraver_cfgs/DLB_region_ipc.cfg \
	doc/paraver_cfgs/DLB_region_state.cfg \
	doc/paraver_cfgs/DLB_regions.cfg \
	doc/paraver_cfgs/DLB_Give_Want_number_of_cpus.cfg \
	doc/paraver_cfgs/DLB_callbacks.cfg \
	$(END)

paravercfgsdir = $(datadir)/paraver_cfgs/DLB
dist_paravercfgs_DATA = $(paraver_cfgs)

#********************************************************************************
# Examples
#********************************************************************************
### Barrier ###
barrierexamples_files = \
	doc/examples/barrier/app.c \
	doc/examples/barrier/extrae.xml \
	doc/examples/barrier/README.md \
	doc/examples/barrier/run.sh \
	$(END)

barrierexamples_files_nodist = \
	doc/examples/barrier/Makefile \
	$(END)

barrierexamplesdir = $(docdir)/examples/barrier
dist_barrierexamples_DATA = $(barrierexamples_files)
nodist_barrierexamples_DATA = $(barrierexamples_files_nodist)

### Named Barrier ###
namedbarrierexamples_files = \
	doc/examples/named_barrier/README.md \
	doc/examples/named_barrier/run.sh \
	doc/examples/named_barrier/test_first.c \
	doc/examples/named_barrier/test_second.c \
	$(END)

namedbarrierexamples_files_nodist = \
	doc/examples/named_barrier/Makefile \
	$(END)

namedbarrierexamplesdir = $(docdir)/examples/named_barrier
dist_namedbarrierexamples_DATA = $(namedbarrierexamples_files)
nodist_namedbarrierexamples_DATA = $(namedbarrierexamples_files_nodist)

### CMAKE project ###
cmakeexamples_files = \
	doc/examples/cmake_project/app.c \
	doc/examples/cmake_project/app.f90 \
	doc/examples/cmake_project/CMakeLists.txt \
	doc/examples/cmake_project/README.md \
	$(END)

cmakeexamplesdir = $(docdir)/examples/cmake_project
dist_cmakeexamples_DATA = $(cmakeexamples_files)

### DROM ###
dromexamples_files = \
	doc/examples/drom/drom_01.c \
	doc/examples/drom/README \
	$(END)

dromexamples_files_nodist = \
	doc/examples/drom/Makefile \
	$(END)

dromexamplesdir = $(docdir)/examples/DROM
dist_dromexamples_DATA = $(dromexamples_files)
nodist_dromexamples_DATA = $(dromexamples_files_nodist)

### LeWI Custom RT ###
lewicustomrtexamples_files = \
	doc/examples/lewi_custom_rt/app.c \
	doc/examples/lewi_custom_rt/custom_rt.c \
	doc/examples/lewi_custom_rt/extrae.xml \
	doc/examples/lewi_custom_rt/mpi_calls_and_num_threads.cfg \
	doc/examples/lewi_custom_rt/README \
	$(END)

lewicustomrtexamples_files_nodist = \
	doc/examples/lewi_custom_rt/Makefile \
	doc/examples/lewi_custom_rt/run.sh \
	$(END)

lewicustomrtexamplesdir = $(docdir)/examples/lewi_custom_rt
dist_lewicustomrtexamples_DATA = $(lewicustomrtexamples_files)
nodist_lewicustomrtexamples_DATA = $(lewicustomrtexamples_files_nodist)

### LeWI Mask consumer ###
lewimaskconsumerexamples_files = \
	doc/examples/lewi_mask_consumer/app.c \
	doc/examples/lewi_mask_consumer/app_consumer.c \
	doc/examples/lewi_mask_consumer/README \
	$(END)

lewimaskconsumerexamples_files_nodist = \
	doc/examples/lewi_mask_consumer/Makefile \
	doc/examples/lewi_mask_consumer/run.sh \
	$(END)

lewimaskconsumerexamplesdir = $(docdir)/examples/lewi_mask_consumer
dist_lewimaskconsumerexamples_DATA = $(lewimaskconsumerexamples_files)
nodist_lewimaskconsumerexamples_DATA = $(lewimaskconsumerexamples_files_nodist)

### MPI+OMP ###
mpiompexamples_files = \
	doc/examples/mpi+omp/README \
	doc/examples/mpi+omp/mpi_omp_pils.c \
	doc/examples/mpi+omp/extrae.xml \
	$(END)

mpiompexamples_files_nodist = \
	doc/examples/mpi+omp/Makefile \
	doc/examples/mpi+omp/run.sh \
	$(END)

mpiompexamplesdir = $(docdir)/examples/MPI+OMP
dist_mpiompexamples_DATA = $(mpiompexamples_files)
nodist_mpiompexamples_DATA = $(mpiompexamples_files_nodist)

### MPI+OMP (OMPT)  ###
mpiompomptexamples_files = \
	doc/examples/mpi+omp_ompt/README \
	doc/examples/mpi+omp_ompt/mpi_omp_pils.c \
	doc/examples/mpi+omp_ompt/extrae.xml \
	$(END)

mpiompomptexamples_files_nodist = \
	doc/examples/mpi+omp_ompt/Makefile \
	doc/examples/mpi+omp_ompt/run.sh \
	$(END)

mpiompomptexamplesdir = $(docdir)/examples/MPI+OMP_OMPT
dist_mpiompomptexamples_DATA = $(mpiompomptexamples_files)
nodist_mpiompomptexamples_DATA = $(mpiompomptexamples_files_nodist)

### MPI+OMP (ROLE-SHIFT) ###
roleshiftexamples_files = \
	doc/examples/mpi+omp_roleshift/README \
	doc/examples/mpi+omp_roleshift/mpi_omp_pils.c \
	doc/examples/mpi+omp_roleshift/extrae.xml \
	$(END)

roleshiftexamples_files_nodist = \
	doc/examples/mpi+omp_roleshift/Makefile \
	doc/examples/mpi+omp_roleshift/run.sh \
	$(END)

roleshiftexamplesdir = $(docdir)/examples/MPI+OMP_roleshift
dist_roleshiftexamples_DATA = $(roleshiftexamples_files)
nodist_roleshiftexamples_DATA = $(roleshiftexamples_files_nodist)

### MPI+OmpSs ###
mpiompssexamples_files = \
	doc/examples/mpi+ompss/README \
	doc/examples/mpi+ompss/Makefile \
	doc/examples/mpi+ompss/mpi_ompss_pils.c \
	doc/examples/mpi+ompss/run.sh \
	doc/examples/mpi+ompss/extrae.xml \
	$(END)

mpiompssexamplesdir = $(docdir)/examples/MPI+OmpSs
dist_mpiompssexamples_DATA = $(mpiompssexamples_files)

### OMPT ###
omptexamples_files = \
	doc/examples/ompt/app.c \
	doc/examples/ompt/run.sh \
	doc/examples/ompt/README \
	$(END)

omptexamples_files_nodist = \
	doc/examples/ompt/Makefile \
	$(END)

omptexamplesdir = $(docdir)/examples/OMPT
dist_omptexamples_DATA = $(omptexamples_files)
nodist_omptexamples_DATA = $(omptexamples_files_nodist)

### statistics ###
statsexamples_files = \
	doc/examples/statistics/README \
	doc/examples/statistics/get_cpu_usage.c \
	doc/examples/statistics/get_pid_list.c \
	doc/examples/statistics/mpi_ompss_pils.c \
	doc/examples/statistics/run.sh \
	$(END)

statsexamples_files_nodist = \
	doc/examples/statistics/Makefile \
	$(END)

statsexamplesdir = $(docdir)/examples/statistics
dist_statsexamples_DATA = $(statsexamples_files)
nodist_statsexamples_DATA = $(statsexamples_files_nodist)

### talp ###
talpexamples_files = \
	doc/examples/talp/README \
	doc/examples/talp/talp_01.c \
	doc/examples/talp/get_times.c \
	$(END)

talpexamples_files_nodist = \
	doc/examples/talp/run.sh \
	doc/examples/talp/Makefile \
	$(END)

talpexamplesdir = $(docdir)/examples/TALP
dist_talpexamples_DATA = $(talpexamples_files)
nodist_talpexamples_DATA = $(talpexamples_files_nodist)

### Monitoring Regions ###
regionsexamples_files = \
	doc/examples/monitoring_regions/README \
	doc/examples/monitoring_regions/mpi_pils.c \
	$(END)

regionsexamples_files_nodist = \
	doc/examples/monitoring_regions/run.sh \
	doc/examples/monitoring_regions/Makefile \
	$(END)

regionsexamplesdir = $(docdir)/examples/monitoring_regions
dist_regionsexamples_DATA = $(regionsexamples_files)
nodist_regionsexamples_DATA = $(regionsexamples_files_nodist)

### Python ###
pythonexamples_files = \
    doc/examples/python/README \
    doc/examples/python/drom_01.py \
    doc/examples/python/talp_01.py \
    $(END)

pythonexamples_files_nodist = \
    doc/examples/python/run_drom_01.sh \
    doc/examples/python/run_talp_01.sh \
    $(END)

pythonexamplesdir = $(docdir)/examples/Python
dist_pythonexamples_DATA = $(pythonexamples_files)
nodist_pythonexamples_DATA = $(pythonexamples_files_nodist)


#********************************************************************************
# User scripts
#********************************************************************************
userscripts_files = \
	doc/scripts/lewi_ompss.sh \
	$(END)

userscripts_files_nodist = \
	doc/scripts/lewi_omp.sh \
	doc/scripts/lewi_omp_trace.sh \
	doc/scripts/lewi_ompss_trace.sh \
	doc/scripts/talp.sh \
	$(END)

userscriptsdir = $(docdir)/scripts
dist_userscripts_DATA = $(userscripts_files)
nodist_userscripts_DATA = $(userscripts_files_nodist)

#********************************************************************************
# User Guide
#********************************************************************************
sphinx_files = \
	doc/user_guide/source/conf.py \
	doc/user_guide/source/dlb_version.py \
	doc/user_guide/source/advance_usage.rst \
	doc/user_guide/source/api.rst \
	doc/user_guide/source/contents.rst \
	doc/user_guide/source/faq.rst \
	doc/user_guide/source/installation.rst \
	doc/user_guide/source/how_to_run.rst \
	doc/user_guide/source/index.rst \
	doc/user_guide/source/overview.rst \
	doc/user_guide/source/technical_requirements.rst \
	doc/user_guide/source/images/dlb_logo.png \
	doc/user_guide/source/images/dlb_logo_white.png \
	doc/user_guide/source/images/dlb_states.png \
	doc/user_guide/source/images/dlb_icon.png \
	doc/user_guide/source/images/dlb_icon.ico \
	doc/user_guide/source/images/drom.png \
	doc/user_guide/source/images/hpc_app.png \
	doc/user_guide/source/images/LeWI.png \
	doc/user_guide/source/images/talp.png \
	doc/user_guide/source/_static/custom.css \
	doc/user_guide/Makefile

EXTRA_DIST += $(sphinx_files)

# Generated reST files from man pages
sphinx_manpages_files = \
	doc/user_guide/source/dlb.rst \
	doc/user_guide/source/dlb_mpi.rst \
	doc/user_guide/source/dlb_run.rst \
	doc/user_guide/source/dlb_shm.rst \
	doc/user_guide/source/dlb_taskset.rst \
	doc/user_guide/source/dlb.h.rst \
	doc/user_guide/source/dlb_drom.h.rst \
	doc/user_guide/source/dlb_errors.h.rst \
	doc/user_guide/source/dlb_sp.h.rst \
	doc/user_guide/source/dlb_talp.h.rst \
	doc/user_guide/source/dlb_types.h.rst \
	$(END)

CLEANFILES += $(sphinx_manpages_files)

if HAVE_SPHINX
SPHINXBUILD = sphinx-build
SPHINX_SRC_DIR = doc/user_guide/source/

if SPHINX_HAS_MANPAGES
PANDOC = pandoc
PANDOC_FLAGS = --from=man --to=rst --shift-heading-level-by=3

doc/user_guide/source/dlb.rst: $(man1_builddir)/dlb.1
	$(PANDOC_verbose)$(PANDOC) --title-prefix='dlb' $(PANDOC_FLAGS) -o $@ $<

doc/user_guide/source/dlb_mpi.rst: $(man1_builddir)/dlb_mpi.1
	$(PANDOC_verbose)$(PANDOC) --title-prefix='dlb_mpi' $(PANDOC_FLAGS) -o $@ $<

doc/user_guide/source/dlb_run.rst: $(man1_builddir)/dlb_run.1
	$(PANDOC_verbose)$(PANDOC) --title-prefix='dlb_run' $(PANDOC_FLAGS) -o $@ $<

doc/user_guide/source/dlb_shm.rst: $(man1_builddir)/dlb_shm.1
	$(PANDOC_verbose)$(PANDOC) --title-prefix='dlb_shm' $(PANDOC_FLAGS) -o $@ $<

doc/user_guide/source/dlb_taskset.rst: $(man1_builddir)/dlb_taskset.1
	$(PANDOC_verbose)$(PANDOC) --title-prefix='dlb_taskset' $(PANDOC_FLAGS) -o $@ $<

doc/user_guide/source/dlb.h.rst: $(man3_builddir)/dlb.h.3
	$(PANDOC_verbose)$(PANDOC) --title-prefix='dlb.h' $(PANDOC_FLAGS) -o $@ $<

doc/user_guide/source/dlb_drom.h.rst: $(man3_builddir)/dlb_drom.h.3
	$(PANDOC_verbose)$(PANDOC) --title-prefix='dlb_drom.h' $(PANDOC_FLAGS) -o $@ $<

doc/user_guide/source/dlb_errors.h.rst: $(man3_builddir)/dlb_errors.h.3
	$(PANDOC_verbose)$(PANDOC) --title-prefix='dlb_error.h' $(PANDOC_FLAGS) -o $@ $<

doc/user_guide/source/dlb_sp.h.rst: $(man3_builddir)/dlb_sp.h.3
	$(PANDOC_verbose)$(PANDOC) --title-prefix='dlb_sp.h' $(PANDOC_FLAGS) -o $@ $<

doc/user_guide/source/dlb_talp.h.rst: $(man3_builddir)/dlb_talp.h.3
	$(PANDOC_verbose)$(PANDOC) --title-prefix='dlb_talp.h' $(PANDOC_FLAGS) -o $@ $<

doc/user_guide/source/dlb_types.h.rst: $(man3_builddir)/dlb_types.h.3
	$(PANDOC_verbose)$(PANDOC) --title-prefix='dlb_types.h' $(PANDOC_FLAGS) -o $@ $<

else
$(sphinx_manpages_files) : % :
	@touch $@
endif

doc: html pdf

doc-check: doc-linkcheck

sphinx-manpages: $(sphinx_manpages_files)

doc-linkcheck: $(sphinx_manpages_files)
	$(SPHINXBUILD) -b linkcheck $(SPHINX_SRC_DIR) doc/user_guide/linkcheck
	@echo
	@echo "Linkcheck finished. The linkcheck logs are in doc/user_guide/linkcheck"

html-local: $(sphinx_manpages_files)
	$(SPHINXBUILD) -b html $(SPHINX_SRC_DIR) doc/user_guide/html
	@echo
	@echo "Build finished. The HTML pages are in doc/user_guide/html"

install-html-local: html-local
	$(mkdir_p) $(docdir)
	cp -R doc/user_guide/html $(docdir)

pdf-local: $(sphinx_manpages_files)
	$(SPHINXBUILD) -b latex $(SPHINX_SRC_DIR) doc/user_guide/pdf
	@echo "Running LaTeX files through pdflatex..."
	$(MAKE) -C doc/user_guide/pdf all-pdf
	@echo "pdflatex finished; the PDF files are in doc/user_guide/pdf"

install-pdf-local: pdf-local
	$(mkdir_p) $(docdir)
	cp doc/user_guide/pdf/DLBUserGuide.pdf $(docdir)
else
nodoc:
	@echo "  SPHINX (http://sphinx-doc.org/) was not detected at configure time."
	@echo "  PDF and HTML generation is disabled"
doc: nodoc
html-local: nodoc
install-html-local: nodoc
pdf-local: nodoc
install-pdf-local: nodoc
doc-linkcheck: nodoc
doc-check: nodoc
sphinx-manpages: nodoc
endif

#********************************************************************************
# Doxygen
#********************************************************************************
if HAVE_DOXYGEN
DOXYGEN = doxygen
DOXYFILE = $(builddir)/doc/doxygen/Doxyfile

doxygen:
	$(DOXYGEN) $(DOXYFILE)
else
doxygen:
	@echo "  doxygen (hhtp://www.doxygen.org) was not detected at configure time."
endif

#********************************************************************************
# Man pages
#********************************************************************************
if HAVE_DOXYGEN
DOXYFILE_MAN1 = $(builddir)/doc/doxygen/Doxyfile_man1
DOXYFILE_MAN3 = $(builddir)/doc/doxygen/Doxyfile_man3
man1_builddir = $(builddir)/doc/doxygen/man/man1
man3_builddir = $(builddir)/doc/doxygen/man/man3

dist_man_MANS = \
	$(man1_builddir)/dlb.1 \
	$(man1_builddir)/dlb_mpi.1 \
	$(man1_builddir)/dlb_run.1 \
	$(man1_builddir)/dlb_shm.1 \
	$(man1_builddir)/dlb_taskset.1 \
	$(man3_builddir)/dlb.h.3 \
	$(man3_builddir)/dlb_drom.h.3 \
	$(man3_builddir)/dlb_talp.h.3 \
	$(man3_builddir)/dlb_sp.h.3 \
	$(man3_builddir)/dlb_stats.h.3 \
	$(man3_builddir)/dlb_types.h.3 \
	$(man3_builddir)/dlb_errors.h.3 \
	$(END)

bin_sources_with_man = \
	src/cli/dlb.c \
	src/cli/dlb_mpi.c \
	src/cli/dlb_run.c \
	src/cli/dlb_shm.c \
	src/cli/dlb_taskset.c

$(man1_builddir)/doxy.stamp: $(bin_sources_with_man)
	@$(MKDIR_P) $(man1_builddir)
	$(DOXYMAN1_verbose)$(DOXYGEN) $(DOXYFILE_MAN1)
	@touch $(man1_builddir)/doxy.stamp

$(man3_builddir)/doxy.stamp: $(dlb_c_headers)
	@$(MKDIR_P) $(man3_builddir)
	$(DOXYMAN3_verbose)$(DOXYGEN) $(DOXYFILE_MAN3)
	@touch $(man3_builddir)/doxy.stamp

$(man1_builddir)/dlb.1: $(man1_builddir)/doxy.stamp
$(man1_builddir)/dlb_mpi.1: $(man1_builddir)/doxy.stamp
$(man1_builddir)/dlb_run.1: $(man1_builddir)/doxy.stamp
$(man1_builddir)/dlb_shm.1: $(man1_builddir)/doxy.stamp
$(man1_builddir)/dlb_taskset.1: $(man1_builddir)/doxy.stamp
$(man3_builddir)/dlb.h.3: $(man3_builddir)/doxy.stamp
$(man3_builddir)/dlb_drom.h.3: $(man3_builddir)/doxy.stamp
$(man3_builddir)/dlb_talp.h.3: $(man3_builddir)/doxy.stamp
$(man3_builddir)/dlb_sp.h.3: $(man3_builddir)/doxy.stamp
$(man3_builddir)/dlb_stats.h.3: $(man3_builddir)/doxy.stamp
$(man3_builddir)/dlb_types.h.3: $(man3_builddir)/doxy.stamp
$(man3_builddir)/dlb_errors.h.3: $(man3_builddir)/doxy.stamp

CLEANFILES += $(man1_builddir)/doxy.stamp
CLEANFILES += $(man3_builddir)/doxy.stamp
endif

#********************************************************************************
# Clean doc
#********************************************************************************
clean-doc:
	rm -rf doc/user_guide/build doc/user_guide/html doc/user_guide/pdf
	rm -rf doc/doxygen/html doc/doxygen/man

#################################################################################
### scripts                                                                   ###
#################################################################################
python_PYTHON =
nodist_python_PYTHON =

if ENABLE_VIEWER_SCRIPTS
python_PYTHON += scripts/viewer/dlb_wrapper.py \
		scripts/viewer/progressmeter.py

nodist_python_PYTHON += scripts/viewer/dlb_viewer.py

nodist_bin_SCRIPTS = scripts/viewer/dlb_cpu_usage
endif

if HAVE_PYTHON36
python_PYTHON += src/apis/python_bindings/dlb_mpi.py
nodist_python_PYTHON += src/apis/python_bindings/dlb.py
endif

DEBIAN_EXTRA = scripts/debian/compat \
	       scripts/debian/source/format \
	       scripts/debian/rules \
	       scripts/debian/control \
	       $(END)

LIT_EXTRA = scripts/lit/PKG-INFO \
	    scripts/lit/README.txt \
	    scripts/lit/lit.py \
	    scripts/lit/lit/BooleanExpression.py \
	    scripts/lit/lit/LitConfig.py \
	    scripts/lit/lit/LitTestCase.py \
	    scripts/lit/lit/ProgressBar.py \
	    scripts/lit/lit/ShCommands.py \
	    scripts/lit/lit/ShUtil.py \
	    scripts/lit/lit/Test.py \
	    scripts/lit/lit/TestRunner.py \
	    scripts/lit/lit/TestingConfig.py \
	    scripts/lit/lit/__init__.py \
	    scripts/lit/lit/discovery.py \
	    scripts/lit/lit/main.py \
	    scripts/lit/lit/run.py \
	    scripts/lit/lit/util.py \
	    scripts/lit/lit/builtin_commands/__init__.py \
	    scripts/lit/lit/builtin_commands/cat.py \
	    scripts/lit/lit/formats/__init__.py \
	    scripts/lit/lit/formats/base.py \
	    scripts/lit/lit/formats/googletest.py \
	    scripts/lit/lit/formats/shtest.py \
	    scripts/lit/lit/llvm/__init__.py \
	    scripts/lit/lit/llvm/config.py \
	    scripts/lit/lit/llvm/subst.py
	    $(END)

EXTRA_DIST += \
	scripts/bets \
	scripts/dlb.spec \
	scripts/gen_fortran_talp_test.py \
	scripts/git-version-gen \
	scripts/meson-dist-gen.sh \
	scripts/parse_version.py \
	scripts/viewer/dlb_cpu_usage.in \
	scripts/viewer/dlb_viewer.py.in \
	$(DEBIAN_EXTRA) \
	$(LIT_EXTRA) \
	$(END)

CLEANFILES    += scripts/viewer/dlb_viewer.py
scripts/viewer/dlb_viewer.py: $(top_srcdir)/scripts/viewer/dlb_viewer.py.in
	$(GEN_verbose)$(MKDIR_P) scripts/viewer; \
	rm -f $@; \
	sed -e's,@PREFIX\@,"$(prefix)",g' $^ > $@

CLEANFILES    += scripts/viewer/dlb_cpu_usage
scripts/viewer/dlb_cpu_usage: $(top_srcdir)/scripts/viewer/dlb_cpu_usage.in
	$(GEN_verbose)$(MKDIR_P) scripts/viewer; \
	rm -f $@; \
	sed -e's,@PYTHONDIR\@,"$(pythondir)",g' $^ > $@

rpm: dist-gzip
	@echo "Generating RPM structure"
	cd scripts; \
	$(MKDIR_P) SOURCES BUILD RPMS SPECS SRPMS; \
	cp ../$(distdir).tar.gz SOURCES; \
	THREADS=$$(getconf _NPROCESSORS_ONLN); THREADS=$${THREADS:-1};\
	rpmbuild -v -bb --clean $(abs_top_srcdir)/scripts/dlb.spec --define '_topdir $$(pwd)' \
		--define 'version $(VERSION)'\
		--define 'release $(shell date +%Y%m%d)'\
		--define "threads $${THREADS}"\
		--define 'configure_options CFLAGS=-D_FORTIFY_SOURCE=0'

clean-rpm:
	cd scripts; \
	rm -rf BUILDROOT SOURCES BUILD RPMS SPECS SRPMS

deb: dist-gzip
	cd scripts; \
	cp ../$(distdir).tar.gz $(PACKAGE_TARNAME)_$(VERSION).orig.tar.gz; \
	tar -xf $(PACKAGE_TARNAME)_$(VERSION).orig.tar.gz; \
	rm -rf upstream_dir; \
	mv $(PACKAGE_TARNAME)-$(VERSION) upstream_dir; \
	cp -rf $(abs_top_srcdir)/scripts/debian upstream_dir/; \
	cp -rf upstream_dir/COPYING upstream_dir/debian/copyright; \
	rm -f upstream_dir/debian/changelog; \
	if test ! -d $(abs_top_srcdir)/.git; \
	then dch --create -c upstream_dir/debian/changelog --empty --package $(PACKAGE_TARNAME) -v "$(VERSION)-$(shell date +%Y%m%d)$(DEB_RELEASE)"; \
	else git --git-dir="$(abs_top_srcdir)/.git" --work-tree="$(abs_top_srcdir)/.git" log -1 --pretty=format:"$(PACKAGE_TARNAME) ($(VERSION)-$(shell date +%Y%m%d)$(DEB_RELEASE)) unstable; urgency=low%x0A%x0A  * %h %s%x0A%x0A -- %an <%ae>  %aD" > upstream_dir/debian/changelog; \
	fi; \
	THREADS=$$(getconf _NPROCESSORS_ONLN); THREADS=$${THREADS:-1}; \
	cd upstream_dir; DEB_BUILD_OPTIONS="nocheck parallel=$${THREADS}" debuild -us -uc; \
	rm -rf upstream_dir

clean-deb:
	cd scripts; \
	rm -rf $(PACKAGE_TARNAME)_$(VERSION).orig.tar.gz $(PACKAGE_TARNAME)_$(VERSION)*.debian.tar.gz \
		$(PACKAGE_TARNAME)_$(VERSION)*.dsc $(PACKAGE_TARNAME)_$(DEB_RELEASE)*.build \
		$(PACKAGE_TARNAME)_$(DEB_RELEASE)*.changes *.deb


#################################################################################
### tests                                                                     ###
#################################################################################
EXTRA_DIST += src/talp/talp_check_layout.c \
	      tests/abi \
	      tests/unit \
	      tests/functional \
	      tests/stubs \
	      tests/gens/config.py \
	      tests/lit.site.cfg \
	      tests/litsupport/__init__.py \
	      tests/litsupport/bets.py \
	      tests/litsupport/mixed.py \
	      tests/litsupport/unittest.py \
	      $(END)
CLEANFILES += tests/test.log tests/test.log.xml

if ENABLE_COVERAGE
COVERAGE_DIR = tests/coverage
coverage: check-recursive
	$(mkdir_p) $(COVERAGE_DIR)
	gcovr . --root $(top_srcdir) \
		--exclude '.*/gtree.c'  \
		--exclude '.*/ompt-multiplex.h' \
		--html --html-details -o $(COVERAGE_DIR)/index.html

clean-coverage:
	find $(abs_top_builddir) -name '*.gcno' -or -name '*.gcda' -delete
	rm -rf $(COVERAGE_DIR)
else
coverage:
	@echo "coverage is not configured."
clean-coverage:
endif


#################################################################################
### other files                                                               ###
#################################################################################
EXTRA_DIST += meson.build \
	      meson_options.txt \
	      src/apis/meson.build \
	      src/apis/python_bindings/meson.build \
	      tests/meson.build \
	      $(END)

#################################################################################
### Hooks                                                                     ###
#################################################################################

clean-local: clean-rpm clean-deb clean-doc clean-coverage

install-data-local:
	cmake_dest_dir="$(DESTDIR)$(DLB_CMAKE_FILES_INSTALL_DIR)"; \
	$(MKDIR_P) "$$cmake_dest_dir"; \
	$(INSTALL_DATA) $(CMAKE_CONFIG_FILE) "$$cmake_dest_dir"; \
	$(INSTALL_DATA) $(CMAKE_VERSION_GEN_FILE) "$$cmake_dest_dir";

uninstall-local:
	for file in $(DESTDIR)$(DLB_CMAKE_INSTALLED_FILES); do \
		rm -f "$(DESTDIR)$$file"; \
	done
	if test -d $(DESTDIR)$(DLB_CMAKE_FILES_INSTALL_DIR); \
		then rmdir $(DESTDIR)$(DLB_CMAKE_FILES_INSTALL_DIR); \
	fi
	if test -d $(DESTDIR)$(CMAKE_FILES_INSTALL_DIR); \
		then rmdir $(DESTDIR)$(CMAKE_FILES_INSTALL_DIR); \
	fi

install-data-hook:
	chmod +x $(DESTDIR)$(barrierexamplesdir)/run.sh
	chmod +x $(DESTDIR)$(lewicustomrtexamplesdir)/run.sh
	chmod +x $(DESTDIR)$(lewimaskconsumerexamplesdir)/run.sh
	chmod +x $(DESTDIR)$(mpiompexamplesdir)/run.sh
	chmod +x $(DESTDIR)$(mpiompomptexamplesdir)/run.sh
	chmod +x $(DESTDIR)$(mpiompssexamplesdir)/run.sh
	chmod +x $(DESTDIR)$(namedbarrierexamplesdir)/run.sh
	chmod +x $(DESTDIR)$(omptexamplesdir)/run.sh
	chmod +x $(DESTDIR)$(roleshiftexamplesdir)/run.sh
	chmod +x $(DESTDIR)$(statsexamplesdir)/run.sh
	chmod +x $(DESTDIR)$(regionsexamplesdir)/run.sh
	chmod +x $(DESTDIR)$(pythonexamplesdir)/run_drom_01.sh
	chmod +x $(DESTDIR)$(pythonexamplesdir)/run_talp_01.sh
	chmod +x $(DESTDIR)$(userscriptsdir)/lewi_omp.sh
	chmod +x $(DESTDIR)$(userscriptsdir)/lewi_omp_trace.sh
	chmod +x $(DESTDIR)$(userscriptsdir)/lewi_ompss.sh
	chmod +x $(DESTDIR)$(userscriptsdir)/lewi_ompss_trace.sh
	chmod +x $(DESTDIR)$(userscriptsdir)/talp.sh

dist-hook:
	if [ -x "$(GIT)" ]; \
	then \
	    "$(GIT)" --git-dir=$(top_srcdir)/.git log --pretty=format:"[%h] %cd : %s (%an)" --date=short \
	        > $(distdir)/ChangeLog; \
	    echo $(DLB_GIT_BRANCH) > $(distdir)/.tarball-git-branch; \
	    echo $(VERSION) > $(distdir)/.tarball-version; \
	else \
	    if [ -e $(top_srcdir)/.tarball-git-branch ]; \
	    then \
	        cp $(top_srcdir)/.tarball-git-branch $(distdir)/.tarball-git-branch; \
	    fi; \
	    if [ -e $(top_srcdir)/.tarball-version ]; \
	    then \
	        cp $(top_srcdir)/.tarball-version $(distdir)/.tarball-version; \
	    fi; \
	fi
