/****************************************************************************
 * arch/risc-v/src/nrm/nrm_head.S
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

  .section .text.nrm_start, "ax", @progbits
  .balign 4
  .global __start
  .type   __start, @function

__start:

  /* The NRM ELF loader has already established SP, data and BSS. */

  csrci mstatus, 8
  csrw  mie, zero

  /* Initialize GP before any potentially relaxed address references. */

  .option push
  .option norelax
  la    gp, __global_pointer$
  .option pop

  /* Install the common direct-mode exception entry point. */

  la    t0, __trap_vec
  csrw  mtvec, t0

  /* The existing stack becomes the idle thread stack. */

  la    t0, g_idle_topstack
  sd    sp, 0(t0)

  call  nx_start

  /* nx_start is not expected to return. */

1:
  j     1b

  .size __start, .-__start

  .global _init
  .global _fini

_init:
_fini:
  ret
