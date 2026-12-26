/*
 * SPDX-License-Identifier: MPL-2.0
 *
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at https://mozilla.org/MPL/2.0/.
 */

/**
 * @file uart_hw.h
 * @brief RP2350 PL011 UART0/UART1 hardware register offsets and bitmasks.
 */

#ifndef UART_HW_H
#define UART_HW_H

#include <stdint.h>

/* Peripheral Base Addresses (verified against RP2350.svd) */
#define UART0_BASE_ADDR                 (0x40070000UL)
#define UART1_BASE_ADDR                 (0x40078000UL)
#define RESETS_BASE_ADDR                (0x40020000UL) /* FIXME: duplicate with gpios_hw.h */
#define CLOCKS_BASE_ADDR                (0x40010000UL) /* FIXME: duplicate with clocks_hw.h */

/* Atomic Register Alias Offsets */
#define RESETS_CLR_OFFSET               (0x3000UL)

/* RESETS Registers & Bitmasks */
#define RESETS_RESET_OFFSET             (0x00000000UL)
#define RESETS_RESET_DONE_OFFSET        (0x00000008UL)

#define UART0_RESET_MASK                (1UL << 26)
#define UART1_RESET_MASK                (1UL << 27)

/* Clocks Register & Bitmask */
#define CLK_PERI_CTRL_OFFSET        (0x00000048UL)
#define CLK_PERI_DIV_OFFSET         (0x0000004CUL)
#define CLK_PERI_SELECTED_OFFSET    (0x00000050UL)

#define CLK_PERI_AUXSRC_POS         (5U)
#define CLK_PERI_AUXSRC_MASK        (0x7UL << CLK_PERI_AUXSRC_POS)
#define CLK_PERI_KILL_BIT           (1UL << 10)
#define CLK_PERI_ENABLE_BIT         (1UL << 11)
#define CLK_PERI_ENABLED_BIT        (1UL << 28)

#define CLK_PERI_DIV_INT_POS        (16U)
#define CLK_PERI_DIV_INT_MASK       (0x3UL << CLK_PERI_DIV_INT_POS)

/* PL011 Register Offsets (verified against RP2350.svd) */
#define UART_DR_OFFSET                  (0x00000000UL)
#define UART_FR_OFFSET                  (0x00000018UL)
#define UART_IBRD_OFFSET                (0x00000024UL)
#define UART_FBRD_OFFSET                (0x00000028UL)
#define UART_LCR_H_OFFSET               (0x0000002CUL)
#define UART_CR_OFFSET                  (0x00000030UL)
#define UART_IMSC_OFFSET                (0x00000038UL)
#define UART_ICR_OFFSET                 (0x00000044UL)
#define UART_DMACR_OFFSET               (0x00000048UL)

/* UARTDR Bitmasks & Shifts (verified against RP2350.svd) */
#define UART_DR_DATA_MASK               (0x000000FFUL)
#define UART_DR_FE_BIT                  (1UL << 8)
#define UART_DR_PE_BIT                  (1UL << 9)
#define UART_DR_BE_BIT                  (1UL << 10)
#define UART_DR_OE_BIT                  (1UL << 11)

/* UARTFR Bitmasks (verified against RP2350.svd) */
#define UART_FR_BUSY_BIT                (1UL << 3)
#define UART_FR_RXFE_BIT                (1UL << 4)
#define UART_FR_TXFF_BIT                (1UL << 5)
#define UART_FR_RXFF_BIT                (1UL << 6)
#define UART_FR_TXFE_BIT                (1UL << 7)

/* UARTIBRD / UARTFBRD Bitmasks (verified against RP2350.svd) */
#define UART_IBRD_DIVINT_MASK           (0x0000FFFFUL)
#define UART_FBRD_DIVFRAC_MASK          (0x0000003FUL)

/* UARTLCR_H Bitmasks & Shifts (verified against RP2350.svd) */
#define UART_LCR_H_BRK_BIT              (1UL << 0)
#define UART_LCR_H_PEN_BIT              (1UL << 1)
#define UART_LCR_H_EPS_BIT              (1UL << 2)
#define UART_LCR_H_STP2_BIT             (1UL << 3)
#define UART_LCR_H_FEN_BIT              (1UL << 4)
#define UART_LCR_H_WLEN_SHIFT           (5U)
#define UART_LCR_H_WLEN_MASK            (0x3UL << UART_LCR_H_WLEN_SHIFT)
#define UART_LCR_H_WLEN_8BIT            (0x3UL << UART_LCR_H_WLEN_SHIFT)
#define UART_LCR_H_SPS_BIT              (1UL << 7)

/* UARTCR Bitmasks (verified against RP2350.svd) */
#define UART_CR_UARTEN_BIT              (1UL << 0)
#define UART_CR_TXE_BIT                 (1UL << 8)
#define UART_CR_RXE_BIT                 (1UL << 9)

#endif /* UART_HW_H */