/**
 * @file uart_hw.h
 * @brief Memory map definitions and low-level register addresses/bitmasks for the RP2350 UART.
 */

#ifndef UART_HW_H
#define UART_HW_H

#include <stdint.h>

/* Peripheral Base Addresses */
#define UART0_BASE_ADDR             (0x40070000UL)
#define UART1_BASE_ADDR             (0x40078000UL)
#define RESETS_BASE_ADDR            (0x40020000UL)
#define IO_BANK0_BASE_ADDR          (0x40028000UL)
#define PADS_BANK0_BASE_ADDR        (0x40038000UL)
#define CLOCKS_BASE_ADDR            (0x40010000UL)

/* Atomic Register Alias Offsets */
#define RESETS_CLR_OFFSET           (0x3000UL)

/* RESETS Registers & Bitmasks */
#define RESETS_RESET_OFFSET         (0x00000000UL)
#define RESETS_RESET_DONE_OFFSET    (0x00000008UL)

#define IO_BANK0_RESET_MASK         (1UL << 6)
#define PADS_BANK0_RESET_MASK       (1UL << 9)
#define UART0_RESET_MASK            (1UL << 26)
#define UART1_RESET_MASK            (1UL << 27)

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

/* IO_BANK0 & PADS_BANK0 Offsets, Shifts & Bitmasks */
#define IO_BANK0_GPIO_CTRL_BASE     (0x00000004UL)
#define IO_BANK0_GPIO_CTRL_STRIDE   (0x00000008UL)
#define IO_BANK0_FUNCSEL_POS        (0U)
#define IO_BANK0_FUNCSEL_MASK       (0x0000001FUL)
#define IO_BANK0_FUNCSEL_UART       (2UL)

#define PADS_BANK0_GPIO_BASE        (0x00000004UL)
#define PADS_BANK0_GPIO_STRIDE      (0x00000004UL)
#define PADS_BANK0_IE_MASK          (1UL << 6)
#define PADS_BANK0_OD_MASK          (1UL << 7)
#define PADS_BANK0_ISO_MASK         (1UL << 8)

/* UART Register Offsets */
#define UARTDR_OFFSET               (0x00000000UL)
#define UARTFR_OFFSET               (0x00000018UL)
#define UARTIBRD_OFFSET             (0x00000024UL)
#define UARTFBRD_OFFSET             (0x00000028UL)
#define UARTLCR_H_OFFSET            (0x0000002CUL)
#define UARTCR_OFFSET               (0x00000030UL)
#define UARTDMACR_OFFSET            (0x00000048UL)

/* UART Bitmasks & Constants */

/* UARTDR: Data Register */
#define UARTDR_DATA_MASK            (0x000000FFUL)
#define UARTDR_FE_MASK              (1UL << 8)
#define UARTDR_PE_MASK              (1UL << 9)
#define UARTDR_BE_MASK              (1UL << 10)
#define UARTDR_OE_MASK              (1UL << 11)

/* UARTFR: Flag Register */
#define UARTFR_BUSY_MASK            (1UL << 3)
#define UARTFR_RXFE_MASK            (1UL << 4)
#define UARTFR_TXFF_MASK            (1UL << 5)
#define UARTFR_RXFF_MASK            (1UL << 6)
#define UARTFR_TXFE_MASK            (1UL << 7)

/* UARTIBRD / UARTFBRD: Baud Rate Divisors */
#define UARTIBRD_DIVINT_MASK        (0x0000FFFFUL)
#define UARTFBRD_DIVFRAC_MASK       (0x0000003FUL)

/* UARTLCR_H: Line Control Register */
#define UARTLCR_H_PEN_MASK          (1UL << 1)
#define UARTLCR_H_EPS_MASK          (1UL << 2)
#define UARTLCR_H_STP2_MASK         (1UL << 3)
#define UARTLCR_H_FEN_MASK          (1UL << 4)
#define UARTLCR_H_WLEN_POS          (5U)
#define UARTLCR_H_WLEN_MASK         (0x3UL << UARTLCR_H_WLEN_POS)
#define UARTLCR_H_WLEN_8BIT         (0x3UL << UARTLCR_H_WLEN_POS)

/* UARTCR: Control Register */
#define UARTCR_UARTEN_MASK          (1UL << 0)
#define UARTCR_TXE_MASK             (1UL << 8)
#define UARTCR_RXE_MASK             (1UL << 9)

#endif /* UART_HW_H */