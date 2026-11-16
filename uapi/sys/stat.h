/* SPDX-FileCopyrightText: 2026 Red Hat, Inc.
 * SPDX-License-Identifier: LGPL-2.1-or-later */
#pragma once

#include_next <sys/stat.h>

#include "libglnx-config.h"

#if !HAVE_DECL_STATX
#include <sys/syscall.h>
#include <unistd.h>
#include <linux/stat.h>

static inline int
statx (int              dfd,
       const char      *filename,
       int              flags,
       unsigned int     mask,
       struct statx    *buf)
{
  return syscall (__NR_statx, dfd, filename, flags, mask, buf);
}
#endif
