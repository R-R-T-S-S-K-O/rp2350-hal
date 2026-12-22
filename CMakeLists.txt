# SPDX-License-Identifier: MPL-2.0
#
# Copyright (c) 2026 R.R.T.S.S.K.O
#
# This Source Code Form is subject to the terms of the Mozilla Public
# License, v. 2.0. If a copy of the MPL was not distributed with this
# file, You can obtain one at https://mozilla.org/MPL/2.0/.

cmake_minimum_required(VERSION 4.5.1)

project(
    rp2350-hal
    VERSION 0.1.0
    LANGUAGES C ASM
)

set(CMAKE_C_STANDARD 99)            # Using C 99 standard
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_C_EXTENSIONS OFF)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

set(SUPPORTED_ARCH "riscv32" "armv8m")
set(TARGET_ARCH "riscv32" CACHE STRING "Target architecture (${SUPPORTED_ARCH})")

if(NOT TARGET_ARCH IN_LIST SUPPORTED_ARCH)
    message(FATAL_ERROR "Unsupported TARGET_ARCH='${TARGET_ARCH}'. Must be one of: ${SUPPORTED_ARCH}")
endif()

add_library(rp2350-hal STATIC)

target_include_directories(rp2350-hal
    PUBLIC
        "${CMAKE_CURRENT_SOURCE_DIR}/include"
    PRIVATE
        "${CMAKE_CURRENT_SOURCE_DIR}/src"
)

target_link_directories(rp2350-hal
    PUBLIC
        "${CMAKE_CURRENT_SOURCE_DIR}/linker"
)

# Apply strict static analysis and compiler warnings exclusively to C source files
# within this target without propagating them to dependent targets (PRIVATE).
target_compile_options(rp2350-hal
    PRIVATE
        $<$<COMPILE_LANGUAGE:C>:
            # Standard and strict baseline warnings
            -Wall                   # Enable standard set of common compiler warnings
            -Wextra                 # Enable additional warnings not covered by -Wall
            -Werror                 # Treat all compiler warnings as build-halting errors
            -Wpedantic              # Enforce strict ISO C standard compliance

            # Scope and variable shadowing
            -Wshadow                # Warn when a local variable shadows an outer variable or parameter

            # Implicit type conversions and floating-point promotions
            -Wconversion            # Warn on implicit conversions that may alter a value
            -Wsign-conversion       # Warn on implicit conversions between signed and unsigned types
            -Wdouble-promotion      # Warn when a float is implicitly promoted to double (avoids soft-float overhead)

            # Format strings and preprocessor safety
            -Wformat=2              # Enable strict security checks on printf/scanf format strings
            -Wundef                 # Warn if an undefined identifier is evaluated in an #if directive

            # Function prototypes and declarations (MISRA / embedded style)
            -Wstrict-prototypes     # Require explicit parameter types in function declarations (e.g., void foo(void))
            -Wmissing-prototypes    # Require a prior prototype declaration for every global function
            -Wold-style-definition  # Reject obsolete K&R-style function definitions

            # Memory safety, alignment, and control flow
            -Wnull-dereference      # Warn on code paths that dereference a NULL pointer
            -Wcast-align            # Warn on pointer casts that increase alignment requirements
            -Wswitch-enum           # Require switch statements on enums to explicitly handle all enumerators
        >
)

if(CMAKE_C_COMPILER_ID MATCHES "Clang")
    target_compile_options(rp2350-hal PRIVATE $<$<COMPILE_LANGUAGE:C>:-fstack-size-section>)
elseif(CMAKE_C_COMPILER_ID STREQUAL "GNU")
    target_compile_options(rp2350-hal PRIVATE $<$<COMPILE_LANGUAGE:C>:-fstack-usage>)
endif()

if(TARGET_ARCH STREQUAL "riscv32")
    target_sources(rp2350-hal
        PRIVATE
            src/gpios.c
            src/riscv/riscv_picobin_block.S
            src/uart.c
            src/rp2350_hal.c
            src/clocks.c
    )

    target_link_options(rp2350-hal
        INTERFACE
            "-Wl,--undefined=_picobin_block"
    )
endif()