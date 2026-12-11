/****************************************************************************
 * arch/risc-v/src/nrm/nrm_timerisr.c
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
#include <stddef.h>
#include <assert.h>

#include <nuttx/arch.h>
#include <nuttx/irq.h>

#include "riscv_internal.h"

/****************************************************************************
 * Pre-processor Definitions
 ****************************************************************************/

#define NRM_MTIME       0x000000006000bff8UL
#define NRM_MTIMECMP    0x0000000060004000UL

/* Nominal timebase for the software simulator. */

#define NRM_MTIME_HZ    1000000ULL
#define NRM_TICK_CYCLES (NRM_MTIME_HZ * CONFIG_USEC_PER_TICK / 1000000ULL)

#if NRM_TICK_CYCLES == 0
#  error "NRM timer period must be at least one cycle"
#endif

/****************************************************************************
 * Private Functions
 ****************************************************************************/

static int nrm_timer_interrupt(int irq, void *context, void *arg) {
  uint64_t deadline = getreg64(NRM_MTIMECMP);

  /* Ignore a stale interrupt if the comparison is no longer satisfied. */

  if (getreg64(NRM_MTIME) < deadline) {
    return 0;
  }

  /* Advance the previous deadline, not the current time.  If multiple
   * periods have elapsed, the interrupt remains pending and subsequent
   * handler invocations account for the remaining ticks.
   */

  putreg64(deadline + NRM_TICK_CYCLES, NRM_MTIMECMP);
  nxsched_process_timer();

  return 0;
}

/****************************************************************************
 * Public Functions
 ****************************************************************************/

void up_timer_initialize(void) {
  irqstate_t flags;
  int ret;

  flags = up_irq_save();
  up_disable_irq(RISCV_IRQ_MTIMER);
  putreg64(UINT64_MAX, NRM_MTIMECMP);

  ret = irq_attach(RISCV_IRQ_MTIMER, nrm_timer_interrupt, NULL);
  if (ret < 0) {
    PANIC();
    up_irq_restore(flags);
    return;
  }

  putreg64(getreg64(NRM_MTIME) + NRM_TICK_CYCLES, NRM_MTIMECMP);
  up_enable_irq(RISCV_IRQ_MTIMER);
  up_irq_restore(flags);
}
