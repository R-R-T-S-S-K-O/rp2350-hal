/*
 * SPDX-License-Identifier: MPL-2.0
 *
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at https://mozilla.org/MPL/2.0/.
 */

/**
 * @file gpios_hw.h
 * @brief RP2350 GPIO, pad, reset, and SIO hardware register definitions.
 *
 * Centralizes base addresses, atomic CLR/SET aliases, register offsets,
 * strides, default UART0/UART1 pin numbers, PADS_BANK0 bitmasks, and
 * IO_BANK0 GPIO_CTRL mux masks/selectors verified against RP2350.svd.
 * Note: RESETS symbols marked FIXME may overlap with uart_hw.h.
 */
#ifndef GPIOS_HW_H
#define GPIOS_HW_H

/* APB Peripherals Base Addresses */
#define IO_BANK0_BASE_ADDR              (0x40028000UL)
#define IO_QSPI_BASE_ADDR               (0x40030000UL)
#define PADS_BANK0_BASE_ADDR            (0x40038000UL)
#define PADS_QSPI_BASE_ADDR             (0x40040000UL)
#define RESETS_BASE_ADDR                (0x40020000UL) /* FIXME: Possible duplicated in uart_hw.h */

/* Core-local Peripheral Base Address */
#define SIO_BASE_ADDR                   (0xD0000000UL)

/* Atomic Alias Offsets */
#define ATOMIC_SET_OFFSET               (0x00002000UL)
#define ATOMIC_CLR_OFFSET               (0x00003000UL)

/* Resets Register Offsets */
#define RESETS_RESET_OFFSET             (0x00000000UL) /* FIXME: Possible duplicated in uart_hw.h */
#define RESETS_RESET_DONE_OFFSET        (0x00000008UL) /* FIXME: Possible duplicated in uart_hw.h */

/* GPIO Register Offsets */
#define IO_BANK0_GPIO0_CTRL_OFFSET      (0x00000004UL)
#define IO_BANK0_GPIO_STRIDE            (0x00000008UL)

#define PADS_BANK0_GPIO0_OFFSET         (0x00000004UL)
#define PADS_BANK0_GPIO_STRIDE          (0x00000004UL)

/* SIO GPIO Register Offsets (for GPIO 0-31) */
#define SIO_GPIO_IN_OFFSET              (0x00000004UL)
#define SIO_GPIO_OUT_SET_OFFSET         (0x00000018UL)
#define SIO_GPIO_OUT_CLR_OFFSET         (0x00000020UL)
#define SIO_GPIO_OUT_XOR_OFFSET         (0x00000028UL)
#define SIO_GPIO_OE_SET_OFFSET          (0x00000038UL)
#define SIO_GPIO_OE_CLR_OFFSET          (0x00000040UL)

/* Resets Registers */
#define RESETS_RESET                    (RESETS_BASE_ADDR + RESETS_RESET_OFFSET)
#define RESETS_RESET_DONE               (RESETS_BASE_ADDR + RESETS_RESET_DONE_OFFSET)
#define RESET_IO_BANK0                  (1UL << 6)
#define RESET_PADS_BANK0                (1UL << 9)

/* GPIO Register Macros (for pins 0-31) */
#define IO_GPIO_CTRL(n)                 (IO_BANK0_BASE_ADDR + IO_BANK0_GPIO0_CTRL_OFFSET + ((unsigned long)(n) * IO_BANK0_GPIO_STRIDE))
#define PADS_GPIO(n)                    (PADS_BANK0_BASE_ADDR + PADS_BANK0_GPIO0_OFFSET + ((unsigned long)(n) * PADS_BANK0_GPIO_STRIDE))

/* SIO Registers */
#define SIO_GPIO_IN                     (SIO_BASE_ADDR + SIO_GPIO_IN_OFFSET)
#define SIO_GPIO_OUT_SET                (SIO_BASE_ADDR + SIO_GPIO_OUT_SET_OFFSET)
#define SIO_GPIO_OUT_CLR                (SIO_BASE_ADDR + SIO_GPIO_OUT_CLR_OFFSET)
#define SIO_GPIO_OUT_XOR                (SIO_BASE_ADDR + SIO_GPIO_OUT_XOR_OFFSET)
#define SIO_GPIO_OE_SET                 (SIO_BASE_ADDR + SIO_GPIO_OE_SET_OFFSET)
#define SIO_GPIO_OE_CLR                 (SIO_BASE_ADDR + SIO_GPIO_OE_CLR_OFFSET)

/* Default UART Pins (RP2350) */
#define GPIO_UART0_TX_PIN               (0U)
#define GPIO_UART0_RX_PIN               (1U)
#define GPIO_UART1_TX_PIN               (4U)
#define GPIO_UART1_RX_PIN               (5U)

/* PADS_BANK0 GPIO Bitmasks (verified against RP2350.svd) */
#define PADS_GPIO_ISO_BIT               (1UL << 8)
#define PADS_GPIO_OD_BIT                (1UL << 7)
#define PADS_GPIO_IE_BIT                (1UL << 6)
#define PADS_GPIO_PUE_BIT               (1UL << 3)
#define PADS_GPIO_PDE_BIT               (1UL << 2)

/* IO_BANK0 GPIO_CTRL Bitmasks & Shifts (verified against RP2350.svd) */
#define IO_CTRL_FUNCSEL_MASK            (0x1FUL)
#define IO_CTRL_FUNCSEL_SHIFT           (0U)
#define IO_CTRL_OUTOVER_MASK            (0x3UL << 12)
#define IO_CTRL_OEOVER_MASK             (0x3UL << 14)
#define IO_CTRL_INOVER_MASK             (0x3UL << 16)
#define IO_CTRL_IRQOVER_MASK            (0x3UL << 28)

/* FUNCSEL Values (verified against RP2350.svd: uart0/uart1 TX & RX = 2) */
#define IO_CTRL_FUNCSEL_UART0_RX        (2UL)
#define IO_CTRL_FUNCSEL_UART0_TX        (2UL)
#define IO_CTRL_FUNCSEL_UART1_TX        (2UL)
#define IO_CTRL_FUNCSEL_UART1_RX        (2UL)

#endif /* GPIOS_HW_H */