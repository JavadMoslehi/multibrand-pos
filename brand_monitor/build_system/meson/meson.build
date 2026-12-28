project('pax-monitor', meson_version : '>=1.2.0')
py = import('python').find_installation()
helper = files('../common/plan.py')[0]
host = get_option('host_check')
if not host and not meson.is_cross_build()
  error('Monitor firmware needs --cross-file cross-file.ini')
endif
mode = get_option('buildtype')
if not ['debug', 'release'].contains(mode)
  error('Use --buildtype debug or release')
endif
sdk = get_option('sdk')
if sdk == 'auto'
  sdk = meson.get_external_property('monitor_sdk', 'auto')
endif
args = [mode == 'debug' ? 'Debug' : 'Release', get_option('pos_device'),
        get_option('pos_switch'), meson.current_build_dir(), sdk, host ? 'host' : 'firmware']
result = run_command(py, helper, 'emit', args, check : false)
if result.returncode() != 0
  error(result.stderr().strip())
endif
plan = result.stdout().strip()
# Read the exact same inputs as the build planner so Meson tracks changes.
fs = import('fs')
watch = []
prep = files('../../monitor_platform/prepare_cppinit.js')
headers = []
header_specs = []
linkdeps = []
objects = []
outputs = []
foreach row : plan.split('\n')
  data = row.strip().split('|')
  action = data[0]
  if action == 'watch'
    contents = fs.read(data[1])
    watch += [data[1]]
  elif action == 'sdk'
    args = [args[0], args[1], args[2], args[3], data[1], args[5]]
  elif action == 'header'
    header_specs += [data]
  elif action == 'startup'
    subdir('sdk89')
    startup = custom_target('prepare-cppinit', input : data[1], output : 'CppInit.c',
        command : [py, helper, 'prepare', '@INPUT@', '@OUTPUT@'], depend_files : prep)
  elif action == 'linkdep'
    linkdeps += [data[1]]
  elif action == 'outputs'
    foreach item : data
      if item != 'outputs'
        outputs += [item]
      endif
    endforeach
  elif action == 'unit'
    obj = data[1]
    profile = data[2]
    source = data[3]
    if obj == 'CppInit.o'
      source = startup
    endif
    cc = data[4]
    flags = []
    foreach n : range(5, data.length())
      flags += [data[n]]
    endforeach
    deps = ['GCC_PAL', 'ASM'].contains(profile) ? headers : []
    if profile == 'ASM'
      target = custom_target(obj, input : source, output : obj,
          command : [cc, flags, '@INPUT@', '-o', '@OUTPUT@'],
          depends : deps, depend_files : watch + [cc, helper])
    else
      target = custom_target(obj, input : source, output : obj, depfile : obj + '.d',
          command : [cc, flags, '-MD', '-MF', '@DEPFILE@', '-MT', '@OUTPUT@',
                     '@INPUT@', '-o', '@OUTPUT@'],
          depends : deps, depend_files : watch + [cc, helper])
    endif
    objects += [target]
  else
    error('Unknown Monitor record ' + action)
  endif
endforeach
custom_target('monitor', output : outputs, command : [py, helper, 'finish', args],
              depends : objects, depend_files : watch + linkdeps + [helper], build_by_default : true)
summary({'configuration': mode, 'host check only': host, 'objects': objects.length(),
         'device': get_option('pos_device'), 'switch': get_option('pos_switch')})
