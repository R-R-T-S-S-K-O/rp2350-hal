# cmake/toolchains/rv32-toolchain.cmake
set(CMAKE_SYSTEM_NAME Generic)
set(CMAKE_SYSTEM_PROCESSOR riscv32)

find_program(CLANG_BIN NAMES clang REQUIRED)
find_program(LLD_BIN NAMES ld.lld REQUIRED)
find_program(LLVM_AR_BIN NAMES llvm-ar REQUIRED)
find_program(LLVM_RANLIB_BIN NAMES llvm-ranlib REQUIRED)

set(CMAKE_C_COMPILER ${CLANG_BIN})
set(CMAKE_ASM_COMPILER ${CLANG_BIN})
set(CMAKE_AR ${LLVM_AR_BIN})
set(CMAKE_RANLIB ${LLVM_RANLIB_BIN})
set(CMAKE_LINKER ${LLD_BIN})

set(CMAKE_TRY_COMPILE_TARGET_TYPE STATIC_LIBRARY)

set(RV32_TRIPLE "--target=riscv32-unknown-none-elf")
set(RV32_ARCH   "-march=rv32imac_zicsr_zifencei -mabi=ilp32")

set(COMMON_FLAGS "${RV32_TRIPLE} ${RV32_ARCH} -ffreestanding -fno-builtin -nostdlib -fno-common -ffunction-sections -fdata-sections")

set(CMAKE_C_FLAGS_INIT "${COMMON_FLAGS}")
set(CMAKE_ASM_FLAGS_INIT "${RV32_TRIPLE} ${RV32_ARCH}")
set(CMAKE_EXE_LINKER_FLAGS_INIT "${RV32_TRIPLE} -fuse-ld=lld")