#![no_std]
#![no_main]
#![deny(warnings)]

use core::arch::global_asm;
use core::ffi::c_char;
use core::panic::PanicInfo;

use rp2350_hal::{UartId, UartStatus};

global_asm!(
    ".section .text._start",
    ".globl _start",
    "_start:",
    "    la sp, _stack_top",
    "    call main",
    "1:  j 1b",
);

#[unsafe(no_mangle)]
pub extern "C" fn main() -> ! {
    // SAFETY: FFI calls into the linked static rp2350-hal C library.
    let _version = unsafe { rp2350_hal::rp2350_hal_version() };
    let _u0: UartStatus = unsafe { rp2350_hal::init_uart0() };
    let _u1: UartStatus = unsafe { rp2350_hal::init_uart1() };

    let st = unsafe { rp2350_hal::uart_init(UartId::Uart0, 4, 12_000_000, 115_200) };
    if st == UartStatus::Ok {
        let msg = b"hello\r\n\0";
        let _ = unsafe { rp2350_hal::uart_configure(UartId::Uart0, 12_000_000, 115_200) };
        let _ = unsafe { rp2350_hal::uart_putc(UartId::Uart0, b'A') };
        let _ = unsafe { rp2350_hal::uart_write(UartId::Uart0, b"ok".as_ptr(), 2) };
        let _ = unsafe { rp2350_hal::uart_puts(UartId::Uart0, msg.as_ptr() as *const c_char) };
        let _ = unsafe { rp2350_hal::uart_flush(UartId::Uart0) };
    }

    loop {
        core::hint::spin_loop();
    }
}

#[panic_handler]
fn panic(_info: &PanicInfo) -> ! {
    loop {
        core::hint::spin_loop();
    }
}