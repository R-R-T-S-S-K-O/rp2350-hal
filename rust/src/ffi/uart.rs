// SPDX-License-Identifier: MPL-2.0
//
// This Source Code Form is subject to the terms of the Mozilla Public
// License, v. 2.0. If a copy of the MPL was not distributed with this
// file, You can obtain one at https://mozilla.org/MPL/2.0/.

//! FFI bindings to the C RP2350 PL011 UART driver (`uart.c`).

/// RP2350 PL011 UART instance selector (`uart_id_t`).
#[repr(C)]
#[derive(Debug, Clone, Copy, PartialEq, Eq)]
pub enum UartId {
    /// PL011 UART0 peripheral instance.
    Uart0 = 0,
    /// PL011 UART1 peripheral instance.
    Uart1 = 1,
}

/// Status codes returned by the C UART driver (`uart_status_t`).
#[repr(C)]
#[derive(Debug, Clone, Copy, PartialEq, Eq)]
pub enum UartStatus {
    /// Operation completed successfully.
    Ok = 0,
    /// Timed out waiting for the peripheral reset to release.
    ResetTimeout = 1,
    /// Failed to enable or configure `clk_peri`.
    ErrClock = 2,
    /// Failed to initialize UART GPIO pins.
    ErrGpio = 3,
    /// Timed out while polling a UART flag (`TXFF` or `BUSY`).
    ErrTimeout = 4,
    /// Invalid UART ID, null pointer, or out-of-range clock/baud argument.
    ErrInvalidArg = 5,
}

unsafe extern "C" {
    /// Releases the UART0 reset with bounded polling and initializes its GPIOs.
    /// Does not enable `clk_peri` or configure the PL011 controller.
    pub fn init_uart0() -> UartStatus;

    /// Releases the UART1 reset with bounded polling and initializes its GPIOs.
    /// Does not enable `clk_peri` or configure the PL011 controller.
    pub fn init_uart1() -> UartStatus;

    /// Performs full UART bring-up: enables `clk_peri` with `auxsrc`, releases reset,
    /// initializes GPIOs, and calls `uart_configure()` for 8N1+FIFO operation.
    pub fn uart_init(
        id: UartId,
        auxsrc: u32,
        peri_clk_hz: u32,
        baud: u32,
    ) -> UartStatus;

    /// Computes IBRD/FBRD divisors from `peri_clk_hz` and `baud`, disables the UART
    /// until `BUSY` clears, flushes FIFOs, masks interrupts, programs 8N1+FIFO (`LCR_H`),
    /// and enables `UARTEN`, `TXE`, and `RXE`.
    pub fn uart_configure(
        id: UartId,
        peri_clk_hz: u32,
        baud: u32,
    ) -> UartStatus;

    /// Polls `UARTFR` until `TXFF` clears (bounded timeout) and writes one byte to `UARTDR`.
    pub fn uart_putc(id: UartId, ch: u8) -> UartStatus;

    /// Transmits `len` raw bytes from `data` sequentially via `uart_putc()`.
    /// Returns [`UartStatus::ErrInvalidArg`] if `id` is invalid or `data` is null with `len > 0`.
    pub fn uart_write(id: UartId, data: *const u8, len: usize) -> UartStatus;

    /// Transmits a NUL-terminated C string sequentially via `uart_putc()`.
    /// Returns [`UartStatus::ErrInvalidArg`] if `id` is invalid or `str` is null.
    pub fn uart_puts(id: UartId, str: *const core::ffi::c_char) -> UartStatus;

    /// Polls `UARTFR` until `BUSY` clears (bounded timeout) so the last bit leaves TX.
    pub fn uart_flush(id: UartId) -> UartStatus;
}