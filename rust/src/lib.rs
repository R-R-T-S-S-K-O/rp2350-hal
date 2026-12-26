// SPDX-License-Identifier: MPL-2.0
//
// This Source Code Form is subject to the terms of the Mozilla Public
// License, v. 2.0. If a copy of the MPL was not distributed with this
// file, You can obtain one at https://mozilla.org/MPL/2.0/.

//! FFI bindings and safe abstractions for the RP2350 Hardware Abstraction Layer.

#![cfg_attr(not(test), no_std)]
#![deny(warnings)]

mod ffi;
pub use ffi::rp2350_hal_version;
pub use ffi::uart::*;
pub use ffi::xosc::*;