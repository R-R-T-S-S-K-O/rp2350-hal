#ifndef RP2350_XOSC_H
#define RP2350_XOSC_H

#include <stdint.h>

#define XOSC_BASE         0x40048000u
#define XOSC_CTRL_REG     (*(volatile uint32_t *)(XOSC_BASE + 0x00u))
#define XOSC_STATUS_REG   (*(volatile uint32_t *)(XOSC_BASE + 0x04u))
#define XOSC_STARTUP_REG  (*(volatile uint32_t *)(XOSC_BASE + 0x0Cu))

/* 1–15 MHz range (0xAA0), ENABLE = 0xFAB << 12 */
#define XOSC_CTRL_ENABLE_1_15MHZ  0x00FABAA0u
#define XOSC_STATUS_STABLE_BIT    (1u << 31)
/* ~1 ms di startup a 12 MHz (12_000 / 256 ≈ 47; 0xC4 = 196 per margine) */
#define XOSC_STARTUP_DELAY_12MHZ  0x000000C4u
#define XOSC_STABLE_TIMEOUT       100000u

typedef enum {
    XOSC_OK = 0,
    XOSC_ERR_TIMEOUT = 1
} xosc_status_t;

xosc_status_t xosc_init(void);

#endif