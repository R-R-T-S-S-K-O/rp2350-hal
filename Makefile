# SPDX-License-Identifier: MPL-2.0
#
# Copyright (c) 2026 R.R.T.S.S.K.O
#
# This Source Code Form is subject to the terms of the Mozilla Public
# License, v. 2.0. If a copy of the MPL was not distributed with this
# file, You can obtain one at https://mozilla.org/MPL/2.0/.

RUST_BUILD_DIR := ./rust/target
C_ASM_BUILD_DIR := ./.build
VENV_DIR := .venv
VENV_PIP := $(VENV_DIR)/bin/pip
TEST_DIR := ./tests

RV32_CMAKE_TOOLCHAIN := cmake/toolchains/rv32-toolchain.cmake
RV32_RUST_TARGET := rust/targets/riscv32imac-rp2350-hazard3.json

NINJA_BIN := $(shell ls ~/.pico-sdk/ninja/*/ninja 2>/dev/null | head -n 1)
ifeq ($(NINJA_BIN),)
	NINJA_BIN := $(shell which ninja 2>/dev/null)
endif

# Default to riscv if no BUILD_ARCH is passed
BUILD_ARCH ?= riscv

CMAKE_EXTRA_FLAGS :=
ifeq ($(BUILD_ARCH),riscv)
	CMAKE_EXTRA_FLAGS += -DCMAKE_TOOLCHAIN_FILE=$(RV32_CMAKE_TOOLCHAIN) -DTARGET_ARCH=riscv32
else ifeq ($(BUILD_ARCH),arm)
	CMAKE_EXTRA_FLAGS += -DTARGET_ARCH=armv8m
else
	$(error Unsupported BUILD_ARCH='$(BUILD_ARCH)'. Use 'riscv' or 'arm')
endif

QEMU_RV32     ?= qemu-system-riscv32
GDB_RV32      ?= gdb
GDB_PORT      ?= 1234
TEST_ELF_RV32 := $(TEST_DIR)/target/riscv32imac-rp2350-hazard3/debug/rp2350-test-bin

.PHONY: clean all build build-rust verify-symbols setup tests tests_dbg dbg_rv32

all:
	@printf "\033[1;32mPreparing Project...\033[0m\n"
	$(MAKE) clean
	$(MAKE) build

build:
	@mkdir -p "$(C_ASM_BUILD_DIR)"
	@printf "\033[1;32mCompiling C library for $(BUILD_ARCH)...\033[0m\n"
	cmake -B $(C_ASM_BUILD_DIR) -G Ninja \
		-DCMAKE_MAKE_PROGRAM=$(NINJA_BIN) \
		$(CMAKE_EXTRA_FLAGS)
	cmake --build $(C_ASM_BUILD_DIR)

build-rust: build
	RUSTC_BOOTSTRAP=1 cargo build \
		--manifest-path rust/Cargo.toml \
		--target $(RV32_RUST_TARGET) \
		-Z build-std=core -Z json-target-spec

verify-symbols: build
	$(MAKE) -C $(TEST_DIR) verify-symbols

tests: build
	$(MAKE) -C $(TEST_DIR) test

tests_dbg: dbg_rv32

dbg_rv32: build
	@$(MAKE) -C $(TEST_DIR) build
	@test -f "$(TEST_ELF_RV32)" || { printf "Missing ELF: %s\n" "$(TEST_ELF_RV32)" >&2; exit 1; }
	@$(QEMU_RV32) -machine virt -cpu rv32,zba=true,zbb=true,zbs=true,zcb=true \
		-bios none -nographic -kernel "$(TEST_ELF_RV32)" -s -S >/tmp/qemu-rv32.log 2>&1 & \
	QEMU_PID=$$!; \
	trap 'kill $$QEMU_PID 2>/dev/null || true; wait $$QEMU_PID 2>/dev/null || true' EXIT; \
	for i in $$(seq 1 30); do \
		if (echo >/dev/tcp/127.0.0.1/$(GDB_PORT)) 2>/dev/null; then break; fi; \
		sleep 0.1; \
	done; \
	$(GDB_RV32) -q \
		-ex "set architecture riscv:rv32" \
		-ex "target remote 127.0.0.1:$(GDB_PORT)" \
		-ex "b main" -ex "c" \
		-ex "b init_uart0" -ex "c" \
		-ex "finish" \
		-ex "printf \"init_uart0 exit code (a0) = %d (0x%x)\\n\", \$$a0, \$$a0" \
		-ex "info registers ra sp pc" \
		"$(TEST_ELF_RV32)"

# It's intended to be runned only once
setup:
	python3 -m venv $(VENV_DIR)
	$(VENV_PIP) install --upgrade pip
	$(VENV_PIP) install --upgrade cmake ninja
	@printf "\033[1;32mPreparing Tests...\033[0m\n"
	$(MAKE) -C $(TEST_DIR) setup

clean:
	@if [ -d "$(RUST_BUILD_DIR)" ]; then \
		printf "Cleaning $(RUST_BUILD_DIR)...\n"; \
		rm -rf "$(RUST_BUILD_DIR)"; \
	fi
	@if [ -d "$(C_ASM_BUILD_DIR)" ]; then \
		printf "Cleaning $(C_ASM_BUILD_DIR)...\n"; \
		rm -rf "$(C_ASM_BUILD_DIR)"; \
	fi

	cargo clean --manifest-path ./rust/Cargo.toml
	$(MAKE) -C $(TEST_DIR) clean