/****************************************************************************
 * arch/risc-v/src/nrm/nrm_irq.c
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

/****************************************************************************
 * Included Files
 ****************************************************************************/

#include <nuttx/config.h>

#include <stdint.h>
#include <assert.h>

#include <nuttx/arch.h>
#include <nuttx/irq.h>

#include "riscv_internal.h"

/****************************************************************************
 * Public Functions
 ****************************************************************************/

void up_irqinitialize(void)
{
  /* Disable all interrupt sources before attaching exception handlers. */

  up_irq_save();
  WRITE_CSR(CSR_MIE, 0);

  riscv_exception_attach();

#ifndef CONFIG_SUPPRESS_INTERRUPTS
  riscv_color_intstack();
  up_irq_enable();
#endif
}

irqstate_t up_irq_enable(void)
{
  irqstate_t flags;

  /* Enable interrupts globally, without changing individual enables. */

  __asm__ __volatile__("csrrsi %0, mstatus, 8"
                       : "=r" (flags) : : "memory");
  return flags;
}

void up_enable_irq(int irq)
{
  if (irq == RISCV_IRQ_MTIMER)
    {
      SET_CSR(CSR_MIE, MIE_MTIE);
    }
  else
    {
      PANIC();
    }
}

void up_disable_irq(int irq)
{
  if (irq == RISCV_IRQ_MTIMER)
    {
      CLEAR_CSR(CSR_MIE, MIE_MTIE);
    }
  else
    {
      PANIC();
    }
}

void riscv_ack_irq(int irq)
{
  /* The timer handler acknowledges MTIP by updating mtimecmp.
   * There is no separate interrupt controller.
   */

  (void)irq;
}

void *riscv_dispatch_irq(uintptr_t vector, uintptr_t *regs)
{
  uintptr_t cause = vector & RISCV_IRQ_MASK;
  int irq;

  if ((vector & RISCV_IRQ_BIT) != 0)
    {
      /* NRM currently implements only machine timer interrupts. */

      if (cause != RISCV_IRQ_MTIMER - RISCV_IRQ_ASYNC)
        {
          PANIC();
          return regs;
        }

      irq = RISCV_IRQ_MTIMER;
    }
  else
    {
      if (cause > RISCV_MAX_EXCEPTION)
        {
          PANIC();
          return regs;
        }

      irq = (int)cause;
    }

  riscv_ack_irq(irq);
  return riscv_doirq(irq, regs);
}
