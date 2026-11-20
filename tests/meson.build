
prog_python = import('python').find_installation('python')

generated_fortran_api_talp_01 = custom_target(
  'fortran_api_talp_01',
  input : meson.project_source_root() / 'src/talp/talp_types.h',
  output : 'fortran_api_talp_01.f90',
  command : [
    prog_python,
    files(meson.project_source_root() / 'scripts/gen_fortran_talp_test.py'),
    '-i', '@INPUT@',
    '-o', '@OUTPUT@' ]
)

tests = {
  '00_support' : {
    'array_template_00'   : {},
    'atomic_00'           : {},
    'debug_00'            : {},
    'env_00'              : {},
    'errors_00'           : {},
    'gtree_00'            : {},
    'mask_00'             : {},
    'mask_01'             : {},
    'mask_02'             : {},
    'mask_03'             : {},
    'mytime_00'           : {},
    'options_00'          : {},
    'queue_template_00'   : {},
    'queues_00'           : {},
    'small_array_00'      : {},
    'talp_output_00'      : {},
    'types_00'            : {},
  },
  '01_pm' : {
    'omptm_free_agents_00': {},
    'omptm_omp5_00'       : {},
    'omptm_role_shift_00' : {},
    'omptool_00'          : {},
    'pm_00'               : {},
  },
  '02_shmem' : {
    'async_00'            : {},
    'barrier_00'          : {},
    'barrier_01'          : {},
    'cpuinfo_00'          : {},
    'cpuinfo_01_async'    : {'source' : 'cpuinfo_01.c', 'dlb_args' : '--mode=async'},
    'cpuinfo_01_poll'     : {'source' : 'cpuinfo_01.c', 'dlb_args' : '--mode=polling'},
    'cpuinfo_02_async'    : {'source' : 'cpuinfo_02.c', 'dlb_args' : '--mode=async'},
    'cpuinfo_02_poll'     : {'source' : 'cpuinfo_02.c', 'dlb_args' : '--mode=polling'},
    'cpuinfo_03_async'    : {'source' : 'cpuinfo_03.c', 'dlb_args' : '--mode=async'},
    'cpuinfo_03_poll'     : {'source' : 'cpuinfo_03.c', 'dlb_args' : '--mode=polling'},
    'cpuinfo_get_binding_00'    : {},
    'cpuinfo_get_binding_01'    : {},
    'cpuinfo_procinfo_sync_00'  : {},
    'cpuinfo_procinfo_sync_01'  : {},
    'printer_00'          : {},
    'procinfo_00'         : {},
    'procinfo_01'         : {},
    'procinfo_03'         : {},
    'procinfo_04'         : {},
    'shmem_00'            : {},
    'shmem_01'            : {},
    'shmem_02'            : {},
    'shmem_abort_00'      : {},
    'shmem_abort_01'      : {},
    'shmem_cleanup_00'    : {},
    'shmem_fail_00'       : {'should_fail': true},
    'shmem_fail_01'       : {'should_fail': true},
    'shmem_lewi_async_00' : {},
    'shmem_lewi_async_01' : {},
    'shmem_mngo_01'       : {},
    'shmem_size_00'       : {},
    'shmem_talp_00'       : {'source' : 'talp_00.c'},
    'shmem_versions_00'   : {},
  },
  '03_policies' : {
    'lewi_async_00'       : {},
    'lewi_async_01'       : {},
    'lewi_classic_00'     : {'source' : 'lewi_00.c'},
    'lewi_mask_00'        : {},
    'lewi_mask_01_async'  : {'source' : 'lewi_mask_01.c', 'dlb_args' : '--mode=async'},
    'lewi_mask_01_poll'   : {'source' : 'lewi_mask_01.c', 'dlb_args' : '--mode=polling'},
    'lewi_mask_02'        : {},
    'lewi_mask_smt_00_async' : {'source' : 'lewi_mask_smt_00.c', 'dlb_args' : '--mode=async'},
    'lewi_mask_smt_00_poll'  : {'source' : 'lewi_mask_smt_00.c', 'dlb_args' : '--mode=polling'},
  },
  '04_core' : {
    'drom_00'             : {},
    'lewi_00_async'       : {'source' : 'lewi_00.c', 'dlb_args' : '--mode=async'},
    'lewi_00_poll'        : {'source' : 'lewi_00.c', 'dlb_args' : '--mode=polling'},
    'mngo_00'             : {},
    'mngo_balancer_00'    : {},
    'mngo_drom_00'        : {},
    'mngo_metrics_00'     : {},
    'mngo_regions_00'     : {},
    'mngo_resources_00'   : {},
    'mngo_talp_00'        : {},
    'node_barrier_00'     : {},
    'node_barrier_01'     : {},
    'spd_00'              : {},
    'talp_00'             : {},
    'talp_01'             : {},
    'talp_01_lewi'        : {'source' : 'talp_01.c', 'dlb_args' : '--lewi'},
    'talp_02'             : {},
    'talp_03'             : {},
  },
  '05_api' : {
    'api_00'              : {},
    'api_01'              : {},
    'api_02'              : {},
    'api_barrier_00'      : {},
    'api_drom_00'         : {},
    'api_drom_01'         : {},
    'api_drom_02'         : {},
    'api_monitor_00'      : {},
    'api_monitor_01'      : {},
    'api_sp_00'           : {},
    'api_sp_01_async'     : {'source' : 'api_sp_01.c', 'dlb_args' : '--mode=async'},
    'api_sp_01_poll'      : {'source' : 'api_sp_01.c', 'dlb_args' : '--mode=polling'},
    'api_sp_03_async'     : {'source' : 'api_sp_03.c', 'dlb_args' : '--mode=async'},
    'api_sp_03_poll'      : {'source' : 'api_sp_03.c', 'dlb_args' : '--mode=polling'},
    'api_sp_04'           : {},
    'api_talp_00'         : {},
    'api_talp_attach_00'  : {},
    'api_talp_nvtx_00'    : {},
    'api_talp_versions_00': {'args' : [meson.project_source_root() / 'tests/abi']},
    'fortran_api_00'      : {'source' : 'fortran_api_00.f90'},
    'fortran_api_barrier_00' : {'source' : 'fortran_api_barrier_00.f90'},
    'fortran_api_drom_00' : {'source' : 'fortran_api_drom_00.f90'},
    'fortran_api_talp_00' : {'source' : 'fortran_api_talp_00.f90'},
    'fortran_api_talp_01' : {'generated_source' : generated_fortran_api_talp_01},
    'python_api_00'       : {'source' : 'python_api_00.py'},
    'python_api_barrier_00'  : {'source' : 'python_api_barrier_00.py'},
    'python_api_drom_00'  : {'source' : 'python_api_drom_00.py'},
    'python_api_talp_00'  : {'source' : 'python_api_talp_00.py'},
  },
  '06_plugins' : {
    'backend_manager_00'  : {'depends' : [libdlb_cupti_test,
                                          libdlb_rocprofiler_sdk_test,
                                          libdlb_papi_test,
                                          libdlb_perf_test,
                                          libdlb_ear_test,
                                          libdlb_seanerbus_test]},
    'backend_cupti_00'    : {'depends' : libdlb_cupti_test},
    'backend_rocprofiler_sdk_00'
                          : {'depends' : libdlb_rocprofiler_sdk_test},
    'backend_rocprofilerv2_00'
                          : {'depends' : libdlb_rocprofilerv2_test},
    'backend_papi_00'     : {'depends' : libdlb_papi_test},
    'backend_perf_00'     : {'depends' : libdlb_perf_test},
    'talp_gpu_00'         : {'depends' : libdlb_cupti_test},
    'talp_hwc_00'         : {'depends' : libdlb_papi_test},
  },
}

test_includes = [
  common_includes,
  include_directories('..'),          # parent subdir for <config.h>
  include_directories('unit'),        # helper test headers
  include_directories('../src/apis'), # for fortran tests
]

initial_env = environment()

if (get_option('extra_tests'))
  initial_env.set('DLB_EXTRA_TESTS', '1')
endif

dlb_build_root = meson.project_build_root()
dlb_bindings_dir = dlb_build_root / 'src/apis/python_bindings'
initial_env.set('PYTHONPATH', dlb_bindings_dir)
initial_env.set('DLB_LIB_DIR', dlb_build_root)
initial_env.append('DLB_ARGS', '--debug-opts=wall', separator: ' ')

foreach suite, suite_tests : tests
  foreach test_name, test_props : suite_tests

    xfail = test_props.get('should_fail', false)
    is_generated = test_props.has_key('generated_source')

    suites = [suite]
    if xfail
      suites += ['xfail']
    endif
    if suite == '06_plugins' or is_generated
      suites += ['meson-only']
    endif

    if is_generated
      is_python = false
      src = test_props['generated_source']
    else
      test_file = test_props.get('source', test_name + '.c')
      is_python = test_file.endswith('.py')
      src = 'unit' / suite / test_file
    endif

    if is_python
      test_program = prog_python
      test_args = [meson.current_source_dir() / src]
    else
      test_program = executable(test_name, src,
        include_directories : test_includes,
        link_whole: libdlb_test,
        dependencies : common_deps,
        build_by_default: false,
        install : false,
        c_args : ['-DHAVE_TEST_LIB'],
        fortran_args : ['-ffree-line-length-none']
      )
      test_args = test_props.get('args', [])
    endif

    test_env = initial_env
    if (test_props.has_key('dlb_args'))
      test_env.append('DLB_ARGS', test_props.get('dlb_args'), separator: ' ')
    endif

    plugin_dep = test_props.get('depends', [])

    test(test_name, test_program,
      env : test_env,
      args : test_args,
      should_fail : xfail,
      suite : suites,
      depends : plugin_dep,
    )
  endforeach
endforeach
