# SPDX-FileCopyrightText: © 2023 Alexandros Theodotou <alex@shitstudio.org>
# SPDX-License-Identifier: LicenseRef-ShitstudioLicense

kissfft_lib = static_library (
  'kissfft',
  'kiss_fft.c',
  'kiss_fftr.c',
  c_args: [
    '-O3',
    extra_optimizations_cflags,
    extra_extra_optimizations_cflags,
    ],
  )
