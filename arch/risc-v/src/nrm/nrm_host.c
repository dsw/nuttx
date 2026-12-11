/****************************************************************************
 * arch/risc-v/src/nrm/nrm_host.c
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

#include "nrm_host.h"

/* Host calls temporarily select host ECALL semantics.  Keep interrupts
 * disabled until the original ECALL selection has been restored.
 */

uintptr_t nrm_host_call(uintptr_t number, uintptr_t arg0,
                        uintptr_t arg1, uintptr_t arg2)
{
  register uintptr_t a0 asm("a0") = arg0;
  register uintptr_t a1 asm("a1") = arg1;
  register uintptr_t a2 asm("a2") = arg2;
  register uintptr_t a7 asm("a7") = number;
  uintptr_t saved;
  irqstate_t flags = up_irq_save();

  asm volatile
    (
      "csrrsi %0, 0x8c0, 1\n"
      "ecall\n"
      "csrw 0x8c0, %0\n"
      : "=&r" (saved), "+r" (a0), "+r" (a1), "+r" (a2), "+r" (a7)
      :
      : "memory"
    );

  up_irq_restore(flags);
  return a0;
}
