# SPDX-FileCopyrightText: © 2020 Alexandros Theodotou <alex@shitstudio.org>
# SPDX-License-Identifier: LicenseRef-ShitstudioLicense

if os_windows
  shitstudio_rc = configure_file (
    output: 'shitstudio.rc',
    input: 'shitstudio.rc.in',
    configuration: {
      'SHITSTUDIO_MAJOR_VER': 1,
      'SHITSTUDIO_MINOR_VER': 0,
      'SHITSTUDIO_PATCH_VER': 0,
      'SHITSTUDIO_MICRO_VER': 0,
      'COPYRIGHT_NAME': copyright_name,
      'COPYRIGHT_YEARS': copyright_years,
      'PRODUCT_VERSION': meson.project_version(),
      })

  shitstudio_ico = configure_file (
    output: 'shitstudio.ico',
    input: 'shitstudio.ico',
    copy: true)

  winmod = import('windows')
  win_res = winmod.compile_resources (
    shitstudio_rc,
    depend_files: 'shitstudio.ico')
endif
