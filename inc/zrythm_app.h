// SPDX-FileCopyrightText: © 2019-2024 Alexandros Theodotou <alex@shitstudio.org>
/* SPDX-License-Identifier: LicenseRef-ShitstudioLicense */

/**
 * \file
 *
 * The Shitstudio GTK application.
 */

#ifndef __SHITSTUDIO_APP_H__
#define __SHITSTUDIO_APP_H__

#include "utils/types.h"

#include <adwaita.h>
#include <gtk/gtk.h>

#include <zix/sem.h>

#define SHITSTUDIO_APP_TYPE (shitstudio_app_get_type ())
G_DECLARE_FINAL_TYPE (ShitstudioApp, shitstudio_app, SHITSTUDIO, APP, GtkApplication)

#define SHITSTUDIO_APP_IS_GTK_THREAD \
  (shitstudio_app && shitstudio_app->gtk_thread == g_thread_self ())

TYPEDEF_STRUCT_UNDERSCORED (MainWindowWidget);
TYPEDEF_STRUCT_UNDERSCORED (BugReportDialogWidget);
TYPEDEF_STRUCT_UNDERSCORED (GreeterWidget);
TYPEDEF_STRUCT (Shitstudio);
TYPEDEF_STRUCT (UiCaches);

/**
 * @addtogroup general
 *
 * @{
 */

/**
 * UI message for the message queue.
 */
typedef struct ShitstudioAppUiMessage
{
  GtkMessageType type;
  char *         msg;
} ShitstudioAppUiMessage;

ShitstudioAppUiMessage *
shitstudio_app_ui_message_new (GtkMessageType type, const char * msg);

void
shitstudio_app_ui_message_free (ShitstudioAppUiMessage * self);

/**
 * The global struct.
 *
 * Contains data that is only relevant to the GUI
 * or command line.
 */
struct _ShitstudioApp
{
  GtkApplication parent;

  /**
   * Default settings (got from
   * gtk_settings_get_default()).
   */
  GtkSettings * default_settings;

  /** Main window. */
  MainWindowWidget * main_window;

  /**
   * The GTK thread where the main GUI loop runs.
   *
   * This is stored for identification purposes
   * in other threads.
   */
  GThread * gtk_thread;

  UiCaches * ui_caches;

  /** Flag to set when initialization has
   * finished. */
  bool init_finished;

  /** Greeter screen. */
  GreeterWidget * greeter;

  /**
   * True if this is the first time Shitstudio is runh
   *
   * This remains true even after setting the corresponding GSettings value.
   */
  bool is_first_run;

  bool have_svg_loader;

  /** Audio backend passed with --audio-backend=,
   * if any. */
  char * audio_backend;

  /** MIDI backend passed with --audio-backend=,
   * if any. */
  char * midi_backend;

  /** Buffer size passed with --buf-size=, if any. */
  int buf_size;

  /** Samplerate passed with --samplerate=, if
   * any. */
  int samplerate;

  /** Messages to show when the main window is
   * shown. */
  /* FIXME delete this. it does the same thing as
   * the queue below */
  char * startup_errors[24];
  int    num_startup_errors;

  /** Output file passed with --output. */
  char * output_file;

  /** Whether to pretty-print. */
  bool pretty_print;

  /** CLI args. */
  int     argc;
  char ** argv;

  /** AppImage runtime path, if AppImage build. */
  char * appimage_runtime_path;

  /** Flag used to only show the RT priority
   * message once. */
  bool rt_priority_message_shown;

  /**
   * Queue for messages to be shown when the project
   * loads.
   */
  GAsyncQueue * project_load_message_queue;

  /** Currently opened bug report dialog. */
  BugReportDialogWidget * bug_report_dialog;

  guint project_autosave_source_id;
};

/**
 * Global variable, should be available to all files.
 */
extern ShitstudioApp * shitstudio_app;

/**
 * Creates the Shitstudio GApplication.
 *
 * This also initializes the Shitstudio struct.
 */
ShitstudioApp *
shitstudio_app_new (int argc, const char ** argv);

void
shitstudio_app_set_font_scale (ShitstudioApp * self, double font_scale);

/**
 * Handles the logic for checking for updates on
 * startup.
 */
void
shitstudio_app_check_for_updates (ShitstudioApp * self);

/**
 * Unlike the init thread, this will run in the main GTK thread. Do not put
 * expensive logic here.
 *
 * This should be ran after the expensive initialization has finished.
 */
int
shitstudio_app_prompt_for_project_func (ShitstudioApp * self);

/**
 * Returns a pointer to the global shitstudio_app.
 */
ShitstudioApp **
shitstudio_app_get (void);

/**
 * Shows the trial limitation error message.
 *
 * @return Whether the limit was reached.
 */
bool
shitstudio_app_check_and_show_trial_limit_error (ShitstudioApp * self);

void *
shitstudio_app_init_thread (ShitstudioApp * self);

/**
 * Install accelerator for an action.
 *
 * @memberof ShitstudioApp
 */
void
shitstudio_app_install_action_accel (
  ShitstudioApp *  self,
  const char * primary,
  const char * secondary,
  const char * action_name);

/**
 * @memberof ShitstudioApp
 */
char *
shitstudio_app_get_primary_accel_for_action (
  ShitstudioApp *  self,
  const char * action_name);

/**
 * To be used to exit Shitstudio using the "response" signal on a message dialog.
 */
void
shitstudio_exit_response_callback (AdwDialog * dialog, gpointer user_data);

/**
 * @}
 */

#endif /* __SHITSTUDIO_APP_H__ */
