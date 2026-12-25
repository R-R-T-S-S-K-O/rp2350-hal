#![no_std]
#![no_main]
#![deny(warnings)]

use core::arch::global_asm;
use core::ffi::c_char;
use core::panic::PanicInfo;
use core::ptr::{read_volatile, write_volatile};

use rp2350_hal::{UartId, UartStatus};

const XOSC_CTRL: *mut u32 = 0x4004_8000 as *mut u32;
const XOSC_STATUS: *const u32 = 0x4004_8004 as *const u32;
const XOSC_STARTUP: *mut u32 = 0x4004_800c as *mut u32;

const XOSC_CTRL_ENABLE_1_15MHZ: u32 = 0x00fa_baa0;
const XOSC_STARTUP_DELAY_12MHZ: u32 = 0x0000_00c4;
const XOSC_STATUS_STABLE: u32 = 1 << 31;
const XOSC_TIMEOUT: u32 = 100_000;

global_asm!(
    ".section .text._start",
    ".globl _start",
    "_start:",
    "    la sp, _stack_top",
    "    call main",
    "1:  j 1b",
);

fn xosc_init() -> bool {
    let mut remaining = XOSC_TIMEOUT;

    // SAFETY: Direct MMIO access to RP2350 XOSC registers.
    unsafe {
        write_volatile(XOSC_STARTUP, XOSC_STARTUP_DELAY_12MHZ);
        write_volatile(XOSC_CTRL, XOSC_CTRL_ENABLE_1_15MHZ);
    }

    while remaining > 0 {
        // SAFETY: Direct MMIO read of RP2350 XOSC_STATUS register.
        let status = unsafe { read_volatile(XOSC_STATUS) };
        if (status & XOSC_STATUS_STABLE) != 0 {
            return true;
        }
        remaining -= 1;
        core::hint::spin_loop();
    }

    false
}

#[unsafe(no_mangle)]
pub extern "C" fn main() -> ! {
    // SAFETY: FFI calls into the linked static rp2350-hal C library.
    let _version = unsafe { rp2350_hal::rp2350_hal_version() };
    let _u0: UartStatus = unsafe { rp2350_hal::init_uart0() };
    let _u1: UartStatus = unsafe { rp2350_hal::init_uart1() };

    if xosc_init() {
        let st = unsafe { rp2350_hal::uart_init(UartId::Uart0, 4, 12_000_000, 115_200) };
        if st == UartStatus::Ok {
            let msg = b"hello\r\n\0";
            let _ = unsafe { rp2350_hal::uart_configure(UartId::Uart0, 12_000_000, 115_200) };
            let _ = unsafe { rp2350_hal::uart_putc(UartId::Uart0, b'A') };
            let _ = unsafe { rp2350_hal::uart_write(UartId::Uart0, b"ok".as_ptr(), 2) };
            let _ = unsafe { rp2350_hal::uart_puts(UartId::Uart0, msg.as_ptr() as *const c_char) };
            let _ = unsafe { rp2350_hal::uart_flush(UartId::Uart0) };
        }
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