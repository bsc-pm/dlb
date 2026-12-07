project('dlb', 'c', 'fortran',
  version : run_command('scripts/git-version-gen', '.tarball-version',
    check : true).stdout().strip(),
  license: ' LGPL-3.0-or-later',
  meson_version : '>= 1.1.0',
  default_options : [
  ]
)

cc = meson.get_compiler('c')
fc = meson.get_compiler('fortran')


### Dependencies

m_dep = cc.find_library('m', required : true)
rt_dep = cc.find_library('rt', required : true)
dl_dep = cc.find_library('dl', required : true)
thread_dep = dependency('threads')
hwloc_dep = dependency('hwloc', required : get_option('hwloc'))
common_deps = [m_dep, rt_dep, dl_dep, thread_dep, hwloc_dep]
omp_dep = dependency('openmp', language : 'c', required : false)
mpi_dep = dependency('mpi', language : 'c', required : get_option('mpi'))
mpif_dep = dependency('mpi', language : 'fortran', required : get_option('mpi'))
cuda_dep = dependency('cuda', modules: ['cupti'], required : get_option('cuda'))
papi_dep = dependency('papi', required : get_option('papi'))

# NVTX is header-only, look for it in the system or in the CUDA installation
nvtx_dep = dependency('', required : false)
if not get_option('nvtx').disabled()
  if cc.has_header('nvtx3/nvToolsExt.h')
    nvtx_dep = declare_dependency()
  elif cuda_dep.found() and cc.has_header('nvtx3/nvToolsExt.h',
      dependencies : cuda_dep.partial_dependency(compile_args : true))
    nvtx_dep = cuda_dep.partial_dependency(compile_args : true)
  elif get_option('nvtx').enabled()
    error('Cannot find NVTX headers (nvtx3/nvToolsExt.h)')
  endif
endif
common_deps += nvtx_dep

### CFLAGS

add_project_arguments('-DHAVE_CONFIG_H', language : 'c')
add_project_arguments('-D_GNU_SOURCE', language : 'c')
if hwloc_dep.found()
  add_project_arguments('-DHWLOC_LIB', language : 'c')
endif

instr_cpp_flags = '-DINSTRUMENTATION_VERSION'

if get_option('buildtype') == 'debug'
  # C arguments
  extra_cc_arguments = [
    # '-Wall',  # default warning_level is already 1
    '-Werror',
    '-Wshadow',
    '-Wno-error=shadow',
    '-Wno-unused-result',
    '-Wformat-security',
    '-Wsign-compare',
    '-Wimplicit-fallthrough',
    '-Wvla',
  ]

  foreach arg : extra_cc_arguments
    if cc.has_argument(arg)
      add_project_arguments(arg, language : 'c')
    endif
  endforeach

  add_project_arguments('-DDEBUG_VERSION', language : 'c')

  # Fortran arguments
  extra_fc_arguments = [
    '-Wno-c-binding-type',
  ]

  foreach arg : extra_fc_arguments
    if fc.has_argument(arg)
      add_project_arguments(arg, language : 'fortran')
    endif
  endforeach
endif


#################################################################################
### Headers                                                                   ###
#################################################################################

# dlb.h generation needs dlb_version_hexa
prog_python = import('python').find_installation('python')
dlb_version = meson.project_version()
dlb_version_hexa = run_command(
  prog_python, 'scripts/parse_version.py', 'hexa', dlb_version,
  check : true).stdout()

subdir('src/apis')

#################################################################################
### Python bindings                                                           ###
#################################################################################

subdir('src/apis/python_bindings/')

#################################################################################
### DLB libraries                                                             ###
#################################################################################

common_includes = [ include_directories('src'), include_directories('src/apis') ]

common_srcs = [
  'src/bindings/fortran/wrappers.f90',
  'src/support/array_template.h',
  'src/support/atomic.h',
  'src/support/dlb_common.h',
  'src/support/env.c',
  'src/support/env.h',
  'src/support/error.c',
  'src/support/error.h',
  'src/support/gpu_mask_utils.h',
  'src/support/gslist.c',
  'src/support/gslist.h',
  'src/support/gtree.c',
  'src/support/gtree.h',
  'src/support/gtypes.h',
  'src/support/mask_utils.c',
  'src/support/mask_utils.h',
  'src/support/mod_string.f90',
  'src/support/mytime.c',
  'src/support/mytime.h',
  'src/support/options.c',
  'src/support/options.h',
  'src/support/queue_template.h',
  'src/support/queues.c',
  'src/support/queues.h',
  'src/support/small_array.h',
  'src/support/small_array_template.h',
  'src/support/types.c',
  'src/support/types.h',
  'src/talp/backend.h',
  'src/talp/backend_manager.c',
  'src/talp/backend_manager.h',
  'src/talp/talp_energy.c',
  'src/talp/talp_energy.h',
  'src/talp/talp_gpu.c',
  'src/talp/talp_gpu.h',
  'src/talp/talp_hwc.c',
  'src/talp/talp_hwc.h',
  'src/talp/talp_openmp.c',
  'src/talp/talp_openmp.h',
  'src/talp/talp_output.c',
  'src/talp/talp_output.h',
  'src/talp/talp_types.h',
  'src/mngo/mngo_talp.c',
  'src/mngo/mngo_talp.h',
  'src/mngo/mngo_drom.c',
  'src/mngo/mngo_drom.h',
  'src/mngo/mngo_regions.c',
  'src/mngo/mngo_regions.h',
  'src/mngo/mngo_resources.c',
  'src/mngo/mngo_resources.h',
  'src/mngo/mngo_balancer.c',
  'src/mngo/mngo_balancer.h',
  'src/mngo/mngo_metrics.c',
  'src/mngo/mngo_metrics.h',
  'src/LB_comm/shmem.c',
  'src/LB_comm/shmem.h',
  'src/LB_comm/shmem_async.c',
  'src/LB_comm/shmem_async.h',
  'src/LB_comm/shmem_barrier.c',
  'src/LB_comm/shmem_barrier.h',
  'src/LB_comm/shmem_talp.c',
  'src/LB_comm/shmem_talp.h',
  'src/LB_core/lb_funcs.c',
  'src/LB_core/lb_funcs.h',
  'src/LB_core/spd.c',
  'src/LB_core/spd.h',
  'src/LB_core/thread_ctx.c',
  'src/LB_core/thread_ctx.h',
  'src/LB_numThreads/omp-tools.h',
  'src/LB_numThreads/ompt-multiplex.h',
  'src/apis/DLB_interface.c',
  'src/apis/DLB_interface_drom.c',
  'src/apis/DLB_interface_sp.c',
  'src/apis/DLB_interface_stats.c',
  'src/apis/DLB_interface_mngo.c',
]

if nvtx_dep.found()
  common_srcs += 'src/talp/nvtx.c'
endif

# Convenience library to speed up compilation
libdlb_common = static_library(
  'dlb_common', common_srcs,
  include_directories : common_includes,
  dependencies : nvtx_dep,
  gnu_symbol_visibility : 'hidden',
  install : false,
)

sources = [
  'src/apis/DLB_interface_talp.c',
  'src/support/debug.c',
  'src/support/debug.h',
  'src/support/tracing.c',
  'src/support/tracing.h',
  'src/talp/perf_metrics.c',
  'src/talp/perf_metrics.h',
  'src/talp/regions.c',
  'src/talp/regions.h',
  'src/talp/sample.c',
  'src/talp/sample.h',
  'src/talp/talp.c',
  'src/talp/talp.h',
  'src/talp/talp_mpi.c',
  'src/talp/talp_mpi.h',
  'src/talp/talp_record.c',
  'src/talp/talp_record.h',
  'src/mngo/mngo.c',
  'src/mngo/mngo.h',
  'src/LB_numThreads/numThreads.c',
  'src/LB_numThreads/numThreads.h',
  'src/LB_numThreads/omptm_omp5.c',
  'src/LB_numThreads/omptm_omp5.h',
  'src/LB_numThreads/omptm_free_agents.c',
  'src/LB_numThreads/omptm_free_agents.h',
  'src/LB_numThreads/omptm_role_shift.c',
  'src/LB_numThreads/omptm_role_shift.h',
  'src/LB_numThreads/omptool.c',
  'src/LB_numThreads/omptool.h',
  'src/LB_comm/shmem_cpuinfo.c',
  'src/LB_comm/shmem_cpuinfo.h',
  'src/LB_comm/shmem_lewi_async.c',
  'src/LB_comm/shmem_lewi_async.h',
  'src/LB_comm/shmem_lewi_light.c',
  'src/LB_comm/shmem_lewi_light.h',
  'src/LB_comm/shmem_procinfo.c',
  'src/LB_comm/shmem_procinfo.h',
  'src/LB_comm/shmem_mngo.c',
  'src/LB_comm/shmem_mngo.h',
  'src/LB_policies/lewi.c',
  'src/LB_policies/lewi.h',
  'src/LB_policies/lewi_async.c',
  'src/LB_policies/lewi_async.h',
  'src/LB_policies/lewi_mask.c',
  'src/LB_policies/lewi_mask.h',
  'src/LB_core/DLB_kernel.c',
  'src/LB_core/DLB_kernel.h',
  'src/LB_core/fork_handler.c',
  'src/LB_core/fork_handler.h',
  'src/LB_core/node_barrier.c',
  'src/LB_core/node_barrier.h',
]

libdlb = library(
  'dlb', sources,
  include_directories : common_includes,
  link_whole: libdlb_common,
  dependencies : common_deps,
  gnu_symbol_visibility : 'hidden',
  install : true,
)

libdlb_instr = library(
  'dlb_instr', sources,
  include_directories : common_includes,
  c_args : instr_cpp_flags,
  link_whole: libdlb_common,
  dependencies : common_deps,
  gnu_symbol_visibility : 'hidden',
  install : true,
)

# Static library only used for testing
libdlb_test = static_library(
  'dlb_test', [common_srcs, sources, 'src/talp/talp_check_layout.c'],
  include_directories : common_includes,
  c_args: ['-DDLB_TEST_LIB'],
  dependencies : common_deps,
  install : false,
  build_by_default : false,
)


#################################################################################
### DLB MPI libraries                                                         ###
#################################################################################

if mpi_dep.found()
  mpi_cpp_flags = '-DMPI_LIB'
  mpi_f08_bindings = get_option('mpi_f08_bindings')

  ### Obtain MPI standard version ###
  check_mpi_version = '''
    #include <mpi.h>
    #include <stdio.h>
    int main(int argc, char *argv[])
    {
        printf("%d.%d", MPI_VERSION, MPI_SUBVERSION);
        return 0;
    }
  '''
  runresult = cc.run(check_mpi_version,
    dependencies : mpi_dep,
  )
  mpi_version = runresult.stdout()

  ### Obtain MPI library version ###
  check_mpi_library_version = '''
    #include <mpi.h>
    #include <stdio.h>
    #include <string.h>
    int main(int argc, char *argv[])
    {
        char version[MPI_MAX_LIBRARY_VERSION_STRING];
        int resultlen;
        MPI_Get_library_version(version, &resultlen);
        char *newline = strchr(version, '\n');
        if (newline) *newline = '\0';
        printf("%s", version);
        return 0;
    }
  '''
  runresult = cc.run(check_mpi_library_version,
    dependencies : mpi_dep,
  )
  mpi_library_version = runresult.stdout()

  # Define generator for regular MPI files
  prog_python = import('python').find_installation('python')
  gen_mpi_calls = generator(prog_python,
    output : '@BASENAME@',
    arguments : [
      '@SOURCE_DIR@/scripts/pygen.py',
      '--input-file', '@INPUT@',
      '--output-file', '@OUTPUT@',
      '--mpi-calls-bindings', '@SOURCE_DIR@/src/mpi/mpi_calls_bindings.json',
      '--mpi-calls-metadata', '@SOURCE_DIR@/src/mpi/mpi_calls_metadata.json',
      '--mpi-standard', mpi_version,
      '--library-version', mpi_library_version,
    ]
  )

  # Define generator for config_mpi.h, which needs the MPI Fortran wrapper
  # to find available MPI F08 symbols
  mpifc = find_program('mpifort', 'mpif90', required : true)
  gen_mpi_symbols = generator(prog_python,
    output : '@BASENAME@',
    arguments : [
      '@SOURCE_DIR@/scripts/pygen.py',
      '--input-file', '@INPUT@',
      '--output-file', '@OUTPUT@',
      '--mpi-calls-bindings', '@SOURCE_DIR@/src/mpi/mpi_calls_bindings.json',
      '--mpi-calls-metadata', '@SOURCE_DIR@/src/mpi/mpi_calls_metadata.json',
      '--mpi-standard', mpi_version,
      '--library-version', mpi_library_version,
      '--mpi-fortran-wrapper', mpifc.full_path(),
    ]
  )

  # mpi_sources will contain all common sources for libdlb_mpi and libdlb_mpi_instr
  mpi_sources = sources + [
    'src/mpi/mpi_comm.c',
    'src/mpi/mpi_comm.h',
    'src/mpi/mpi_core.c',
    'src/mpi/mpi_core.h',
  ]

  mpi_sources += gen_mpi_calls.process(
    'src/mpi/dlb_mpi_hooks_c.c.in',
    'src/mpi/dlb_mpi_hooks_c.h.in',
    'src/mpi/dlb_mpi_hooks_f.c.in',
    'src/mpi/dlb_mpi_hooks_f.h.in',
    'src/mpi/mpi_calls_coded.c.in',
    'src/mpi/mpi_calls_coded.h.in',
    preserve_path_from : '@0@/src'.format(meson.current_source_dir()),
  )

  if mpi_f08_bindings.enabled()
    mpi_sources += gen_mpi_calls.process(
      'src/mpi/dlb_mpi_hooks_cdesc.c.in',
      preserve_path_from : '@0@/src'.format(meson.current_source_dir()),
    )
  endif

  # mpi_wrappers_sources contains all wrappers to intercept MPI, so only for libdlb_mpi
  # (start with empty list to force GeneratedList -> array conversion)
  mpi_wrappers_sources = []
  mpi_wrappers_sources += gen_mpi_calls.process(
    'src/mpi/mpi_wrappers_c.c.in',
    'src/mpi/mpi_wrappers_f.c.in',
    preserve_path_from : '@0@/src'.format(meson.current_source_dir()),
  )

  if mpi_f08_bindings.enabled()
    mpi_wrappers_sources += [
      'src/mpi/mpi_wrappers_f08_init.F90',
      'src/mpi/mpi_wrappers_f08_comm_spawn.F90',
    ]

    mpi_wrappers_sources += gen_mpi_calls.process(
      'src/mpi/mpi_wrappers_f08.F90.in',
      'src/mpi/mpi_wrappers_f08ts.F90.in',
      preserve_path_from : '@0@/src'.format(meson.current_source_dir()),
    )

    mpi_wrappers_sources += gen_mpi_symbols.process(
      'src/mpi/config_mpi.h.in',
      preserve_path_from : '@0@/src'.format(meson.current_source_dir()),
    )
  endif


  libdlb_mpi = library(
    'dlb_mpi', mpi_sources + mpi_wrappers_sources,
    include_directories : common_includes,
    c_args : mpi_cpp_flags,
    fortran_args : mpi_cpp_flags,
    link_whole: libdlb_common,
    dependencies : [common_deps, mpi_dep, mpif_dep],
    gnu_symbol_visibility : 'hidden',
    install : true,
  )

  libdlb_mpi_instr = library(
    'dlb_mpi_instr', mpi_sources,
    include_directories : common_includes,
    c_args : [mpi_cpp_flags, instr_cpp_flags],
    fortran_args : [mpi_cpp_flags, instr_cpp_flags],
    link_whole: libdlb_common,
    dependencies : [common_deps, mpi_dep, mpif_dep],
    gnu_symbol_visibility : 'hidden',
    install : true,
  )
else
  mpi_library_version = ''
endif


#################################################################################
### DLB Plugin libraries                                                      ###
#################################################################################

#********************************************************************************
# CUPTI
#********************************************************************************

cupti_backend_sources = [
  'src/talp/backends/backend_utils.h',
  'src/talp/backends/cupti.c',
  'src/talp/backends/cupti_common.h',
  'src/talp/backends/cupti_range.c',
  'src/talp/backends/cupti_range.h',
  'src/talp/backends/dlb_openacc_abi.h',
  'src/talp/backends/gpu_record_utils.c',
  'src/talp/backends/gpu_record_utils.h',
  'src/talp/backends/openacc_hooks.c',
  'src/talp/backends/openacc_hooks.h',
]

if cuda_dep.found()
  libdlb_cupti = shared_module(
    'dlb_cupti', cupti_backend_sources,
    include_directories : common_includes,
    dependencies : cuda_dep,
    gnu_symbol_visibility : 'hidden',
    install : true,
  )
endif

cupti_stub_includes = include_directories('tests/stubs/cupti')

libcupti_stub = shared_library(
  'cupti_stub',
  'tests/stubs/cupti/cupti_stub.c',
  include_directories : cupti_stub_includes,
  build_by_default: false,
  install : false,
)

libdlb_cupti_test = shared_module(
  'dlb_cupti_test',
  cupti_backend_sources,
  include_directories : [ common_includes, cupti_stub_includes ],
  link_with : libcupti_stub,
  gnu_symbol_visibility : 'hidden',
  build_by_default: false,
  install : false,
)

#********************************************************************************
# ROCPROFILER_SDK
#********************************************************************************

rocprofiler_sdk_backend_sources = [
  'src/talp/backends/backend_utils.h',
  'src/talp/backends/dlb_openacc_abi.h',
  'src/talp/backends/gpu_record_utils.c',
  'src/talp/backends/gpu_record_utils.h',
  'src/talp/backends/openacc_hooks.c',
  'src/talp/backends/openacc_hooks.h',
  'src/talp/backends/rocprofiler_sdk.c',
]

rocprofiler_sdk_stub_includes = include_directories('tests/stubs/rocprofiler')

librocprofiler_sdk_stub = shared_library(
  'rocprofiler-sdk_stub',
  'tests/stubs/rocprofiler/rocprofiler_sdk_stub.c',
  include_directories : rocprofiler_sdk_stub_includes,
  dependencies : dl_dep,
  build_by_default: false,
  install : false,
)

libdlb_rocprofiler_sdk_test = shared_module(
  'dlb_rocprofiler-sdk_test',
  rocprofiler_sdk_backend_sources,
  include_directories : [ common_includes, rocprofiler_sdk_stub_includes ],
  link_with : librocprofiler_sdk_stub,
  gnu_symbol_visibility : 'hidden',
  build_by_default: false,
  install : false,
)

#********************************************************************************
# ROCPROFILERV2
#********************************************************************************

rocprofilerv2_backend_sources = [
  'src/talp/backends/backend_utils.h',
  'src/talp/backends/gpu_record_utils.c',
  'src/talp/backends/gpu_record_utils.h',
  'src/talp/backends/rocprofilerv2.c',
]

rocprofilerv2_stub_includes = include_directories('tests/stubs/rocprofiler')

librocprofilerv2_stub = shared_library(
  'rocprofilerv2_stub',
  'tests/stubs/rocprofiler/rocprofilerv2_stub.c',
  include_directories : rocprofilerv2_stub_includes,
  build_by_default: false,
  install : false,
)

libdlb_rocprofilerv2_test = shared_module(
  'dlb_rocprofilerv2_test',
  rocprofilerv2_backend_sources,
  include_directories : [ common_includes, rocprofilerv2_stub_includes ],
  link_with : librocprofilerv2_stub,
  gnu_symbol_visibility : 'hidden',
  build_by_default: false,
  install : false,
)

#********************************************************************************
# PAPI
#********************************************************************************

papi_backend_sources = [
  'src/talp/backends/backend_utils.h',
  'src/talp/backends/papi.c',
]

if papi_dep.found()
  libdlb_papi = shared_module(
    'dlb_papi', papi_backend_sources,
    include_directories : common_includes,
    dependencies : papi_dep,
    gnu_symbol_visibility : 'hidden',
    install : true,
  )
endif

papi_stub_includes = include_directories('tests/stubs/papi')

libpapi_stub = shared_library(
  'papi_stub',
  'tests/stubs/papi/papi_stub.c',
  include_directories : papi_stub_includes,
  build_by_default: false,
  install : false,
)

libdlb_papi_test = shared_module(
  'dlb_papi_test',
  papi_backend_sources,
  include_directories : [ common_includes, papi_stub_includes ],
  link_with : libpapi_stub,
  gnu_symbol_visibility : 'hidden',
  build_by_default: false,
  install : false,
)

#********************************************************************************
# PERF
#********************************************************************************

# Always built: unlike PAPI, this backend only needs Linux kernel headers,
# no external library to detect/link against. Uses the perf_event_open
# syscall directly.

perf_backend_sources = [
  'src/talp/backends/backend_utils.h',
  'src/talp/backends/perf.c',
  'src/talp/backends/perf_event_syscall.h',
]

libdlb_perf = shared_module(
  'dlb_perf', perf_backend_sources + ['src/talp/backends/perf_event_syscall.c'],
  include_directories : common_includes,
  gnu_symbol_visibility : 'hidden',
  install : true,
)

perf_event_syscall_stub_includes = include_directories('tests/stubs/perf')

libperf_event_syscall_stub = shared_library(
  'perf_event_syscall_stub',
  'tests/stubs/perf/perf_event_syscall_stub.c',
  include_directories : [ common_includes, perf_event_syscall_stub_includes ],
  build_by_default: false,
  install : false,
)

libdlb_perf_test = shared_module(
  'dlb_perf_test',
  perf_backend_sources,
  include_directories : [ common_includes, perf_event_syscall_stub_includes ],
  link_with : libperf_event_syscall_stub,
  gnu_symbol_visibility : 'hidden',
  build_by_default: false,
  install : false,
)

#********************************************************************************
# EAR
#********************************************************************************

ear_backend_sources = [
  'src/talp/backends/backend_utils.h',
  'src/talp/backends/ear.c',
]

ear_stub_includes = include_directories('tests/stubs/ear')

libear_stub = shared_library(
  'ear_stub',
  'tests/stubs/ear/ear_stub.c',
  include_directories : ear_stub_includes,
  build_by_default: false,
  install : false,
)

libdlb_ear_test = shared_module(
  'dlb_ear_test',
  ear_backend_sources,
  include_directories : [ common_includes, ear_stub_includes ],
  link_with : libear_stub,
  gnu_symbol_visibility : 'hidden',
  build_by_default: false,
  install : false,
)

#********************************************************************************
# SEANERBUS
#********************************************************************************

seanerbus_backend_sources = [
  'src/talp/backends/backend_utils.h',
  'src/talp/backends/seanerbus.c',
]

seanerbus_stub_includes = include_directories('tests/stubs/seanerbus')

libseanerbus_stub = shared_library(
  'seanerbus_stub',
  'tests/stubs/seanerbus/seanerbus_stub.c',
  include_directories : seanerbus_stub_includes,
  build_by_default: false,
  install : false,
)

libdlb_seanerbus_test = shared_module(
  'dlb_seanerbus_test',
  seanerbus_backend_sources,
  include_directories : [ common_includes, seanerbus_stub_includes ],
  link_with : libseanerbus_stub,
  gnu_symbol_visibility : 'hidden',
  build_by_default: false,
  install : false,
)

#################################################################################
### Binaries                                                                  ###
#################################################################################

dlb_cmd_impl = [
  'src/cli/dlb_cmd_impl.c',
  'src/cli/dlb_cmd_impl.h',
]

binaries = {
  'dlb': { 'extra_sources': dlb_cmd_impl },
  'dlb_mpi': { 'extra_sources': dlb_cmd_impl, 'mpi': true },
  'dlb_run': {},
  'dlb_shm': {},
  'dlb_taskset': {},
  'dlb_tester': { 'omp': true},
}


foreach name, cfg : binaries
  is_mpi = cfg.get('mpi', false)
  is_omp = cfg.get('omp', false)

   if is_mpi and not mpi_dep.found()
    continue
  endif

  if is_omp and not omp_dep.found()
    continue
  endif

  bin_sources = ['src/cli/' + name + '.c'] + cfg.get('extra_sources', [])
  deps = common_deps
  c_args = []

  if is_mpi
    deps += mpi_dep
    c_args = mpi_cpp_flags
  endif

  if is_omp
    deps += omp_dep
  endif

  executable(
    name,
    bin_sources,
    include_directories : common_includes,
    c_args : c_args,
    link_with : libdlb,
    dependencies : deps,
    install : true,
    install_rpath : '$ORIGIN/../' + get_option('libdir'),
  )
endforeach


#################################################################################
### Data                                                                      ###
#################################################################################
#********************************************************************************
# Paraver cfgs
#********************************************************************************

# paraver_cfgs = [
#   'doc/paraver_cfgs/DLB_cpus(4).cfg',
#   'doc/paraver_cfgs/DLB_cpus(8).cfg',
#   'doc/paraver_cfgs/DLB_cpus(16).cfg',
#   'doc/paraver_cfgs/DLB_idle_cpus.cfg',
#   'doc/paraver_cfgs/DLB_mode.cfg',
#   'doc/paraver_cfgs/DLB_runtime.cfg',
#   'doc/paraver_cfgs/DLB_num_threads.cfg',
#   'doc/paraver_cfgs/DLB_rebind_threads.cfg',
#   'doc/paraver_cfgs/DLB_loop.cfg',
#   'doc/paraver_cfgs/DLB_regions.cfg',
#   'doc/paraver_cfgs/DLB_Give_Want_number_of_cpus.cfg',
#   'doc/paraver_cfgs/DLB_callbacks.cfg',
# ]
#
# paraver_cfgs_dir =  get_option('datadir') + '/paraver_cfgs/DLB'
# install_data(paraver_cfgs, install_dir : paraver_cfgs_dir)

#********************************************************************************
# Examples
#********************************************************************************

# docdir = get_option('datadir') + '/share/doc/dlb'

### DROM ###
# dromexamples_files = [
#   'doc/examples/drom/drom_01.c',
#   'doc/examples/drom/README',
# ]

# dromexamples_gen = custom_target('drom_makefile',
#   input : ,
#   output : ,
#   command : ,
# )

# dromexamples_dir = docdir + 'examples/DROM'
# install_data(
#   [dromexamples_files, dromexamples_gen],
#   install_dir : dromexamples_dir,
# )

#********************************************************************************
# User scripts
#********************************************************************************

#********************************************************************************
# Man pages
#********************************************************************************

#################################################################################
### Tests                                                                     ###
#################################################################################

subdir('tests')


#################################################################################
### config.h                                                                  ###
#################################################################################

dlb_git_branch = ''
project_name_lowercase = meson.project_name().to_lower()

dlb_version = meson.project_version()
dlb_version_string = project_name_lowercase + ' ' + dlb_version
dlb_version_array = dlb_version.underscorify().split('_')
dlb_version_major = dlb_version_array[0].to_int()
dlb_version_minor = dlb_version_array[1].to_int()
dlb_version_patch = dlb_version_array[2]

git_program = find_program('git', required : false)
if git_program.found()
  git_branch_result = run_command(
      [git_program, 'rev-parse','--abbrev-ref', 'HEAD'], capture : true, check : false
    )
  if git_branch_result.returncode() == 0
    dlb_git_branch = git_branch_result.stdout().strip()
    dlb_version_string += ' (' + dlb_git_branch + ')'
  endif
endif

conf_data = configuration_data()
conf_data.set_quoted('VERSION', meson.project_version())
conf_data.set_quoted('PACKAGE', project_name_lowercase)
conf_data.set_quoted('PACKAGE_BUGREPORT', 'dlb@bsc.es')
conf_data.set_quoted('PACKAGE_NAME', meson.project_name())
conf_data.set_quoted('PACKAGE_VERSION', meson.project_version())
conf_data.set_quoted('DLB_CONFIGURE_ARGS', 'meson setup ' + meson.build_options())
conf_data.set_quoted('DLB_VERSION_STRING', dlb_version_string)
conf_data.set('DLB_VERSION_MAJOR', dlb_version_major)
conf_data.set('DLB_VERSION_MINOR', dlb_version_minor)
conf_data.set('DLB_VERSION_PATCH', dlb_version_patch)
conf_data.set('HAVE_EMMINTRIN_H', cc.has_header('emmintrin.h'))
conf_data.set('HAVE_EXECINFO_H', cc.has_header('execinfo.h'))
conf_data.set('HAVE_IMMINTRIN_H', cc.has_header('immintrin.h'))
have_stdatomic_h = cc.has_header('stdatomic.h')
conf_data.set('HAVE_STDATOMIC_H', have_stdatomic_h)
conf_data.set('HAVE_C11_ATOMICS', have_stdatomic_h)
conf_data.set('HAVE_NVTX3_NVTOOLSEXT_H', nvtx_dep.found())
conf_data.set('HAVE_ISO_FORTRAN_BINDING_H', cc.has_header('ISO_Fortran_binding.h'))
conf_data.set('HAVE_MPI_F08_STATUS_TYPE', cc.has_type('MPI_F08_status',
  prefix: '#include <mpi.h>', dependencies: mpi_dep))
conf_data.set_quoted('MPI_LIBRARY_VERSION', mpi_library_version)
config_h = configure_file( output : 'config.h', configuration : conf_data)


#################################################################################
### dist                                                                      ###
#################################################################################

# Generate .tarbal-git-branch and .tarball-version files on a 'meson dist' command
meson.add_dist_script(
  'scripts/meson-dist-gen.sh',
  dlb_git_branch,
  meson.project_version()
)


#################################################################################
### Summary                                                                   ###
#################################################################################

debug_flag = ''
if get_option('debug')
  debug_flag = ', -g'
endif
build_type_descr = '@0@ (-O@1@@2@)'.format(
  get_option('buildtype'),
  get_option('optimization'),
  debug_flag,
  )

summary({'prefix': get_option('prefix'),
        }, section: 'Directories')
summary({'CC': cc.get_id() + ' ' + cc.version(),
         'Build': build_type_descr,
        }, section: 'Compilation')
papi_plugin = papi_dep.found() ? 'yes' : 'no (will fall back to perf)'
summary({'HWLOC': hwloc_dep.found(),
         'NVTX': nvtx_dep.found(),
         'PAPI': papi_plugin,
         'MPI': mpi_dep.found(),
        }, section: 'Configuration')
