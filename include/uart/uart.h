/*
 * SPDX-License-Identifier: MPL-2.0
 *
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at https://mozilla.org/MPL/2.0/.
 */

/**
 * @file uart.h
 * @brief Public API and status types for the RP2350 UART subsystem.
 */

#ifndef UART_H
#define UART_H

#include <stddef.h>
#include <stdint.h>

/** @brief RP2350 PL011 UART instance selector. */
typedef enum
{
    UART_ID_0 = 0,
    UART_ID_1 = 1
} uart_id_t;

/** @brief Status codes for UART reset operations. */
typedef enum
{
    RESETS_OK = 0,          /**< Reset release completed. */
    RESETS_ERR_TIMEOUT = 1  /**< Reset release timed out. */
} resets_status_t;

/** @brief Status codes for UART initialization and TX operations. */
typedef enum
{
    UART_OK = 0,             /**< Operation succeeded. */
    RESET_TIMEOUT = 1,       /**< Reset release timed out. */
    UART_ERR_CLOCK = 2,      /**< clk_peri enable timed out. */
    UART_ERR_GPIO = 3,       /**< GPIO initialization timed out. */
    UART_ERR_TIMEOUT = 4,    /**< PL011 BUSY or TXFF polling timed out. */
    UART_ERR_INVALID_ARG = 5 /**< Invalid instance, pointer, clock, or baud rate. */
} uart_status_t;

/** @brief Releases UART0 reset and configures UART0 GPIOs (no clock/PL011 config). */
uart_status_t init_uart0(void);

/** @brief Releases UART1 reset and configures UART1 GPIOs (no clock/PL011 config). */
uart_status_t init_uart1(void);

/**
 * @brief Full bring-up (Phases A-C): clk_peri, reset release, GPIOs, PL011 8N1+FIFO.
 * @param id Target instance (UART_ID_0 or UART_ID_1).
 * @param auxsrc Raw CLK_PERI_CTRL.AUXSRC value verified against RP2350.svd.
 * @param peri_clk_hz Effective clk_peri frequency in Hz feeding the UART.
 * @param baud Desired baud rate (e.g. 115200).
 */
uart_status_t uart_init(uart_id_t id,
                        uint32_t auxsrc,
                        uint32_t peri_clk_hz,
                        uint32_t baud);

/** @brief Programs IBRD/FBRD, 8N1+FIFO (LCR_H), and enables UARTEN/TXE/RXE. */
uart_status_t uart_configure(uart_id_t id,
                             uint32_t peri_clk_hz,
                             uint32_t baud);

/** @brief Waits for TX FIFO space (!TXFF) and writes one byte to UARTDR. */
uart_status_t uart_putc(uart_id_t id, uint8_t ch);

/** @brief Sends len raw bytes via uart_putc(). */
uart_status_t uart_write(uart_id_t id, const uint8_t *data, size_t len);

/** @brief Sends a NUL-terminated string via uart_putc(). */
uart_status_t uart_puts(uart_id_t id, const char *str);

/** @brief Waits until BUSY clears so the last bit has left the TX pin. */
uart_status_t uart_flush(uart_id_t id);

#endif /* UART_H */