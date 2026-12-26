/*
 * SPDX-License-Identifier: MPL-2.0
 *
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at https://mozilla.org/MPL/2.0/.
 */

/**
 * @file clocks.h
 * @brief Public clock control API for RP2350 clk_peri.
 */
#ifndef CLOCKS_H
#define CLOCKS_H

#include <stdint.h>

typedef enum
{
    CLOCKS_OK = 0,
    CLOCKS_ERR_ENABLE_TIMEOUT = 1,
    CLOCKS_ERR_INVALID_ARG = 2
} clocks_status_t;

/**
 * @brief Selects AUXSRC, clears KILL, enables clk_peri, and waits for ENABLED.
 * @param auxsrc Raw AUXSRC value verified against RP2350.svd.
 */
clocks_status_t clocks_enable_peri(uint32_t auxsrc);

#endif /* CLOCKS_H */