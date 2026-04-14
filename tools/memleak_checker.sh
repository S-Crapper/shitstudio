#! /bin/sh
# SPDX-FileCopyrightText: © 2019 Alexandros Theodotou <alex@shitstudio.org>
# SPDX-License-Identifier: LicenseRef-ShitstudioLicense
#
# This should be called from the shitstudio root dir

set -e

export SHITSTUDIO_SKIP_PLUGIN_SCAN=1
export SHITSTUDIO_DSP_THREADS=1
valgrind --num-callers=160 --leak-check=full \
    --show-leak-kinds=all --track-origins=yes \
    --verbose --log-file=valog \
    --suppressions=tools/vg.sup build/src/shitstudio
