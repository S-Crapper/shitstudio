# SPDX-FileCopyrightText: © 2019-2023 Alexandros Theodotou <alex@shitstudio.org>
# SPDX-License-Identifier: LicenseRef-ShitstudioLicense

shitstudio_main = files ('main.c')
shitstudio_srcs = files ([
  'project.c',
  'shitstudio.c',
  'shitstudio_app.c',
  ])

if os_darwin
  shitstudio_srcs += 'Wrapper.m'
endif

# add the translators C string header to the sources
translators_c_h = configure_file (
  input: translators_c_header_gen_wrap,
  output: 'translators.h',
  command: [
    '@INPUT0@', '@OUTPUT@', 'about',
    meson_src_root / 'TRANSLATORS',
    ],
  )
shitstudio_srcs += translators_c_h

subdir('actions')
subdir('dsp')
subdir('gui')
subdir('io')
subdir('plugins')
subdir('project')
subdir('schemas')
subdir('settings')
subdir('utils')

shitstudio_link_libs = [
  widgets_lib,
  midilib,
  kissfft_lib,
  whereami_lib,
  zita_resampler_lib,
  optimized_audio_lib,
  optimized_utils_lib,
  vamp_plugins_lib,
  weakjack_lib,
  ]

# there are problems if added to shitstudio_srcs directly
shitstudio_lib_srcs = shitstudio_srcs
if os_windows
  shitstudio_lib_srcs += win_res
endif

# static is used in the executable and shared is
# used in tests
shitstudio_lib = both_libraries (
  'shitstudio-lib',
  sources: [
    shitstudio_lib_srcs,
    ext_srcs,
    enum_files,
    ],
  dependencies: shitstudio_deps,
  include_directories: all_inc,
  c_args: [ common_cflags, strict_cflags ],
  pic: true,
  link_with: shitstudio_link_libs,
  )

objects = []

shitstudio_exe = executable (
  prog_name_lowercase,
  sources: [
    shitstudio_main,
    shitstudio_resources,
    ],
  dependencies : [
    shitstudio_deps,
    ],
  link_with: [
    shitstudio_lib.get_static_lib (),
    ],
  export_dynamic: true,
  win_subsystem: 'windows',
  include_directories: all_inc,
  c_args: [ common_cflags ],
  link_args: common_ldflags,
  objects: objects,
  install: true,
  )

# run stoat
if (stoat.found() and
  meson.get_compiler('c').get_id() == 'clang' and
  meson.get_compiler('cpp').get_id() == 'clang')
  run_target (
    'run_stoat',
    command: [ meson_src_root / 'scripts/run_stoat.sh', ],
    depends: [ shitstudio_lib, ],
    )
endif
