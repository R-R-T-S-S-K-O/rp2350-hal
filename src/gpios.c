#include "../include/gpios/gpios_hw.h"
#include "../include/gpios/gpios.h"

/* GPIO Register Macros (for pins 0-31) */
#define IO_GPIO_CTRL(n)             (IO_BANK0_BASE_ADDR + IO_BANK0_GPIO0_CTRL_OFFSET + ((unsigned long)(n) * IO_BANK0_GPIO_STRIDE))
#define PADS_GPIO(n)                (PADS_BANK0_BASE_ADDR + PADS_BANK0_GPIO0_OFFSET + ((unsigned long)(n) * PADS_BANK0_GPIO_STRIDE))