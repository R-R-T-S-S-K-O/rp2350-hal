/*
 * SPDX-License-Identifier: MPL-2.0
 *
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at https://mozilla.org/MPL/2.0/.
 */

/**
 * @file gpios.c
 * @brief RP2350 GPIO setup for UART0 and UART1 TX/RX lines.
 *
 * Performs bounded reset release on IO_BANK0 and PADS_BANK0 via atomic CLR,
 * configures pad electrical properties (RX input/pull-up enabled, SIO untouched),
 * and selects UART FUNCSEL while clearing IO_BANK0 override fields.
 */
#include <stdint.h>
#include "gpios/gpios.h"
#include "gpios/gpios_hw.h"

#define REG32(addr)                     (*(volatile uint32_t *)(uintptr_t)(addr))

#define GPIO_RESET_MASK                 (RESET_IO_BANK0 | RESET_PADS_BANK0)
#define GPIO_RESET_MAX_POLLS            (1000000UL)

#define GPIO_CTRL_CLEAR_MASK            (IO_CTRL_FUNCSEL_MASK | \
                                         IO_CTRL_OUTOVER_MASK | \
                                         IO_CTRL_OEOVER_MASK  | \
                                         IO_CTRL_INOVER_MASK  | \
                                         IO_CTRL_IRQOVER_MASK)

/**
 * @brief Releases IO_BANK0 and PADS_BANK0 resets with bounded polling.
 * @return GPIO_RELEASE_RESET_OK if both domains report ready, else timeout.
 */
static gpios_release_reset_status_t gpios_release_resets(void)
{
    gpios_release_reset_status_t status = GPIO_RELEASE_RESET_OK;
    uint32_t polls = 0UL;

    REG32(RESETS_RESET + ATOMIC_CLR_OFFSET) = GPIO_RESET_MASK;

    while (((REG32(RESETS_RESET_DONE) & GPIO_RESET_MASK) != GPIO_RESET_MASK) &&
           (status == GPIO_RELEASE_RESET_OK)) {
        if (polls >= GPIO_RESET_MAX_POLLS) {
            status = GPIO_RELEASE_RESET_OUT_OF_TIME;
        } else {
            polls++;
            __asm__ volatile ("" ::: "memory");
        }
    }

    return status;
}

/**
 * @brief Configures PADS_BANK0 electrical settings for a UART TX/RX pair.
 * @param tx_pin GPIO index for UART TX.
 * @param rx_pin GPIO index for UART RX.
 */
static void gpios_configure_uart_pads(uint32_t tx_pin, uint32_t rx_pin)
{
    uint32_t tx_pad = REG32(PADS_GPIO(tx_pin));
    tx_pad &= ~(PADS_GPIO_ISO_BIT | PADS_GPIO_OD_BIT | PADS_GPIO_IE_BIT | PADS_GPIO_PDE_BIT);
    REG32(PADS_GPIO(tx_pin)) = tx_pad;

    uint32_t rx_pad = REG32(PADS_GPIO(rx_pin));
    rx_pad &= ~(PADS_GPIO_ISO_BIT | PADS_GPIO_OD_BIT | PADS_GPIO_PDE_BIT);
    rx_pad |= (PADS_GPIO_IE_BIT | PADS_GPIO_PUE_BIT);
    REG32(PADS_GPIO(rx_pin)) = rx_pad;
}

/**
 * @brief Configures IO_BANK0 FUNCSEL and clears overrides for TX and RX pins.
 * @param tx_pin GPIO index for UART TX.
 * @param tx_func FUNCSEL value for UART TX.
 * @param rx_pin GPIO index for UART RX.
 * @param rx_func FUNCSEL value for UART RX.
 */
static void gpios_mux_uart_pins(uint32_t tx_pin,
                                uint32_t tx_funcsel,
                                uint32_t rx_pin,
                                uint32_t rx_funcsel)
{
    uint32_t tx_ctrl = REG32(IO_GPIO_CTRL(tx_pin));
    tx_ctrl = (tx_ctrl & ~GPIO_CTRL_CLEAR_MASK) |
              ((tx_funcsel & IO_CTRL_FUNCSEL_MASK) << IO_CTRL_FUNCSEL_SHIFT);
    REG32(IO_GPIO_CTRL(tx_pin)) = tx_ctrl;

    uint32_t rx_ctrl = REG32(IO_GPIO_CTRL(rx_pin));
    rx_ctrl = (rx_ctrl & ~GPIO_CTRL_CLEAR_MASK) |
              ((rx_funcsel & IO_CTRL_FUNCSEL_MASK) << IO_CTRL_FUNCSEL_SHIFT);
    REG32(IO_GPIO_CTRL(rx_pin)) = rx_ctrl;
}

gpios_status_t gpios_init_uart0(void)
{
    gpios_status_t status = GPIOS_OK;

    if (gpios_release_resets() != GPIO_RELEASE_RESET_OK) {
        status = GPIOS_ERR_RESET_TIMEOUT;
    } else {
        gpios_configure_uart_pads(GPIO_UART0_TX_PIN, GPIO_UART0_RX_PIN);
        gpios_mux_uart_pins(GPIO_UART0_TX_PIN,
                            IO_CTRL_FUNCSEL_UART0_TX,
                            GPIO_UART0_RX_PIN,
                            IO_CTRL_FUNCSEL_UART0_RX);
    }

    return status;
}

gpios_status_t gpios_init_uart1(void)
{
    gpios_status_t status = GPIOS_OK;

    if (gpios_release_resets() != GPIO_RELEASE_RESET_OK) {
        status = GPIOS_ERR_RESET_TIMEOUT;
    } else {
        gpios_configure_uart_pads(GPIO_UART1_TX_PIN, GPIO_UART1_RX_PIN);
        gpios_mux_uart_pins(GPIO_UART1_TX_PIN,
                            IO_CTRL_FUNCSEL_UART1_TX,
                            GPIO_UART1_RX_PIN,
                            IO_CTRL_FUNCSEL_UART1_RX);
    }

    return status;
}