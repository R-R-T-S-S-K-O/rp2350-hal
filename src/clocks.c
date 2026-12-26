/*
 * SPDX-License-Identifier: MPL-2.0
 *
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at https://mozilla.org/MPL/2.0/.
 */

/**
 * @file clocks.c
 * @brief RP2350 clk_peri initialization with bounded readiness polling.
 */
#include <stdint.h>
#include "clocks/clocks.h"
#include "clocks/clocks_hw.h"

#define REG32(addr)                     (*(volatile uint32_t *)(uintptr_t)(addr))
#define CLOCKS_WAIT_MAX_POLLS           (1000000UL)

/** @brief Stops clk_peri, selects auxsrc with divide-by-1, and re-enables it with bounded polling. */
clocks_status_t clocks_enable_peri(uint32_t auxsrc)
{
    clocks_status_t status = CLOCKS_OK;
    uint32_t polls = 0UL;
    uint32_t ctrl = 0UL;

    if (auxsrc > CLK_PERI_AUXSRC_MAX) {
        status = CLOCKS_ERR_INVALID_ARG;
    } else {
        /* 1. Stop clk_peri cleanly (keep KILL untouched) and wait ENABLED == 0. */
        ctrl = REG32(CLK_PERI_CTRL_REG) & ~CLK_PERI_CTRL_ENABLED_BIT;
        ctrl &= ~CLK_PERI_CTRL_ENABLE_BIT;
        REG32(CLK_PERI_CTRL_REG) = ctrl;

        while (((REG32(CLK_PERI_CTRL_REG) & CLK_PERI_CTRL_ENABLED_BIT) != 0UL) &&
               (status == CLOCKS_OK)) {
            if (polls >= CLOCKS_WAIT_MAX_POLLS) {
                status = CLOCKS_ERR_ENABLE_TIMEOUT;
            } else {
                polls++;
                __asm__ volatile ("" ::: "memory");
            }
        }
    }

    if (status == CLOCKS_OK) {
        /* 2. Deassert KILL and switch AUXSRC while ENABLE is 0. */
        ctrl &= ~(CLK_PERI_CTRL_AUXSRC_MASK | CLK_PERI_CTRL_KILL_BIT);
        ctrl |= (auxsrc << CLK_PERI_CTRL_AUXSRC_SHIFT);
        REG32(CLK_PERI_CTRL_REG) = ctrl;

        /* Ensure divide-by-1 so peri_clk_hz matches the selected source. */
        REG32(CLK_PERI_DIV_REG) = (1UL << CLK_PERI_DIV_INT_SHIFT);

        /* 3. Enable clk_peri and wait ENABLED == 1. */
        ctrl |= CLK_PERI_CTRL_ENABLE_BIT;
        REG32(CLK_PERI_CTRL_REG) = ctrl;

        polls = 0UL;
        while (((REG32(CLK_PERI_CTRL_REG) & CLK_PERI_CTRL_ENABLED_BIT) == 0UL) &&
               (status == CLOCKS_OK)) {
            if (polls >= CLOCKS_WAIT_MAX_POLLS) {
                status = CLOCKS_ERR_ENABLE_TIMEOUT;
            } else {
                polls++;
                __asm__ volatile ("" ::: "memory");
            }
        }
    }

    return status;
}