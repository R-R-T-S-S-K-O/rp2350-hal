#ifndef UART_H
#define UART_H

#include <stdint.h>

typedef enum
{
    RESETS_OK = 0,
    RESETS_ERR_TIMEOUT = 1
} resets_status_t;

typedef enum
{
    UART_OK = 0,
    RESET_TIMEOUT = 1
} uart_status_t;

uart_status_t init_uart0(void);

#endif /* UART_H */