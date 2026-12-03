/* SPDX-FileCopyrightText: 2026 Red Hat, Inc.
 * SPDX-License-Identifier: LGPL-2.1-or-later */
#pragma once

#include_next <sys/mman.h>

#include "libglnx-config.h"

#if !HAVE_DECL_MEMFD_CREATE
#include <sys/syscall.h>
#include <unistd.h>

static inline int
memfd_create (const char  *name,
              unsigned int flags)
{
  return syscall (__NR_memfd_create, name, flags);
}
#endif
