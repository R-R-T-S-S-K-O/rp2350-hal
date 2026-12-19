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

.PHONY: clean all build setup tests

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

tests:
	$(MAKE) -C tests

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
	$(MAKE) -C tests clean