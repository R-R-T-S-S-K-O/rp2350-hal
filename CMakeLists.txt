cmake_minimum_required(VERSION 4.3.4)

project(
    rp2350-hal
    VERSION 0.1.0
    LANGUAGES C ASM
)

set(CMAKE_C_STANDARD 99)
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

# Flag strict applicati solo ai sorgenti C
target_compile_options(rp2350-hal
    PRIVATE
        $<$<COMPILE_LANGUAGE:C>:
            -Wall
            -Wextra
            -Werror
            -Wpedantic
            -Wshadow
            -Wconversion
            -Wsign-conversion
            -Wdouble-promotion
            -Wformat=2
            -Wundef
            -Wstrict-prototypes
            -Wmissing-prototypes
            -Wold-style-definition
            -Wnull-dereference
            -Wcast-align
            -Wswitch-enum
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
            src/riscv/riscv_picobin_block.S
    )

    target_link_options(rp2350-hal
        INTERFACE
            "-Wl,--undefined=_picobin_block"
    )
endif()