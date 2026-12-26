/*
 * SPDX-License-Identifier: MPL-2.0
 *
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at https://mozilla.org/MPL/2.0/.
 */

/**
 * @file uart.c
 * @brief RP2350 PL011 UART driver implementation (Phases A-D).
 */

#include <stddef.h>
#include <stdint.h>

#include "clocks/clocks.h"
#include "gpios/gpios.h"
#include "uart/uart.h"
#include "uart/uart_hw.h"

#define REG32(addr)                 (*(volatile uint32_t *)(uintptr_t)(addr))

#define RESETS_RESET_CLR_ADDR       (RESETS_BASE_ADDR + RESETS_RESET_OFFSET + RESETS_CLR_OFFSET)
#define RESETS_RESET_DONE_ADDR      (RESETS_BASE_ADDR + RESETS_RESET_DONE_OFFSET)

#define RESETS_WAIT_MAX_POLLS       (1000000UL)
#define UART_WAIT_MAX_POLLS         (1000000UL)

#define UART_BAUD_DIV_SCALE         (8U)
#define UART_IBRD_SHIFT             (7U)
#define UART_FBRD_REM_MASK          (0x7FU)
#define UART_FBRD_MAX_EXCLUSIVE     (64U)
#define UART_CLK_HZ_MAX             (UINT32_MAX / UART_BAUD_DIV_SCALE)

/** @brief Returns the MMIO base address for the given UART instance, or 0 if invalid. */
static uint32_t uart_get_base(uart_id_t id)
{
    uint32_t base = 0UL;

    switch (id) {
        case UART_ID_0:
            base = UART0_BASE_ADDR;
            break;
        case UART_ID_1:
            base = UART1_BASE_ADDR;
            break;
        default:
            base = 0UL;
            break;
    }

    return base;
}

/** @brief Returns the RESETS peripheral bitmask for the given UART instance, or 0 if invalid. */
static uint32_t uart_get_reset_mask(uart_id_t id)
{
    uint32_t mask = 0UL;

    switch (id) {
        case UART_ID_0:
            mask = UART0_RESET_MASK;
            break;
        case UART_ID_1:
            mask = UART1_RESET_MASK;
            break;
        default:
            mask = 0UL;
            break;
    }

    return mask;
}

/** @brief Clears the given reset mask and polls RESET_DONE with a bounded timeout. */
static resets_status_t uart_release_reset_mask(uint32_t reset_mask)
{
    uint32_t polls = 0UL;
    resets_status_t status = RESETS_OK;

    REG32(RESETS_RESET_CLR_ADDR) = reset_mask;

    while (((REG32(RESETS_RESET_DONE_ADDR) & reset_mask) == 0UL) &&
           (status == RESETS_OK)) {
        if (polls >= RESETS_WAIT_MAX_POLLS) {
            status = RESETS_ERR_TIMEOUT;
        } else {
            polls++;
            __asm__ volatile ("" ::: "memory");
        }
    }

    return status;
}

/** @brief Polls UARTFR until all bits in flag_mask clear, with a bounded timeout. */
static uart_status_t uart_wait_flag_clear(uint32_t base, uint32_t flag_mask)
{
    uint32_t polls = 0UL;
    uart_status_t status = UART_OK;

    while (((REG32(base + UART_FR_OFFSET) & flag_mask) != 0UL) &&
           (status == UART_OK)) {
        if (polls >= UART_WAIT_MAX_POLLS) {
            status = UART_ERR_TIMEOUT;
        } else {
            polls++;
            __asm__ volatile ("" ::: "memory");
        }
    }

    return status;
}

/** @brief Computes integer (IBRD) and fractional (FBRD) baud-rate divisors from clk_peri and baud. */
static uart_status_t uart_compute_divisors(uint32_t peri_clk_hz,
                                           uint32_t baud,
                                           uint32_t *out_ibrd,
                                           uint32_t *out_fbrd)
{
    uart_status_t status = UART_OK;

    if ((out_ibrd == NULL) ||
        (out_fbrd == NULL) ||
        (peri_clk_hz == 0U) ||
        (baud == 0U) ||
        (peri_clk_hz > UART_CLK_HZ_MAX)) {
        status = UART_ERR_INVALID_ARG;
    } else {
        /* 8 * clk / baud = 128 * (clk / (16 * baud)) => IBRD = >> 7, FBRD rounded / 2 */
        uint32_t baud_div = (UART_BAUD_DIV_SCALE * peri_clk_hz) / baud;
        uint32_t ibrd = baud_div >> UART_IBRD_SHIFT;
        uint32_t fbrd = ((baud_div & UART_FBRD_REM_MASK) + 1U) / 2U;

        if (fbrd >= UART_FBRD_MAX_EXCLUSIVE) {
            ibrd += 1U;
            fbrd = 0U;
        }

        if ((ibrd == 0U) || (ibrd > UART_IBRD_DIVINT_MASK)) {
            status = UART_ERR_INVALID_ARG;
        } else {
            if (ibrd == UART_IBRD_DIVINT_MASK) {
                fbrd = 0U;
            }
            *out_ibrd = ibrd;
            *out_fbrd = fbrd;
        }
    }

    return status;
}

/** @brief Programs IBRD/FBRD, configures 8N1+FIFO (LCR_H), and enables UART/TX/RX. */
uart_status_t uart_configure(uart_id_t id,
                             uint32_t peri_clk_hz,
                             uint32_t baud)
{
    uart_status_t status = UART_OK;
    uint32_t base = uart_get_base(id);
    uint32_t ibrd = 0U;
    uint32_t fbrd = 0U;

    if (base == 0UL) {
        status = UART_ERR_INVALID_ARG;
    } else {
        status = uart_compute_divisors(peri_clk_hz, baud, &ibrd, &fbrd);
    }

    if (status == UART_OK) {
        /* Disable controller and wait for any in-flight byte before reconfiguring. */
        REG32(base + UART_CR_OFFSET) = 0UL;
        status = uart_wait_flag_clear(base, UART_FR_BUSY_BIT);
    }

    if (status == UART_OK) {
        /* Flush FIFOs while disabled, mask interrupts, write divisors. */
        REG32(base + UART_LCR_H_OFFSET) &= ~UART_LCR_H_FEN_BIT;
        REG32(base + UART_IMSC_OFFSET) = 0UL;
        REG32(base + UART_IBRD_OFFSET) = ibrd & UART_IBRD_DIVINT_MASK;
        REG32(base + UART_FBRD_OFFSET) = fbrd & UART_FBRD_DIVFRAC_MASK;

        /* 8N1 + FIFO enable; writing LCR_H latches IBRD/FBRD. */
        REG32(base + UART_LCR_H_OFFSET) = (UART_LCR_H_WLEN_8BIT | UART_LCR_H_FEN_BIT);

        /* Enable UART, TX, and RX. */
        REG32(base + UART_CR_OFFSET) = (UART_CR_UARTEN_BIT |
                                        UART_CR_TXE_BIT |
                                        UART_CR_RXE_BIT);
    }

    return status;
}

/** @brief Full bring-up: enables clk_peri, releases reset, configures GPIOs, and calls uart_configure(). */
uart_status_t uart_init(uart_id_t id,
                        uint32_t auxsrc,
                        uint32_t peri_clk_hz,
                        uint32_t baud)
{
    uart_status_t status = UART_OK;
    uint32_t reset_mask = uart_get_reset_mask(id);

    if (reset_mask == 0UL) {
        status = UART_ERR_INVALID_ARG;
    } else if (clocks_enable_peri(auxsrc) != CLOCKS_OK) {
        status = UART_ERR_CLOCK;
    } else if (uart_release_reset_mask(reset_mask) != RESETS_OK) {
        status = RESET_TIMEOUT;
    } else {
        gpios_status_t gpio_status = (id == UART_ID_0) ? gpios_init_uart0()
                                                       : gpios_init_uart1();
        if (gpio_status != GPIOS_OK) {
            status = UART_ERR_GPIO;
        } else {
            status = uart_configure(id, peri_clk_hz, baud);
        }
    }

    return status;
}

/** @brief Releases UART0 reset and configures UART0 GPIOs (no clock/PL011 config). */
uart_status_t init_uart0(void)
{
    uart_status_t status = UART_OK;

    if (uart_release_reset_mask(UART0_RESET_MASK) != RESETS_OK) {
        status = RESET_TIMEOUT;
    } else if (gpios_init_uart0() != GPIOS_OK) {
        status = UART_ERR_GPIO;
    } else {
        status = UART_OK;
    }

    return status;
}

/** @brief Releases UART1 reset and configures UART1 GPIOs (no clock/PL011 config). */
uart_status_t init_uart1(void)
{
    uart_status_t status = UART_OK;

    if (uart_release_reset_mask(UART1_RESET_MASK) != RESETS_OK) {
        status = RESET_TIMEOUT;
    } else if (gpios_init_uart1() != GPIOS_OK) {
        status = UART_ERR_GPIO;
    } else {
        status = UART_OK;
    }

    return status;
}

/** @brief Waits for TX FIFO space (!TXFF) and writes one byte to UARTDR. */
uart_status_t uart_putc(uart_id_t id, uint8_t ch)
{
    uart_status_t status = UART_OK;
    uint32_t base = uart_get_base(id);

    if (base == 0UL) {
        status = UART_ERR_INVALID_ARG;
    } else {
        status = uart_wait_flag_clear(base, UART_FR_TXFF_BIT);
        if (status == UART_OK) {
            REG32(base + UART_DR_OFFSET) = ((uint32_t)ch) & UART_DR_DATA_MASK;
        }
    }

    return status;
}

/** @brief Transmits len raw bytes sequentially via uart_putc(). */
uart_status_t uart_write(uart_id_t id, const uint8_t *data, size_t len)
{
    uart_status_t status = UART_OK;

    if ((uart_get_base(id) == 0UL) || ((len > 0U) && (data == NULL))) {
        status = UART_ERR_INVALID_ARG;
    } else {
        size_t i = 0U;
        while ((i < len) && (status == UART_OK)) {
            status = uart_putc(id, data[i]);
            i++;
        }
    }

    return status;
}

/** @brief Transmits a NUL-terminated C string sequentially via uart_putc(). */
uart_status_t uart_puts(uart_id_t id, const char *str)
{
    uart_status_t status = UART_OK;

    if ((uart_get_base(id) == 0UL) || (str == NULL)) {
        status = UART_ERR_INVALID_ARG;
    } else {
        size_t i = 0U;
        while ((str[i] != '\0') && (status == UART_OK)) {
            status = uart_putc(id, (uint8_t)str[i]);
            i++;
        }
    }

    return status;
}

/** @brief Polls UARTFR until BUSY clears so the last bit has left the TX pin. */
uart_status_t uart_flush(uart_id_t id)
{
    uart_status_t status = UART_OK;
    uint32_t base = uart_get_base(id);

    if (base == 0UL) {
        status = UART_ERR_INVALID_ARG;
    } else {
        status = uart_wait_flag_clear(base, UART_FR_BUSY_BIT);
    }

    return status;
}