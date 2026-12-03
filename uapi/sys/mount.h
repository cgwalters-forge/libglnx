/* SPDX-FileCopyrightText: 2026 Red Hat, Inc.
 * SPDX-License-Identifier: LGPL-2.1-or-later
 *
 * Override for <sys/mount.h>: glibc's sys/mount.h cannot be included
 * alongside linux/mount.h because the kernel header defines MS_* as
 * macros which conflict with glibc's MS_* enum members. Following
 * systemd's approach, skip glibc's header entirely, include the vendored
 * kernel headers directly, and provide the few glibc-only definitions
 * ourselves. */
#pragma once

#include <linux/fs.h>
#include <linux/mount.h>

#include "libglnx-config.h"

/* Possible value for FLAGS parameter of `umount2'. */
enum
{
  MNT_FORCE = 1,
#define MNT_FORCE MNT_FORCE
  MNT_DETACH = 2,
#define MNT_DETACH MNT_DETACH
  MNT_EXPIRE = 4,
#define MNT_EXPIRE MNT_EXPIRE
  UMOUNT_NOFOLLOW = 8
#define UMOUNT_NOFOLLOW UMOUNT_NOFOLLOW
};

extern int mount (const char *source, const char *target,
                  const char *filesystemtype, unsigned long int mountflags,
                  const void *data);
extern int umount (const char *target);
extern int umount2 (const char *target, int flags);

#include <sys/syscall.h>
#include <unistd.h>

static inline int
open_tree (int          dfd,
           const char  *filename,
           unsigned int flags)
{
  return syscall (__NR_open_tree, dfd, filename, flags);
}
