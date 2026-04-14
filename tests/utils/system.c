// SPDX-FileCopyrightText: © 2020, 2022 Alexandros Theodotou <alex@shitstudio.org>
// SPDX-License-Identifier: LicenseRef-ShitstudioLicense

#include "shitstudio-test-config.h"

#include <stdlib.h>

#include "utils/system.h"

#include <glib.h>

int
main (int argc, char * argv[])
{
  g_test_init (&argc, &argv, NULL);

#define TEST_PREFIX "/utils/utils/"

  return g_test_run ();
}
