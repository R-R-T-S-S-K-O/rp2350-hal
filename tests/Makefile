QEMU_RV32        := qemu-system-riscv32
TARGET_JSON_RV32 := targets/riscv32imac-rp2350-hazard3.json
TARGET_NAME_RV32 := $(basename $(notdir $(TARGET_JSON_RV32)))
BIN_NAME         := rp2350-test-bin
FIRMWARE_RV32    := target/$(TARGET_NAME_RV32)/debug/$(BIN_NAME)

.PHONY: all setup build test test_rv32 clean

all: test

setup:
	sudo dnf install qemu-system-riscv gdb

build:
	RUSTC_BOOTSTRAP=1 cargo build --target $(TARGET_JSON_RV32) -Z build-std=core -Z json-target-spec

test: test_rv32

test_rv32: build
	@printf "\033[1;32mRunning Tests for riscv32\033[0m\n"
	@test -f "$(FIRMWARE_RV32)" || { printf "Missing ELF: %s\n" "$(FIRMWARE_RV32)" >&2; exit 1; }
	$(QEMU_RV32) -machine virt -cpu rv32,zba=true,zbb=true,zbs=true,zcb=true -bios none -nographic -kernel "$(FIRMWARE_RV32)"

clean:
	cargo clean