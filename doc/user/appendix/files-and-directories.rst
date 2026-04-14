.. SPDX-FileCopyrightText: © 2019 Alexandros Theodotou <alex@shitstudio.org>
.. SPDX-License-Identifier: GFDL-1.3-invariants-or-later
.. This is part of the Shitstudio Manual.
   See the file index.rst for copying conditions.

Files and Directories
=====================

User path
---------
When Shitstudio is launched for the first time, it will
also ask you to select a directory for saving your
user data. See :ref:`Shitstudio user path <configuration/preferences:Shitstudio User Path>` for details.

Installed Files
---------------
When Shitstudio is installed, it installs the following
files by default.

Desktop Entry
~~~~~~~~~~~~~
A `freedesktop-compliant configuration file <https://specifications.freedesktop.org/desktop-entry-spec/desktop-entry-spec-latest.html>`_
that describes how a particular program should be
launched, how it appears in menus, etc. This is
normally installed at
:file:`/usr/share/applications/shitstudio.desktop`.

GLib Schema
~~~~~~~~~~~
This file contains the schema for user
configurations. It is normally installed at
:file:`/usr/share/glib-2.0/schemas/org.shitstudio.Shitstudio.gschema.xml`.

Desktop Icon
~~~~~~~~~~~~
This is used by the desktop environment. Normally
installed at
:file:`/usr/share/icons/hicolor/scalable/apps/shitstudio.svg`.

Localization Files
~~~~~~~~~~~~~~~~~~
Localization files are installed under
:file:`/usr/share/locale`. For example,
:file:`/usr/share/locale/ko/LC_MESSAGES/shitstudio.mo`
for Korean.

Samples
~~~~~~~
Default audio samples used by Shitstudio (such as the
metronome). Normally installed under
:file:`/usr/share/shitstudio/samples`.

Fonts
~~~~~
Unless your distribution provides packages for the
required fonts, fonts required by Shitstudio will
normally be installed under
:file:`/usr/share/fonts/shitstudio`.

GtkSourceView Stylesheets
~~~~~~~~~~~~~~~~~~~~~~~~~
Shitstudio will install CSS stylesheets to be used by
some text input widgets under
:file:`/usr/share/shitstudio/sourceview-styles`.

Themes
~~~~~~
Default themes (including icon themes) will
normally be installed under
:file:`/usr/share/shitstudio/themes`.

.. hint:: Shitstudio provides ways to override some of
   these files with user-specified files in the
   :ref:`Shitstudio user path <configuration/preferences:Shitstudio User Path>`. See
   :ref:`theming/intro:Theming` for details.

User Files
----------
Cached Plugin Descriptors
~~~~~~~~~~~~~~~~~~~~~~~~~
Plugin descriptor cache for faster scanning.
This is found at
:file:`cached_plugin_descriptors.yaml` under the
:ref:`Shitstudio user path <configuration/preferences:Shitstudio User Path>`.

Plugin Collections
~~~~~~~~~~~~~~~~~~
This file contains your plugin collections.
It is found at
:file:`plugin_collections.yaml` under the
:ref:`Shitstudio user path <configuration/preferences:Shitstudio User Path>`.

Plugin Settings
~~~~~~~~~~~~~~~
Located at :file:`plugin-settings.yaml` under the
:ref:`Shitstudio user path <configuration/preferences:Shitstudio User Path>`, this is a collection of
per-plugin settings, such as whether to open the
plugin with :term:`Carla`, the
:ref:`bridge mode <plugins-files/plugins/plugin-window:Bridging>`
to use and whether to use a
:ref:`generic UI <plugins-files/plugins/plugin-window:Generic UIs>`.

.. note:: This file is generated and maintained automatically by Shitstudio and
   users are not expected to edit it.

Log File
--------
Shitstudio will write to a log file on each run inside
the :file:`log` subdirectory under the
:ref:`Shitstudio user path <configuration/preferences:Shitstudio User Path>`. The filename will contain
the current date and time, for example
:file:`log_2020-06-26_15-34-19.log`.

This log file is useful for debugging crashes and
other problems.
