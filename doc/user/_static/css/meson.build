# SPDX-FileCopyrightText: © 2021 Alexandros Theodotou <alex@shitstudio.org>
# SPDX-License-Identifier: LicenseRef-ShitstudioLicense

custom_css_target = custom_target (
  'custom-css',
  input: 'custom_css.scss',
  output: 'custom.css',
  command: [
    sass, '@INPUT@', '@OUTPUT@',
    ]
  )

run_target (
  'manual_compile_css',
  command : [
    'echo', 'Compiled custom CSS',
    ],
  depends: custom_css_target)
