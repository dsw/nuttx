/****************************************************************************
 * arch/risc-v/src/nrm/nrm_serial.c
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

#include <errno.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

#include <nuttx/arch.h>
#include <nuttx/irq.h>
#include <nuttx/serial/serial.h>

#include "riscv_internal.h"
#include "nrm_host.h"

#define NRM_CONSOLE_BUFSIZE 128

/* The host console has no UART hardware.  Transmission is synchronous.
 * Reception is deliberately disabled until a nonblocking host input
 * interface is available.
 */

static int nrm_setup(struct uart_dev_s *dev)
{
  return 0;
}

static void nrm_shutdown(struct uart_dev_s *dev)
{
}

static int nrm_attach(struct uart_dev_s *dev)
{
  return 0;
}

static void nrm_detach(struct uart_dev_s *dev)
{
}

static int nrm_ioctl(struct file *filep, int cmd, unsigned long arg)
{
  return -ENOTTY;
}

static int nrm_receive(struct uart_dev_s *dev, unsigned int *status)
{
  if (status != NULL)
    {
      *status = 0;
    }

  return 0;
}

static void nrm_rxint(struct uart_dev_s *dev, bool enable)
{
}

static bool nrm_rxavailable(struct uart_dev_s *dev)
{
  return false;
}

static void nrm_send(struct uart_dev_s *dev, int ch)
{
  up_putc(ch);
}

static void nrm_txint(struct uart_dev_s *dev, bool enable)
{
  irqstate_t flags;

  if (enable)
    {
      /* There is no TX interrupt.  Drain the transmit buffer directly,
       * as in the initial transmit kick of ordinary UART drivers.
       */

      flags = enter_critical_section();
      uart_xmitchars(dev);
      leave_critical_section(flags);
    }
}

static bool nrm_txready(struct uart_dev_s *dev)
{
  return true;
}

static bool nrm_txempty(struct uart_dev_s *dev)
{
  return true;
}

static const struct uart_ops_s g_nrm_uart_ops =
{
  .setup       = nrm_setup,
  .shutdown    = nrm_shutdown,
  .attach      = nrm_attach,
  .detach      = nrm_detach,
  .ioctl       = nrm_ioctl,
  .receive     = nrm_receive,
  .rxint       = nrm_rxint,
  .rxavailable = nrm_rxavailable,
  .send        = nrm_send,
  .txint       = nrm_txint,
  .txready     = nrm_txready,
  .txempty     = nrm_txempty,
};

static char g_nrm_rxbuffer[NRM_CONSOLE_BUFSIZE];
static char g_nrm_txbuffer[NRM_CONSOLE_BUFSIZE];

static uart_dev_t g_nrm_console =
{
  .isconsole = true,
  .recv =
  {
    .size   = sizeof(g_nrm_rxbuffer),
    .buffer = g_nrm_rxbuffer,
  },
  .xmit =
  {
    .size   = sizeof(g_nrm_txbuffer),
    .buffer = g_nrm_txbuffer,
  },
  .ops = &g_nrm_uart_ops,
};

void riscv_earlyserialinit(void)
{
}

void riscv_serialinit(void)
{
  if (uart_register("/dev/console", &g_nrm_console) < 0)
    {
      nrm_host_call(NRM_SYS_EXIT, 97, 0, 0);
      for (;;)
        {
        }
    }
}

void up_putc(int ch)
{
  unsigned char byte = (unsigned char)ch;

  /* Low-level diagnostic output is best effort. */

  nrm_host_call(NRM_SYS_WRITE, 1, (uintptr_t)&byte, 1);
}
