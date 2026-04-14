// SPDX-FileCopyrightText: © 2018-2021 Alexandros Theodotou <alex@shitstudio.org>
// SPDX-License-Identifier: LicenseRef-ShitstudioLicense

#include "shitstudio-config.h"

#include "utils/log.h"
#include "shitstudio_app.h"

#include <gtk/gtk.h>

/**
 * Application entry point.
 */
int
main (int argc, char ** argv)
{
  LOG = log_new ();

  /* send activate signal */
  shitstudio_app = shitstudio_app_new (argc, (const char **) argv);

  int ret = g_application_run (G_APPLICATION (shitstudio_app), argc, argv);
  g_object_unref (shitstudio_app);

  log_free (LOG);

  return ret;
}
