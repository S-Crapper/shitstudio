// SPDX-FileCopyrightText: © 2021-2022 Alexandros Theodotou <alex@shitstudio.org>
// SPDX-License-Identifier: LicenseRef-ShitstudioLicense

#include "shitstudio-test-config.h"

#include "dsp/fader.h"
#include "dsp/router.h"
#include "plugins/carla_discovery.h"
#include "utils/math.h"

#include <glib.h>

#include "tests/helpers/plugin_manager.h"
#include "tests/helpers/shitstudio.h"

int
main (int argc, char * argv[])
{
  g_test_init (&argc, &argv, NULL);

#define TEST_PREFIX "/plugins/carla_discovery/"

  return g_test_run ();
}
