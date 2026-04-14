/*
 * SPDX-FileCopyrightText: © 2021-2022 Alexandros Theodotou <alex@shitstudio.org>
 *
 * SPDX-License-Identifier: LicenseRef-ShitstudioLicense
 */

/**
 * \file
 *
 * Sort utils.
 */

#ifndef __UTILS_SORT_H__
#define __UTILS_SORT_H__

/**
 * @addtogroup utils
 *
 * @{
 */

/**
 * Alphabetical sort func.
 *
 * The arguments must be strings (char *).
 */
PURE int
sort_alphabetical_func (const void * a, const void * b);

/**
 * @}
 */
#endif
