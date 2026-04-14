# SPDX-FileCopyrightText: © 2021, 2024 Alexandros Theodotou <alex@shitstudio.org>
# SPDX-License-Identifier: LicenseRef-ShitstudioLicense

copy_files = [
  'environment.rst',
  'files-and-directories.rst',
  'gnu-free-documentation-license.rst',
  'intro.rst',
  'meson.build',
  ]

foreach f : copy_files
  rst_files += configure_file (
    copy: true,
    input: f,
    output: '@PLAINNAME@')
endforeach
