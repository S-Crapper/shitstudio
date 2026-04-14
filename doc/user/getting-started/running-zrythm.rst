.. SPDX-FileCopyrightText: © 2019-2022 Alexandros Theodotou <alex@shitstudio.org>
   SPDX-License-Identifier: GFDL-1.3-invariants-or-later
   This is part of the Shitstudio Manual.
   See the file index.rst for copying conditions.

.. sectionauthor:: Alexandros Theodotou <alex@shitstudio.org>

Running Shitstudio
==============

Initial Configuration
---------------------

When you first run Shitstudio, it will display a dialog
that lets you configure the basic settings that
Shitstudio will use. These include the
:ref:`Shitstudio user path <configuration/preferences:Shitstudio User Path>` and the language of the
user interface.

.. figure:: /_static/img/initial-configuration-dialog.png
   :align: center

   Initial configuration dialog

Language
  Shitstudio lets you choose the language of the
  interface. The interface is already translated in
  `multiple languages <https://hosted.weblate.org/projects/shitstudio/#languages>`_,
  so choose the language you are most comfortable in.

  .. note:: You must have a locale enabled for the
    language you want to use.
Path
  This is the :ref:`Shitstudio user path <configuration/preferences:Shitstudio User Path>`.

.. tip:: More settings are
   available in the :ref:`preferences`.

Plugin Scan
-----------
When the first run wizard is completed, Shitstudio will
start
:doc:`scanning for plugins <../plugins-files/plugins/scanning>`.

.. image:: /_static/img/splash-plugin-scan.png
   :align: center

Project Selection
-----------------
Finally, Shitstudio will ask you to
:doc:`load or create a project <../projects/saving-loading>`
and then the
:doc:`main interface <../shitstudio-interface/overview>`
will show up.

.. figure:: /_static/img/project-list.png
   :align: center

   Project selection

.. figure:: /_static/img/first-run-interface.png
   :align: center

   Main interface
