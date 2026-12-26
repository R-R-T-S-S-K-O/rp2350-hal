/*
 * SPDX-License-Identifier: MPL-2.0
 *
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at https://mozilla.org/MPL/2.0/.
 */

#ifndef RP2350_HAL_H
#define RP2350_HAL_H

#ifdef __cplusplus
extern "C" {
#endif

#include "uart/uart.h"
#include "uart/uart_hw.h"

uint32_t rp2350_hal_version(void);

#if defined(__riscv)
    /* RISCV files inclusion*/
#elif defined(__arm__) || defined(__aarch64__)
    /* ARM files inclusion*/
#else 
    #error "Compiling architecture not supported"
#endif

#ifdef __cplusplus
}
#endif

#endif // RP2350_HAL_H
