//! FFI bindings and safe abstractions for the RP2350 Hardware Abstraction Layer.

#![cfg_attr(not(test), no_std)]
#![deny(warnings)]

/// RP2350 PL011 UART instance selector (`uart_id_t`).
#[repr(C)]
#[derive(Debug, Clone, Copy, PartialEq, Eq)]
pub enum UartId {
    Uart0 = 0,
    Uart1 = 1,
}

/// Status codes returned by the C UART driver (`uart_status_t`).
#[repr(C)]
#[derive(Debug, Clone, Copy, PartialEq, Eq)]
pub enum UartStatus {
    Ok = 0,
    ResetTimeout = 1,
    ErrClock = 2,
    ErrGpio = 3,
    ErrTimeout = 4,
    ErrInvalidArg = 5,
}

#[repr(C)]
#[derive(Copy, Clone, Eq, PartialEq)]
pub enum XoscStatus {
    Ok = 0,
    ErrTimeout = 1,
}

unsafe extern "C" {
    /// Returns the packed semantic version of the underlying C `rp2350-hal` library.
    pub fn rp2350_hal_version() -> u32;

    /// Releases UART0 reset and configures UART0 GPIOs (no clock/PL011 config).
    pub fn init_uart0() -> UartStatus;

    /// Releases UART1 reset and configures UART1 GPIOs (no clock/PL011 config).
    pub fn init_uart1() -> UartStatus;

    /// Full bring-up: `clk_peri`, reset release, GPIOs, PL011 8N1+FIFO.
    pub fn uart_init(
        id: UartId,
        auxsrc: u32,
        peri_clk_hz: u32,
        baud: u32,
    ) -> UartStatus;

    /// Programs IBRD/FBRD, 8N1+FIFO (`LCR_H`), and enables `UARTEN`/`TXE`/`RXE`.
    pub fn uart_configure(
        id: UartId,
        peri_clk_hz: u32,
        baud: u32,
    ) -> UartStatus;

    /// Waits for TX FIFO space (`!TXFF`) and writes one byte to `UARTDR`.
    pub fn uart_putc(id: UartId, ch: u8) -> UartStatus;

    /// Sends `len` raw bytes via `uart_putc()`.
    pub fn uart_write(id: UartId, data: *const u8, len: usize) -> UartStatus;

    /// Sends a NUL-terminated string via `uart_putc()`.
    pub fn uart_puts(id: UartId, str: *const core::ffi::c_char) -> UartStatus;

    /// Waits until `BUSY` clears so the last bit has left the TX pin.
    pub fn uart_flush(id: UartId) -> UartStatus;
    ///
    pub fn xosc_init() -> XoscStatus;
}