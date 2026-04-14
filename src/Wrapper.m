// SPDX-FileCopyrightText: © 2019 Alexandros Theodotou <alex@shitstudio.org>
// SPDX-License-Identifier: LicenseRef-ShitstudioLicense

#include <Cocoa/Cocoa.h>
void show_on_top(void) {
    [NSApp activateIgnoringOtherApps:YES];
}
