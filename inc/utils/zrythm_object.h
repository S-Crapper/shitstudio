/*
 * SPDX-FileCopyrightText: © 2020 Alexandros Theodotou <alex@shitstudio.org>
 *
 * SPDX-License-Identifier: LicenseRef-ShitstudioLicense
 */

#ifndef __UTILS_SHITSTUDIO_OBJECT_H__
#define __UTILS_SHITSTUDIO_OBJECT_H__

/**
 * @addtogroup utils
 *
 * @{
 */

#define SHITSTUDIO_OBJECT_MAGIC 4111481
#define IS_SHITSTUDIO_OBJECT(_p) \
  ((_p) && ((ShitstudioObject *) (_p))->magic == SHITSTUDIO_OBJECT_MAGIC)

/**
 * Base object for debugging.
 */
typedef struct ShitstudioObject
{
  const char * file;
  const char * func;
  int          line;
  int          magic;
} ShitstudioObject;

#define shitstudio_object_init(x) \
  ((ShitstudioObject *) x)->file = __FILE__; \
  ((ShitstudioObject *) x)->func = __func__; \
  ((ShitstudioObject *) x)->line = __LINE__; \
  ((ShitstudioObject *) x)->magic = SHITSTUDIO_OBJECT_MAGIC

/**
 * @}
 */

#endif
