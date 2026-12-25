QEMU_RV32        := qemu-system-riscv32
TARGET_JSON_RV32 := targets/riscv32imac-rp2350-hazard3.json
TARGET_NAME_RV32 := $(basename $(notdir $(TARGET_JSON_RV32)))
BIN_NAME         := rp2350-test-bin
FIRMWARE_RV32    := target/$(TARGET_NAME_RV32)/debug/$(BIN_NAME)
HAL_LIB          := ../.build/librp2350-hal.a
HW_LINKER_SCRIPT := $(CURDIR)/hardware.ld

GDB_BIN          ?= riscv64-elf-gdb
SERIAL_DEV       ?= /dev/ttyACM0
BAUD_RATE        ?= 115200

REQUIRED_SYMS    := _picobin_block \
                    rp2350_hal_version \
                    clocks_enable_peri \
                    gpios_init_uart0 \
                    gpios_init_uart1 \
                    init_uart0 \
                    init_uart1 \
                    uart_init \
                    uart_configure \
                    uart_putc \
                    uart_write \
                    uart_puts \
                    uart_flush

.PHONY: all setup build build_hw verify-symbols verify-hw test test_rv32 flash openocd gdb serial clean

all: test

setup:
	sudo dnf install qemu-system-riscv gdb openocd picocom

# QEMU build (default linker script -> 0x80000000)
build:
	RUSTC_BOOTSTRAP=1 cargo build --target $(TARGET_JSON_RV32) -Z build-std=core -Z json-target-spec

# Hardware build (hardware.ld -> Flash 0x10000000 / RAM 0x20000000 + .picobin_block)
build_hw:
	@test -f "$(HW_LINKER_SCRIPT)" || { printf "Missing linker script: %s\n" "$(HW_LINKER_SCRIPT)" >&2; exit 1; }
	@test "$(HW_LINKER_SCRIPT)" -nt "$(FIRMWARE_RV32)" && touch src/main.rs || true
	RUSTC_BOOTSTRAP=1 RUSTFLAGS="-C link-arg=-T$(HW_LINKER_SCRIPT)" cargo build --target $(TARGET_JSON_RV32) -Z build-std=core -Z json-target-spec

verify-symbols:
	@test -f "$(HAL_LIB)" || { printf "Missing static lib: %s (run make in repo root)\n" "$(HAL_LIB)" >&2; exit 1; }
	@syms="$$(llvm-nm --defined-only -g "$(HAL_LIB)")"; \
	for sym in $(REQUIRED_SYMS); do \
		printf "%s\n" "$$syms" | awk -v s="$$sym" '$$3 == s { found=1 } END { exit !found }' || { printf "MISSING SYMBOL: %s\n" "$$sym" >&2; exit 1; }; \
	done
	@printf "\033[1;32mAll required symbols exported.\033[0m\n"

verify-hw: build_hw
	@test -f "$(FIRMWARE_RV32)" || { printf "Missing ELF: %s\n" "$(FIRMWARE_RV32)" >&2; exit 1; }
	llvm-readelf -S "$(FIRMWARE_RV32)" | grep -q '\.picobin_block' || { printf "MISSING SECTION: .picobin_block (check EXTERN(_picobin_block) and KEEP in hardware.ld)\n" >&2; exit 1; }
	picotool info -a "$(FIRMWARE_RV32)" -t elf

test: verify-symbols test_rv32

test_rv32: build
	@printf "\033[1;32mRunning Tests for riscv32\033[0m\n"
	@test -f "$(FIRMWARE_RV32)" || { printf "Missing ELF: %s\n" "$(FIRMWARE_RV32)" >&2; exit 1; }
	$(QEMU_RV32) -machine virt -cpu rv32,zba=true,zbb=true,zbs=true,zcb=true -bios none -nographic -kernel "$(FIRMWARE_RV32)"

# Hardware workflow (RP2350 physical board):
# Terminal 1 (with Pico 2 in BOOTSEL): make -C tests flash
# Terminal 2: make -C tests openocd
# Terminal 3 (open before `continue` in GDB): make -C tests serial
# Terminal 4: make -C tests gdb
flash: verify-symbols verify-hw
	sudo picotool load -x "$(FIRMWARE_RV32)" -t elf

openocd:
	sleep 3
	sudo openocd -f interface/cmsis-dap.cfg -c "adapter speed 500" -f target/rp2350-riscv.cfg

# Firmware is already flashed to 0x10000000 (do NOT run `load`).
# Use hardware breakpoints (`hbreak`) for code in Flash.
# Open `make -C tests serial` BEFORE running `continue`.
# Inside GDB:
#   set mem inaccessible-by-default off
#   target extended-remote :3333
#   monitor reset halt
#   hbreak main
#   continue
#   hbreak src/main.rs:28
#   continue
#   print st
#   x/1wx 0x40048004
#   delete
#   hbreak uart_flush
#   continue
#   x/1wx 0x40010048
#   x/1wx 0x40070024
#   x/1wx 0x40070028
#   x/1wx 0x4007002c
#   x/1wx 0x40070030
#   continue
gdb: build_hw
	@test -f "$(FIRMWARE_RV32)" || { printf "Missing ELF: %s\n" "$(FIRMWARE_RV32)" >&2; exit 1; }
	$(GDB_BIN) "$(FIRMWARE_RV32)"

# Exit picocom: Ctrl+A then Ctrl+X
serial:
	sudo picocom -b $(BAUD_RATE) $(SERIAL_DEV) --nolock

clean:
	cargo clean