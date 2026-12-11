/****************************************************************************
 * arch/risc-v/src/nrm/nrm_allocateheap.c
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * Licensed to the Apache Software Foundation (ASF) under one or more
 * contributor license agreements.  See the NOTICE file distributed with
 * this work for additional information regarding copyright ownership.  The
 * ASF licenses this file to you under the Apache License, Version 2.0 (the
 * "License"); you may not use this file except in compliance with the
 * License.  You may obtain a copy of the License at
 *
 *   http://www.apache.org/licenses/LICENSE-2.0
 *
 * Unless required by applicable law or agreed to in writing, software
 * distributed under the License is distributed on an "AS IS" BASIS, WITHOUT
 * WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.  See the
 * License for the specific language governing permissions and limitations
 * under the License.
 *
 ****************************************************************************/

#include <nuttx/config.h>
#include <nuttx/arch.h>
#include <nuttx/irq.h>
#include <stdint.h>
#include <stddef.h>

#include "nrm_host.h"

#define NRM_HEAP_SIZE (16ul * 1024ul * 1024ul)
#define NRM_HEAP_ALIGN 16ul

void up_allocate_heap(void **heap_start, size_t *heap_size)
{
  uintptr_t base = nrm_host_call(NRM_SYS_BRK, 0, 0, 0);
  uintptr_t start;
  uintptr_t end;

  if (base == 0 || base > UINTPTR_MAX - (NRM_HEAP_ALIGN - 1))
    {
      goto fail;
    }

  start = (base + NRM_HEAP_ALIGN - 1) & ~(NRM_HEAP_ALIGN - 1);
  if (start > UINTPTR_MAX - NRM_HEAP_SIZE)
    {
      goto fail;
    }

  end = start + NRM_HEAP_SIZE;
  if (nrm_host_call(NRM_SYS_BRK, end, 0, 0) != end)
    {
      goto fail;
    }

  *heap_start = (void *)start;
  *heap_size = NRM_HEAP_SIZE;
  return;

fail:
  /* The console is not available yet.  Report failure to the host. */

  nrm_host_call(NRM_SYS_EXIT, 98, 0, 0);
  for (;;)
    {
    }
}
