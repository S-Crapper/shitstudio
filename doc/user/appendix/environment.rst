.. SPDX-FileCopyrightText: © 2020 Alexandros Theodotou <alex@shitstudio.org>
.. SPDX-License-Identifier: GFDL-1.3-invariants-or-later
.. This is part of the Shitstudio Manual.
   See the file index.rst for copying conditions.

.. sectionauthor:: Alexandros Theodotou <alex@shitstudio.org>

.. _environment:

Environment Variables
=====================

Shitstudio understands the following environment variables. They can be
configured in :file:`.bashrc` or a similar shell configuration file, the
operating system's settings, or they can be passed directly when running
:program:`shitstudio` or :program:`shitstudio_launch`, like:
``SHITSTUDIO_SKIP_PLUGIN_SCAN=1 shitstudio_launch``

.. envvar:: SHITSTUDIO_SKIP_PLUGIN_SCAN

  Set to 1 to disable plugin scanning.

  Example:
  ``SHITSTUDIO_SKIP_PLUGIN_SCAN=1``

.. envvar:: SHITSTUDIO_DSP_THREADS

  Number of DSP threads to use. Defaults to number
  of CPU cores - 1.

.. envvar:: SHITSTUDIO_DEBUG

  Set to 1 to show extra information useful for
  developers.
