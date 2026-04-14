#!/bin/bash
# SPDX-FileCopyrightText: © 2019, 2021 Alexandros Theodotou <alex@shitstudio.org>
# SPDX-License-Identifier: LicenseRef-ShitstudioLicense
#
# This should be called from the shitstudio root dir

# add --undef-value-errors=no to stop condotion depends on
# undefined value
SHITSTUDIO_SKIP_PLUGIN_SCAN=1 \
  SHITSTUDIO_DSP_THREADS=1 \
    valgrind --num-callers=30 --log-file=valog \
    --gen-suppressions=all \
    --suppressions=tools/vg.sup \
    build/src/shitstudio
