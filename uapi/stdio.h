/* SPDX-FileCopyrightText: 2026 Red Hat, Inc.
 * SPDX-License-Identifier: LGPL-2.1-or-later */
#pragma once

#include_next <stdio.h>

#include "libglnx-config.h"

#if !HAVE_DECL_RENAMEAT2
#include <sys/syscall.h>
#include <unistd.h>
#include <linux/fs.h>

static inline int
renameat2 (int          oldfd,
           const char  *oldname,
           int          newfd,
           const char  *newname,
           unsigned int flags)
{
  return syscall (__NR_renameat2, oldfd, oldname, newfd, newname, flags);
}
#endif
