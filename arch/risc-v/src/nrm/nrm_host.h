/****************************************************************************
 * arch/risc-v/src/nrm/nrm_host.h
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

#ifndef __ARCH_RISCV_SRC_NRM_NRM_HOST_H
#define __ARCH_RISCV_SRC_NRM_NRM_HOST_H

#include <stdint.h>

#define NRM_SYS_WRITE 64ul
#define NRM_SYS_EXIT  93ul
#define NRM_SYS_BRK   214ul

uintptr_t nrm_host_call(uintptr_t number, uintptr_t arg0,
                        uintptr_t arg1, uintptr_t arg2);

#endif
