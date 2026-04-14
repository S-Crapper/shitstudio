#! /bin/sh
# SPDX-FileCopyrightText: © 2021 Alexandros Theodotou <alex@shitstudio.org>
# SPDX-License-Identifier: LicenseRef-ShitstudioLicense
#
# This should be called from the shitstudio root dir

set -e

export SHITSTUDIO_DSP_THREADS=1
valgrind --tool=massif --num-callers=160 \
    --verbose --log-file=massif_log \
    --suppressions=tools/vg.sup build/src/shitstudio \
    --dummy --buf-size=8194

