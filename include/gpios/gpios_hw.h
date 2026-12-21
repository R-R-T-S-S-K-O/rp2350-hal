#ifndef GPIOS_HW_H
#define GPIOS_HW_H

/* APB Peripherals Base Addresses */
#define IO_BANK0_BASE_ADDR          (0x40028000UL)
#define IO_QSPI_BASE_ADDR           (0x40030000UL)
#define PADS_BANK0_BASE_ADDR        (0x40038000UL)
#define PADS_QSPI_BASE_ADDR         (0x40040000UL)
#define RESETS_BASE_ADDR            (0x40020000UL) /* FIXME: Possible duplicated in uart_hw.h */

/* Core-local Peripheral Base Address */
#define SIO_BASE_ADDR               (0xD0000000UL)

/* Atomic Alias Offsets */
#define ATOMIC_SET_OFFSET           (0x00002000UL)
#define ATOMIC_CLR_OFFSET           (0x00003000UL)

/* Resets Register Offsets */
#define RESETS_RESET_OFFSET         (0x00000000UL) /* FIXME: Possible duplicated in uart_hw.h */
#define RESETS_RESET_DONE_OFFSET    (0x00000008UL) /* FIXME: Possible duplicated in uart_hw.h */

/* GPIO Register Offsets */
#define IO_BANK0_GPIO0_CTRL_OFFSET  (0x00000004UL)
#define IO_BANK0_GPIO_STRIDE        (0x00000008UL)

#define PADS_BANK0_GPIO0_OFFSET     (0x00000004UL)
#define PADS_BANK0_GPIO_STRIDE      (0x00000004UL)

/* SIO GPIO Register Offsets (for GPIO 0-31) */
#define SIO_GPIO_IN_OFFSET          (0x00000004UL)
#define SIO_GPIO_OUT_SET_OFFSET     (0x00000018UL)
#define SIO_GPIO_OUT_CLR_OFFSET     (0x00000020UL)
#define SIO_GPIO_OUT_XOR_OFFSET     (0x00000028UL)
#define SIO_GPIO_OE_SET_OFFSET      (0x00000038UL)
#define SIO_GPIO_OE_CLR_OFFSET      (0x00000040UL)

/* Resets Registers */
#define RESETS_RESET                (RESETS_BASE_ADDR + RESETS_RESET_OFFSET)
#define RESETS_RESET_DONE           (RESETS_BASE_ADDR + RESETS_RESET_DONE_OFFSET)
#define RESET_IO_BANK0              (1UL << 6)
#define RESET_PADS_BANK0            (1UL << 9)

/* GPIO Register Macros (for pins 0-31) */
#define IO_GPIO_CTRL(n)             (IO_BANK0_BASE_ADDR + IO_BANK0_GPIO0_CTRL_OFFSET + ((unsigned long)(n) * IO_BANK0_GPIO_STRIDE))
#define PADS_GPIO(n)                (PADS_BANK0_BASE_ADDR + PADS_BANK0_GPIO0_OFFSET + ((unsigned long)(n) * PADS_BANK0_GPIO_STRIDE))

/* SIO Registers */
#define SIO_GPIO_IN                 (SIO_BASE_ADDR + SIO_GPIO_IN_OFFSET)
#define SIO_GPIO_OUT_SET            (SIO_BASE_ADDR + SIO_GPIO_OUT_SET_OFFSET)
#define SIO_GPIO_OUT_CLR            (SIO_BASE_ADDR + SIO_GPIO_OUT_CLR_OFFSET)
#define SIO_GPIO_OUT_XOR            (SIO_BASE_ADDR + SIO_GPIO_OUT_XOR_OFFSET)
#define SIO_GPIO_OE_SET             (SIO_BASE_ADDR + SIO_GPIO_OE_SET_OFFSET)
#define SIO_GPIO_OE_CLR             (SIO_BASE_ADDR + SIO_GPIO_OE_CLR_OFFSET)

#endif /* GPIOS_HW_H */