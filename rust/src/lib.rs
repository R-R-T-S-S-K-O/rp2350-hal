//! FFI bindings and safe abstractions for the RP2350 Hardware Abstraction Layer.

#![cfg_attr(not(test), no_std)]
#![deny(warnings)]

unsafe extern "C" {
    /// Returns the packed semantic version of the underlying C `rp2350-hal` library.
    pub fn rp2350_hal_version() -> u32;
    // TODO: Add return types
    pub fn gpios_init_uart0() -> u32;
    pub fn gpios_init_uart1() -> u32;
}