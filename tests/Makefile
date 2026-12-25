QEMU_RV32        := qemu-system-riscv32
TARGET_JSON_RV32 := targets/riscv32imac-rp2350-hazard3.json
TARGET_NAME_RV32 := $(basename $(notdir $(TARGET_JSON_RV32)))
BIN_NAME         := rp2350-test-bin
FIRMWARE_RV32    := target/$(TARGET_NAME_RV32)/debug/$(BIN_NAME)
HAL_LIB          := ../.build/librp2350-hal.a

REQUIRED_SYMS    := rp2350_hal_version \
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

.PHONY: all setup build verify-symbols test test_rv32 clean

all: test

setup:
	sudo dnf install qemu-system-riscv gdb

build:
	RUSTC_BOOTSTRAP=1 cargo build --target $(TARGET_JSON_RV32) -Z build-std=core -Z json-target-spec

verify-symbols:
	@test -f "$(HAL_LIB)" || { printf "Missing static lib: %s (run make in repo root)\n" "$(HAL_LIB)" >&2; exit 1; }
	@syms="$$(llvm-nm --defined-only -g "$(HAL_LIB)")"; \
	for sym in $(REQUIRED_SYMS); do \
		printf "%s\n" "$$syms" | awk -v s="$$sym" '$$3 == s { found=1 } END { exit !found }' || { printf "MISSING SYMBOL: %s\n" "$$sym" >&2; exit 1; }; \
	done
	@printf "\033[1;32mAll required symbols exported.\033[0m\n"

test: verify-symbols test_rv32

test_rv32: build
	@printf "\033[1;32mRunning Tests for riscv32\033[0m\n"
	@test -f "$(FIRMWARE_RV32)" || { printf "Missing ELF: %s\n" "$(FIRMWARE_RV32)" >&2; exit 1; }
	$(QEMU_RV32) -machine virt -cpu rv32,zba=true,zbb=true,zbs=true,zcb=true -bios none -nographic -kernel "$(FIRMWARE_RV32)"

clean:
	cargo clean