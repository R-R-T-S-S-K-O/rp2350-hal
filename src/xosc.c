/*
 * SPDX-License-Identifier: MPL-2.0
 *
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at https://mozilla.org/MPL/2.0/.
 */

/**
 * @file xosc.c
 * @brief RP2350 external crystal oscillator (XOSC) initialization implementation.
 */

#include "xosc.h"

/**
 * @brief Configures XOSC_STARTUP (12 MHz), enables XOSC (1-15 MHz), and polls STABLE.
 * @return XOSC_OK on stabilization, or XOSC_ERR_TIMEOUT if the polling loop expires.
 */
__attribute__((always_inline)) static inline xosc_status_t xosc_xosc_init(void)
{
    xosc_status_t status = XOSC_ERR_TIMEOUT;
    uint32_t remaining = XOSC_STABLE_TIMEOUT;

    XOSC_STARTUP_REG = XOSC_STARTUP_DELAY_12MHZ;
    XOSC_CTRL_REG = XOSC_CTRL_ENABLE_1_15MHZ;

    while (remaining > 0u) {
        if ((XOSC_STATUS_REG & XOSC_STATUS_STABLE_BIT) != 0u) {
            status = XOSC_OK;
            break;
        }
        remaining--;
    }

    return status;
}

/** @brief Public wrapper around xosc_xosc_init(). */
xosc_status_t xosc_init(void)
{
    return xosc_xosc_init();
}