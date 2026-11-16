/* SPDX-FileCopyrightText: 2026 Red Hat, Inc.
 * SPDX-License-Identifier: LGPL-2.1-or-later */
#pragma once

#include_next <fcntl.h>

#include "libglnx-config.h"

#if !HAVE_DECL_NAME_TO_HANDLE_AT
#include <sys/syscall.h>
#include <unistd.h>
#include <linux/fs.h>

static inline int
name_to_handle_at (int                 fd,
                   const char         *name,
                   struct file_handle *handle,
                   int                *mnt_id,
                   int                 flags)
{
  return syscall (__NR_name_to_handle_at, fd, name, handle, mnt_id, flags);
}
#endif

#if !HAVE_DECL_OPENAT2
#include <sys/syscall.h>
#include <unistd.h>
#include <linux/openat2.h>

static inline int
openat2 (int                    dfd,
         const char            *filename,
         const struct open_how *how,
         size_t                 size)
{
  return syscall (__NR_openat2, dfd, filename, how, size);
}
#endif
