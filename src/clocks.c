/**
 * @file clocks.c
 * @brief RP2350 clk_peri initialization with bounded readiness polling.
 */
#include <stdint.h>
#include "clocks/clocks.h"
#include "clocks/clocks_hw.h"

#define REG32(addr)                     (*(volatile uint32_t *)(uintptr_t)(addr))
#define CLOCKS_WAIT_MAX_POLLS           (1000000UL)

// TODO: Document clocks files and functions
clocks_status_t clocks_enable_peri(uint32_t auxsrc)
{
    clocks_status_t status = CLOCKS_OK;
    uint32_t polls = 0UL;
    uint32_t ctrl = REG32(CLK_PERI_CTRL_REG);

    /* Disable before switching AUXSRC to avoid glitches on clk_peri. */
    ctrl &= ~CLK_PERI_CTRL_ENABLE_BIT;
    REG32(CLK_PERI_CTRL_REG) = ctrl;

    ctrl &= ~(CLK_PERI_CTRL_AUXSRC_MASK | CLK_PERI_CTRL_KILL_BIT);
    ctrl |= ((auxsrc << CLK_PERI_CTRL_AUXSRC_SHIFT) & CLK_PERI_CTRL_AUXSRC_MASK);
    ctrl |= CLK_PERI_CTRL_ENABLE_BIT;
    REG32(CLK_PERI_CTRL_REG) = ctrl;

    while (((REG32(CLK_PERI_CTRL_REG) & CLK_PERI_CTRL_ENABLED_BIT) == 0UL) &&
           (status == CLOCKS_OK)) {
        if (polls >= CLOCKS_WAIT_MAX_POLLS) {
            status = CLOCKS_ERR_ENABLE_TIMEOUT;
        } else {
            polls++;
            __asm__ volatile ("" ::: "memory");
        }
    }

    return status;
}