/**
 * @file gpios.h
 * @brief Public GPIO initialization API for RP2350 UART0 and UART1 pins.
 */
#ifndef GPIOS_H
#define GPIOS_H

/** @brief Reset-release outcome for IO_BANK0 and PADS_BANK0. */
typedef enum
{
    GPIO_RELEASE_RESET_OK = 0,
    GPIO_RELEASE_RESET_OUT_OF_TIME = 1
} gpios_release_reset_status_t;

/** @brief Overall status returned by GPIO UART pin initialization. */
typedef enum
{
    GPIOS_OK = 0,
    GPIOS_ERR_RESET_TIMEOUT = 1
} gpios_status_t;

/** @brief Releases resets and configures TX/RX pads and muxing for UART0. */
gpios_status_t gpios_init_uart0(void);

/** @brief Releases resets and configures TX/RX pads and muxing for UART1. */
gpios_status_t gpios_init_uart1(void);

#endif /* GPIOS_H */