/*
 * SPDX-License-Identifier: MPL-2.0
 *
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at https://mozilla.org/MPL/2.0/.
 */

/**
 * @file xosc.h
 * @brief RP2350 external cystal oscillator (XOSC) initializzation interface.
 */

#ifndef RP2350_XOSC_H
#define RP2350_XOSC_H

#include <stdint.h>

// TODO #2: Consider to create a xosc_hw.h.
#define XOSC_BASE         0x40048000u
#define XOSC_CTRL_REG     (*(volatile uint32_t *)(XOSC_BASE + 0x00u))
#define XOSC_STATUS_REG   (*(volatile uint32_t *)(XOSC_BASE + 0x04u))
#define XOSC_STARTUP_REG  (*(volatile uint32_t *)(XOSC_BASE + 0x0Cu))

/* 1–15 MHz range (0xAA0), ENABLE = 0xFAB << 12 */
#define XOSC_CTRL_ENABLE_1_15MHZ  0x00FABAA0u
#define XOSC_STATUS_STABLE_BIT    (1u << 31)
/* ~1 ms di startup a 12 MHz (12_000 / 256 ≈ 47; 0xC4 = 196 per margine) */
#define XOSC_STARTUP_DELAY_12MHZ  0x000000C4u
#define XOSC_STABLE_TIMEOUT       100000u

/**
 * @brief Status codes returned by the XOSC driver.
 */
typedef enum {
    XOSC_OK = 0,          /**< XOSC initialized and stabilized successfully. */
    XOSC_ERR_TIMEOUT = 1  /**< Timed out waiting for XOSC STABLE bit. */
} xosc_status_t;

/** @brief Inline helper to initialize the 12 MHz XOSC (1-15 MHz range) with timeout. */
__attribute__((always_inline)) static inline xosc_status_t xosc_xosc_init(void);

/**
 * @brief Initializes the 12 MHz XOSC (1-15 MHz range) and polls STABLE with timeout.
 * @return XOSC_OK on success, or XOSC_ERR_TIMEOUT if stabilization timed out.
 */
xosc_status_t xosc_init(void);


#endif