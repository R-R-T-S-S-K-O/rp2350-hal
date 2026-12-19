/**
 * @file uart.c
 * @brief 
 */

#include <stdint.h>

#include "uart/uart.h"
#include "uart/uart_hw.h"

#define RESETS_CLR_OFFSET           (0x3000UL)
#define RESETS_RESET_CLR            ((volatile uint32_t *)(RESETS_BASE_ADDR + RESETS_RESET_OFFSET + RESETS_CLR_OFFSET))
#define RESETS_RESET_DONE_REG       ((const volatile uint32_t *)(RESETS_BASE_ADDR + RESETS_RESET_DONE_OFFSET))
#define RESETS_WAIT_MAX_POLLS       (1000000UL)

__attribute__((always_inline)) static inline
resets_status_t uart_release_reset_uart0(void)
{
    uint32_t polls = 0U;
    resets_status_t status = RESETS_OK;

    *RESETS_RESET_CLR = UART0_RESET_MASK;

    while (((*RESETS_RESET_DONE_REG & UART0_RESET_MASK) == 0U) && (status == RESETS_OK)) {
        if (polls >= RESETS_WAIT_MAX_POLLS) {
            status = RESETS_ERR_TIMEOUT;
        } else {
            polls++;
            __asm__ volatile ("" ::: "memory");
        }
    }

    return status;
}

__attribute__((always_inline)) static inline
uart_status_t uart_init_uart0(void)
{
    uart_status_t ret = UART_OK;

    if (uart_release_reset_uart0() != RESETS_OK) {
        ret = RESET_TIMEOUT;
    }

    return ret;
}

uart_status_t init_uart0(void)
{
    return uart_init_uart0();
}