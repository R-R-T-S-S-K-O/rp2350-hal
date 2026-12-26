/*
 * SPDX-License-Identifier: MPL-2.0
 *
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at https://mozilla.org/MPL/2.0/.
 */

/**
 * @file clocks_hw.h
 * @brief RP2350 CLOCKS peripheral definitions for clk_peri.
 */
#ifndef CLOCKS_HW_H
#define CLOCKS_HW_H

#define CLOCKS_BASE_ADDR                (0x40010000UL)

/* Register Offsets (verified against RP2350.svd) */
#define CLK_PERI_CTRL_OFFSET            (0x00000048UL)
#define CLK_PERI_DIV_OFFSET             (0x0000004CUL)
#define CLK_PERI_SELECTED_OFFSET        (0x00000050UL)

#define CLK_PERI_CTRL_REG               (CLOCKS_BASE_ADDR + CLK_PERI_CTRL_OFFSET)
#define CLK_PERI_DIV_REG                (CLOCKS_BASE_ADDR + CLK_PERI_DIV_OFFSET)
#define CLK_PERI_SELECTED_REG           (CLOCKS_BASE_ADDR + CLK_PERI_SELECTED_OFFSET)

/* CLK_PERI_CTRL Bitmasks & Shifts */
#define CLK_PERI_CTRL_ENABLED_BIT       (1UL << 28)
#define CLK_PERI_CTRL_ENABLE_BIT        (1UL << 11)
#define CLK_PERI_CTRL_KILL_BIT          (1UL << 10)
#define CLK_PERI_CTRL_AUXSRC_MASK       (0x7UL << 5)
#define CLK_PERI_CTRL_AUXSRC_SHIFT      (5U)

/* CLK_PERI_DIV Bitmasks & Shifts */
#define CLK_PERI_DIV_INT_MASK           (0x3UL << 16)
#define CLK_PERI_DIV_INT_SHIFT          (16U)

/* CLK_PERI_SELECTED Bitmasks */
#define CLK_PERI_SELECTED_BIT           (1UL << 0)

/* CLK_PERI_CTRL AUXSRC Values (verified against RP2350.svd) */
#define CLK_PERI_AUXSRC_CLK_SYS         (0UL)
#define CLK_PERI_AUXSRC_PLL_SYS         (1UL)
#define CLK_PERI_AUXSRC_PLL_USB         (2UL)
#define CLK_PERI_AUXSRC_ROSC_PH         (3UL)
#define CLK_PERI_AUXSRC_XOSC            (4UL)
#define CLK_PERI_AUXSRC_GPIN0           (5UL)
#define CLK_PERI_AUXSRC_GPIN1           (6UL)
#define CLK_PERI_AUXSRC_MAX             (6UL)

#endif /* CLOCKS_HW_H */