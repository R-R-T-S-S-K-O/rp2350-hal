/**
 * @file uart.c
 * @brief RP2350 UART driver implementation and reset-release helpers.
 *
 * Implements bounded polling reset release via the RESETS atomic clear alias,
 * shared clock gating helpers, internal initialization helpers, and the public
 * UART0/UART1 entry points while preserving a single exit point per function.
 */

#include <stdint.h>

#include "uart/uart.h"
#include "uart/uart_hw.h"

/* ------------------- Shared Definitions & Helpers ------------------- */

#ifndef RESETS_RESET_CLR
#define RESETS_RESET_CLR            ((volatile uint32_t *)(RESETS_BASE_ADDR + RESETS_RESET_OFFSET + RESETS_CLR_OFFSET))
#endif

#ifndef RESETS_RESET_DONE_REG
#define RESETS_RESET_DONE_REG       ((const volatile uint32_t *)(RESETS_BASE_ADDR + RESETS_RESET_DONE_OFFSET))
#endif

#ifndef CLK_PERI_CTRL
#define CLK_PERI_CTRL               ((volatile uint32_t *)(CLOCKS_BASE_ADDR + CLK_PERI_CTRL_OFFSET))
#endif

/** @brief Maximum polling iterations before aborting reset wait. */
#ifndef RESETS_WAIT_MAX_POLLS
#define RESETS_WAIT_MAX_POLLS       (1000000UL)
#endif

/**
 * @brief Releases a UART reset line with bounded polling.
 *
 * Clears the given reset mask through the RESETS atomic CLR alias and polls
 * RESET_DONE until the bit asserts or RESETS_WAIT_MAX_POLLS is reached.
 *
 * @param reset_mask Bitmask for the target UART instance in RESETS.
 * @return resets_status_t RESETS_OK on completion, or RESETS_ERR_TIMEOUT on timeout.
 */
__attribute__((always_inline)) static inline
resets_status_t uart_release_reset_mask(uint32_t reset_mask)
{
    uint32_t polls = 0U;
    resets_status_t status = RESETS_OK;

    *RESETS_RESET_CLR = reset_mask;

    /*
     * Bounded wait for RESETS.RESET_DONE; status drives
     * single-exit termination and barrier prevents hoisting.
     */
    while (((*RESETS_RESET_DONE_REG & reset_mask) == 0U) && (status == RESETS_OK)) {
        if (polls >= RESETS_WAIT_MAX_POLLS) {
            status = RESETS_ERR_TIMEOUT;
        } else {
            polls++;
            __asm__ volatile ("" ::: "memory");
        }
    }

    return status;
}

/**
 * @brief Enables the shared peripheral clock gate for UART instances.
 *
 * Sets CLK_PERI_ENABLE_BIT on CLK_PERI_CTRL to gate clk_peri.
 */
__attribute__((always_inline)) static inline
void uart_clock_enable_peri(void)
{
    *CLK_PERI_CTRL |= CLK_PERI_ENABLE_BIT;
}

/* ------------------- UART 0 ------------------- */

#ifndef UART0CR_REG
#define UART0CR_REG                 ((volatile uint32_t *)(UART0_BASE_ADDR + UARTCR_OFFSET))
#endif

/**
 * @brief Releases the UART0 reset line with bounded polling.
 *
 * @return resets_status_t RESETS_OK on completion, or RESETS_ERR_TIMEOUT on timeout.
 */
__attribute__((always_inline)) static inline
resets_status_t uart_release_reset_uart0(void)
{
    return uart_release_reset_mask(UART0_RESET_MASK);
}

/**
 * @brief Internal initialization routine for UART0.
 *
 * Releases UART0 reset, maps timeouts to UART status codes, and enables clk_peri.
 *
 * @return uart_status_t UART_OK on success, or RESET_TIMEOUT if reset release fails.
 */
__attribute__((always_inline)) static inline
uart_status_t uart_init_uart0(void)
{
    uart_status_t ret = UART_OK;

    if (uart_release_reset_uart0() != RESETS_OK) {
        ret = RESET_TIMEOUT;
    } else {
        uart_clock_enable_peri();
    }

    return ret;
}

/**
 * @brief Public entry point for initializing UART0.
 *
 * Delegates directly to uart_init_uart0().
 *
 * @return uart_status_t UART_OK on success, or RESET_TIMEOUT on timeout.
 */
uart_status_t init_uart0(void)
{
    return uart_init_uart0();
}

/* ------------------- UART 1 ------------------- */

#ifndef UART1CR_REG
#define UART1CR_REG                 ((volatile uint32_t *)(UART1_BASE_ADDR + UARTCR_OFFSET))
#endif

/**
 * @brief Releases the UART1 reset line with bounded polling.
 *
 * @return resets_status_t RESETS_OK on completion, or RESETS_ERR_TIMEOUT on timeout.
 */
__attribute__((always_inline)) static inline
resets_status_t uart_release_reset_uart1(void)
{
    return uart_release_reset_mask(UART1_RESET_MASK);
}

/**
 * @brief Internal initialization routine for UART1.
 *
 * Releases UART1 reset, maps timeouts to UART status codes, and enables clk_peri.
 *
 * @return uart_status_t UART_OK on success, or RESET_TIMEOUT if reset release fails.
 */
__attribute__((always_inline)) static inline
uart_status_t uart_init_uart1(void)
{
    uart_status_t ret = UART_OK;

    if (uart_release_reset_uart1() != RESETS_OK) {
        ret = RESET_TIMEOUT;
    } else {
        uart_clock_enable_peri();
    }

    return ret;
}

/**
 * @brief Public entry point for initializing UART1.
 *
 * Delegates directly to uart_init_uart1().
 *
 * @return uart_status_t UART_OK on success, or RESET_TIMEOUT on timeout.
 */
uart_status_t init_uart1(void)
{
    return uart_init_uart1();
}