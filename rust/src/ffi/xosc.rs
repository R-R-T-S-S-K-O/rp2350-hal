// SPDX-License-Identifier: MPL-2.0
//
// This Source Code Form is subject to the terms of the Mozilla Public
// License, v. 2.0. If a copy of the MPL was not distributed with this
// file, You can obtain one at https://mozilla.org/MPL/2.0/.

//! Raw FFI bindings for the RP2350 XOSC C driver.

/// Status codes returned by the C XOSC driver (`xosc_status_t`).
#[repr(C)]
#[derive(Debug, Copy, Clone, Eq, PartialEq)]
pub enum XoscStatus {
    /// The external crystal oscillator (XOSC) initialized and stabilized successfully.
    Ok = 0,
    /// Timed out while waiting for the external crystal oscillator (XOSC) to stabilize.
    ErrTimeout = 1,
}

unsafe extern "C" {
    /// Initializes the 12 MHz external crystal oscillator (XOSC) and waits for stabilization.
    ///
    /// Configures `XOSC_STARTUP` for 12 MHz, enables the 1–15 MHz range in `XOSC_CTRL`,
    /// and polls `XOSC_STATUS` until `STABLE` is set or `XOSC_STABLE_TIMEOUT` expires.
    ///
    /// # Returns
    /// - [`XoscStatus::Ok`] if the oscillator stabilized before the timeout elapsed.
    /// - [`XoscStatus::ErrTimeout`] if the polling loop timed out.
    pub fn xosc_init() -> XoscStatus;
}