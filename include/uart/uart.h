/**
 * @file uart.h
 * @brief Public API and status types for the RP2350 UART subsystem.
 */

#ifndef UART_H
#define UART_H

#include <stdint.h>

/** @brief Status codes for UART reset operations. */
typedef enum
{
    RESETS_OK = 0,          /**< Reset release completed. */
    RESETS_ERR_TIMEOUT = 1  /**< Reset release timed out. */
} resets_status_t;

/** @brief Status codes for UART initialization functions. */
typedef enum
{
    UART_OK = 0,            /**< Initialization succeeded. */
    RESET_TIMEOUT = 1       /**< Reset release timed out. */
} uart_status_t;

/**
 * @brief Initializes UART0.
 * @return UART_OK on success, or RESET_TIMEOUT on timeout.
 */
uart_status_t init_uart0(void);

/**
 * @brief Initializes UART1
 * @return UART_OK on success, or RESET_TIMEOUT on timeout.
 */
uart_status_t init_uart1(void);

#endif /* UART_H */