use std::env;
use std::path::{Path, PathBuf};

fn main() {
    let manifest_dir = PathBuf::from(env::var("CARGO_MANIFEST_DIR").unwrap());
    let hal_root = manifest_dir.parent().unwrap().canonicalize().unwrap();
    let target = env::var("TARGET").unwrap();

    unsafe {
        env::set_var("CARGO_ENCODED_RUSTFLAGS", "");
    }

    let mut cfg = cmake::Config::new(&hal_root);
    cfg.no_build_target(true)
        .cflag("")
        .asmflag("")
        .always_configure(false);

    let pico_ninja = Path::new("/home/ale/.pico-sdk/ninja/v1.13.2/ninja");
    if pico_ninja.exists() {
        cfg.define("CMAKE_MAKE_PROGRAM", pico_ninja);
    }

    if target.contains("riscv32") {
        let toolchain = hal_root.join("cmake/toolchains/rv32-toolchain.cmake");
        cfg.define("CMAKE_TOOLCHAIN_FILE", toolchain)
            .define("TARGET_ARCH", "riscv32")
            .define("CMAKE_C_COMPILER_TARGET", "riscv32-unknown-none-elf")
            .define("CMAKE_ASM_COMPILER_TARGET", "riscv32-unknown-none-elf");
    } else if target.contains("thumbv8m") {
        cfg.define("TARGET_ARCH", "armv8m");
    } else {
        panic!("Unsupported Rust target for rp2350-hal: {target}");
    }

    let dst = cfg.build();

    println!("cargo:rustc-link-search=native={}/build", dst.display());
    println!("cargo:rustc-link-lib=static=rp2350-hal");

    if target.contains("riscv32") {
        println!("cargo:rustc-link-arg=--undefined=_picobin_block");
    }

    let linker_dir = hal_root.join("linker");
    println!("cargo:linker_dir={}", linker_dir.display());

    println!("cargo:rerun-if-changed={}", hal_root.join("CMakeLists.txt").display());
    println!("cargo:rerun-if-changed={}", hal_root.join("include").display());
    println!("cargo:rerun-if-changed={}", hal_root.join("src").display());
    println!("cargo:rerun-if-changed={}", linker_dir.join("memory.x").display());
}