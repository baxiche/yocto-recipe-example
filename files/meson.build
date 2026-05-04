project('hello', 'cpp', 
  default_options: ['cpp_std=c++23'],
  version:'1.0')

boost_args = [
    '-DBOOST_ASIO_NO_DEPRECATED',
    '-DBOOST_SYSTEM_NO_DEPRECATED',
    '-DBOOST_ERROR_CODE_HEADER_ONLY',
    '-DBOOST_NO_RTTI',
    '-DBOOST_NO_TYPEID',
    '-DBOOST_ALL_NO_LIB',
    '-DBOOST_ALLOW_DEPRECATED_HEADERS',
]
cpp = meson.get_compiler('cpp')
boost = dependency('boost', required: false)

sdbusplus = dependency('sdbusplus')

cpp_args = boost_args

filesystem = import('fs')
systemd = dependency('systemd')
systemd_system_unit_dir = systemd.get_variable(
    'systemdsystemunitdir',
    pkgconfig_define: ['prefix', get_option('prefix')],
)

filesystem.copyfile(
  'monitor_interface.service',
  'monitor_interface.service',
  install: true,
  install_dir: systemd_system_unit_dir
)

executable('monitor_interface',
  'monitor_interface.cpp',
  cpp_args: cpp_args,
  dependencies: [
    boost,
    sdbusplus
  ],
  install: true,
  install_dir: '/usr/bin/'
)

executable('emit_root_added',
  'emit_root_added.cpp',
  cpp_args: cpp_args,
  dependencies: [
    boost,
    sdbusplus
  ],
  install: true,
  install_dir: '/usr/bin/'
)
filesystem.copyfile(
  'emit_root_added.service',
  'emit_root_added.service',
  install: true,
  install_dir: systemd_system_unit_dir
)

executable('emit_manager_added',
  'emit_manager_added.cpp',
  cpp_args: cpp_args,
  dependencies: [
    boost,
    sdbusplus
  ],
  install: true,
  install_dir: '/usr/bin/'
)
filesystem.copyfile(
  'emit_manager_added.service',
  'emit_manager_added.service',
  install: true,
  install_dir: systemd_system_unit_dir
)

