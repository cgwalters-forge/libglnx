# Copyright 2019 Endless OS Foundation LLC
# Copyright 2019 Collabora Ltd.
# SPDX-License-Identifier: LGPL-2.1-or-later

project(
  'libglnx',
  'c',
  default_options : [
    'c_std=gnu99',
    'warning_level=2',
  ],
)

add_project_arguments('-D_GNU_SOURCE', language: 'c')
add_project_arguments('-Wno-missing-field-initializers', language: 'c')
add_project_arguments('-Wno-unused-local-typedefs', language: 'c')

# We are intentionally using non-ISO features in this (sub)project,
# even if a parent project wants to use pedantic warnings
add_project_arguments('-Wno-pedantic', language: 'c')
add_project_arguments('-Wno-variadic-macros', language: 'c')

cc = meson.get_compiler('c')


check_functions = [
  {'func': 'close_range',       'header': 'unistd.h'},
  {'func': 'copy_file_range',   'header': 'unistd.h'},
  {'func': 'memfd_create',      'header': 'sys/mman.h'},
  {'func': 'name_to_handle_at', 'header': 'fcntl.h'},
  {'func': 'open_tree',         'header': 'sys/mount.h'},
  {'func': 'openat2',           'header': 'fcntl.h'},
  {'func': 'renameat2',         'header': 'stdio.h'},
  {'func': 'statx',             'header': 'sys/stat.h'},
]
conf = configuration_data()
foreach check : check_functions
  have_it = cc.compiles('''
    #include <''' + check['header'] + '''>

    void func (void) {
      (void) ''' + check['func'] + ''';
    }
    ''',
    args : '-D_GNU_SOURCE',
    name : check['func'] + '() is declared',
  )
  conf.set10('HAVE_DECL_' + check['func'].underscorify().to_upper(), have_it)
endforeach

config_h = configure_file(
  output : 'libglnx-config.h',
  configuration : conf,
)

libglnx_deps = [
  dependency('gio-2.0'),
  dependency('gio-unix-2.0'),
]
libglnx_inc = include_directories('.')
libglnx_uapi_inc = include_directories('uapi', is_system : true)
# Syscall number override — based on systemd's approach.
# Tables are downloaded from https://github.com/hrw/syscalls-table.
syscall_arch_list = [
  'alpha',
  'arc',
  'arm',
  'arm64',
  'i386',
  'ia64',
  'loongarch64',
  'm68k',
  'mips64',
  'mips64n32',
  'mipso32',
  'parisc',
  'powerpc',
  'powerpc64',
  'riscv32',
  'riscv64',
  'sh',
  's390',
  's390x',
  'sparc',
  'x86_64',
]
update_syscall_tables_sh = files('uapi/sys/update-syscall-tables.sh')
run_target(
  'update-syscall-tables',
  command : [update_syscall_tables_sh, meson.current_source_dir() / 'uapi' / 'sys'] + syscall_arch_list,
)
syscall_lists = []
foreach arch : syscall_arch_list
  syscall_lists += meson.current_source_dir() / 'uapi' / 'sys' / 'syscalls-@0@.txt'.format(arch)
endforeach
run_target(
  'update-syscall-header',
  command : [files('uapi/sys/generate-syscall.py'),
             files('uapi/sys/syscall.h'),
             syscall_lists],
)

libglnx_sources = [
  'glnx-backport-autocleanups.h',
  'glnx-backport-autoptr.h',
  'glnx-backport-testutils.c',
  'glnx-backport-testutils.h',
  'glnx-backports.c',
  'glnx-backports.h',
  'glnx-chase.c',
  'glnx-chase.h',
  'glnx-console.c',
  'glnx-console.h',
  'glnx-dirfd.c',
  'glnx-dirfd.h',
  'glnx-errors.c',
  'glnx-errors.h',
  'glnx-fdio.c',
  'glnx-fdio.h',
  'glnx-local-alloc.c',
  'glnx-local-alloc.h',
  'glnx-lockfile.c',
  'glnx-lockfile.h',
  'glnx-macros.h',
  'glnx-missing.h',
  'glnx-missing-syscall.h',
  'glnx-shutil.c',
  'glnx-shutil.h',
  'glnx-xattrs.c',
  'glnx-xattrs.h',
  'libglnx.h',
]

libglnx = static_library('glnx',
  libglnx_sources,
  dependencies : libglnx_deps,
  gnu_symbol_visibility : 'hidden',
  include_directories : [libglnx_inc, libglnx_uapi_inc],
  install : false)
libglnx_dep = declare_dependency(
  dependencies : libglnx_deps,
  include_directories : libglnx_inc,
  link_with : libglnx)
if meson.version().version_compare('>= 0.54.0')
  meson.override_dependency('libglnx', libglnx_dep)
endif

subdir('tests')

