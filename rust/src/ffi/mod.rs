// SPDX-License-Identifier: MPL-2.0
//
// This Source Code Form is subject to the terms of the Mozilla Public
// License, v. 2.0. If a copy of the MPL was not distributed with this
// file, You can obtain one at https://mozilla.org/MPL/2.0/.

//! FILE: ffi/mod.rs
//! 
//! FFI bindings to the underlying C `rp2350-hal` library.

pub mod uart;
pub mod xosc;

unsafe extern "C" {
    /// Intended to be used only in the libray tests.
    /// 
    /// RETURN:
    ///     Returns the packed semantic version of
    ///     the underlying C `rp2350-hal` library.
    /// 
    /// TODO #1: Consider to erase this function
    pub fn rp2350_hal_version() -> u32;
}
