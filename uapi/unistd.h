/* SPDX-FileCopyrightText: 2026 Red Hat, Inc.
 * SPDX-License-Identifier: LGPL-2.1-or-later */
#pragma once

#include_next <unistd.h>

#include "libglnx-config.h"

#include <sys/syscall.h>

#if !HAVE_DECL_COPY_FILE_RANGE
#include <sys/types.h>

static inline ssize_t
copy_file_range (int          fd_in,
                 loff_t      *off_in,
                 int          fd_out,
                 loff_t      *off_out,
                 size_t       len,
                 unsigned int flags)
{
  return syscall (__NR_copy_file_range, fd_in, off_in, fd_out, off_out, len, flags);
}
#endif

#if !HAVE_DECL_CLOSE_RANGE
#include <linux/close_range.h>

static inline int
close_range (unsigned int low,
             unsigned int high,
             int          flags)
{
  return syscall (__NR_close_range, low, high, flags);
}
#endif
