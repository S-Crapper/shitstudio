// SPDX-FileCopyrightText: © 2021-2023 Alexandros Theodotou <alex@shitstudio.org>
// SPDX-License-Identifier: LicenseRef-ShitstudioLicense

#include "shitstudio-test-config.h"

#include "dsp/tempo_track.h"
#include "dsp/track.h"
#include "project.h"
#include "utils/flags.h"
#include "shitstudio.h"

#include <glib.h>

#include "helpers/shitstudio.h"

#include <locale.h>

static void
test_dummy (void)
{
  test_helper_shitstudio_init ();
  test_helper_shitstudio_cleanup ();
}

static void
test_fetch_latest_release (void)
{
  /* TODO below is async now */
#if 0
#  ifdef CHECK_UPDATES
  char * ver = shitstudio_fetch_latest_release_ver ();
  g_assert_nonnull (ver);
  g_assert_cmpuint (strlen (ver), <, 20);
#  endif
#endif
}

int
main (int argc, char * argv[])
{
  g_test_init (&argc, &argv, NULL);

#define TEST_PREFIX "/shitstudio/"

  g_test_add_func (TEST_PREFIX "test dummy", (GTestFunc) test_dummy);
  g_test_add_func (
    TEST_PREFIX "test fetch latest release",
    (GTestFunc) test_fetch_latest_release);

  return g_test_run ();
}
