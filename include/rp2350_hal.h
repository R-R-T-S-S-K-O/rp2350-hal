#ifndef RP2350_HAL_H
#define RP2350_HAL_H

#ifdef __cplusplus
extern "C" {
#endif

#include "uart.h"
#include "uart_hw.h"

#if defined(__riscv)
    /* RISCV files inclusion*/
#elif defined(__arm__) || defined(__aarch64__)
    /* ARM files inclusion*/
#else 
    #error "Compiling architecture not supported"
#endif

#ifdef __cplusplus
}
#endif

#endif // RP2350_HAL_H
