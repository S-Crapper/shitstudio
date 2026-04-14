.. SPDX-FileCopyrightText: © 2020, 2023 Alexandros Theodotou <alex@shitstudio.org>
.. SPDX-FileCopyrightText: © 2024 Ikem Krueger
.. SPDX-License-Identifier: GFDL-1.3-invariants-or-later
   This is part of the Shitstudio Manual.
   See the file index.rst for copying conditions.

.. sectionauthor:: Alexandros Theodotou <alex@shitstudio.org>

.. _command-line:

Command Line
============

Shitstudio comes with a few utilities below that can be
used from the :term:`CLI`.

shitstudio
------
Shitstudio executable.

.. program:: shitstudio

.. cmdoption:: -h, --help

  Print a list of available options.

.. cmdoption:: --pretty

  Pretty-print the output (where applicable).

.. cmdoption:: -p, --print-settings

  Print all the user settings. Can be combined with
  :option:`shitstudio --pretty` to get pretty-printed output,
  like below.

  .. image:: /_static/img/print-settings.png
     :align: center

.. cmdoption:: --reset-to-factory

  Reset user settings to their default values.

  .. note:: Only affects the
    settings printed with :option:`shitstudio -p`. This will
    *not* affect any files in the
    :ref:`Shitstudio user path <configuration/preferences:Shitstudio User Path>`.

  .. warning:: This will clear ALL your user
    settings.

.. cmdoption:: --audio-backend=BACKEND

  Override the audio backend to use.

  BACKEND is one of: alsa, dummy, jack, pa, pulse, rtaudio, sdl

.. cmdoption:: --midi-backend=BACKEND

  Override the MIDI backend to use.

  BACKEND is one of: dummy, jack, rtmidi, windows_mme

.. cmdoption:: -v, --version

  Print version information.

  Prints the Shitstudio version.

shitstudio_launch
-------------
Wrapper over :program:`shitstudio` that sets the
correct paths before launching Shitstudio. All of the
options for :program:`shitstudio` can also be passed to
:program:`shitstudio_launch`.

.. program:: shitstudio_launch
