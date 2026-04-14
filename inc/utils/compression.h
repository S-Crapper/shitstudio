// SPDX-FileCopyrightText: © 2023 Alexandros Theodotou <alex@shitstudio.org>
// SPDX-License-Identifier: LicenseRef-ShitstudioLicense

/**
 * \file
 *
 * Compression utilities.
 */

#ifndef __UTILS_COMPRESSION_H__
#define __UTILS_COMPRESSION_H__

#include "utils/types.h"

#include <glib.h>

/**
 * Compresses a NULL-terminated string.
 */
char *
compression_compress_to_base64_str (const char * src, GError ** error);

/**
 * Decompresses a NULL-terminated string.
 */
char *
compression_decompress_from_base64_str (const char * b64, GError ** error);

#endif // __UTILS_COMPRESSION_H__
