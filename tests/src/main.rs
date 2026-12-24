#![no_std]
#![no_main]

use core::arch::global_asm;
use core::panic::PanicInfo;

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
    // SAFETY: FFI call into the static RP2350 HAL library; no mutable state or aliasing invariants violated.
    let _version = unsafe { rp2350_hal::rp2350_hal_version() };
    let _uart0 = unsafe {rp2350_hal::init_uart0()};
    let _uart = unsafe {rp2350_hal::init_uart1()};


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