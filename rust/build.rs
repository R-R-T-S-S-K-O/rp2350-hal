use std::env;
use std::fs;
use std::path::PathBuf;

fn main() {
    let manifest_dir = PathBuf::from(env::var_os("CARGO_MANIFEST_DIR").unwrap());
    let out_dir = PathBuf::from(env::var_os("OUT_DIR").unwrap());
    let target = env::var("TARGET").unwrap();

    // Supporta sia un crate self-contained (crates.io) sia la sottocartella `rust/` (path / git).
    let hal_root = if manifest_dir.join("CMakeLists.txt").exists() {
        manifest_dir
    } else {
        manifest_dir
            .parent()
            .expect("rp2350-hal manifest directory has no parent")
            .to_path_buf()
    }
    .canonicalize()
    .expect("Failed to canonicalize rp2350-hal root directory");

    // Evita che i flag Rust finiscano nella build CMake.
    unsafe {
        env::set_var("CARGO_ENCODED_RUSTFLAGS", "");
    }

    // Configura la build CMake della libreria HAL in C.
    let mut cfg = cmake::Config::new(&hal_root);
    cfg.no_build_target(true)
        .cflag("")
        .asmflag("")
        .always_configure(false);

    // Usa Ninja del Pico SDK se presente, senza hardcodare il nome utente.
    if let Some(home) = env::var_os("HOME") {
        let pico_ninja = PathBuf::from(home).join(".pico-sdk/ninja/v1.13.2/ninja");
        if pico_ninja.exists() {
            cfg.define("CMAKE_MAKE_PROGRAM", pico_ninja);
        }
    }

    // Seleziona toolchain CMake e architettura in base al target Rust.
    let is_riscv32 = target.contains("riscv32");
    if is_riscv32 {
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

    // Link della libreria statica (si propaga ai crate dipendenti).
    // Su RISC-V `+whole-archive` forza l'estrazione del `.o` che contiene `_picobin_block`
    // anche se nessun simbolo Rust lo richiama direttamente.
    println!(
        "cargo::rustc-link-search=native={}",
        dst.join("build").display()
    );
    if is_riscv32 {
        println!("cargo::rustc-link-lib=static:+whole-archive=rp2350-hal");
    } else {
        println!("cargo::rustc-link-lib=static=rp2350-hal");
    }

    // Copia memory.x in OUT_DIR: sicuro anche con cache read-only di git/crates.io.
    let memory_x_src = hal_root.join("linker/memory.x");
    let memory_x_dst = out_dir.join("memory.x");
    fs::copy(&memory_x_src, &memory_x_dst).unwrap_or_else(|e| {
        panic!(
            "Failed to copy {} to {}: {e}",
            memory_x_src.display(),
            memory_x_dst.display()
        )
    });

    // `rustc-link-search` si propaga in automatico: ai crate dipendenti basta `INCLUDE memory.x`.
    println!("cargo::rustc-link-search={}", out_dir.display());
    // Espone anche `DEP_RP2350_HAL_LINKER_DIR` (richiede `links = "rp2350-hal"` in Cargo.toml).
    println!("cargo::metadata=linker_dir={}", out_dir.display());

    // Riesegue la build se cambiano sorgenti C, header, file CMake o memory.x.
    println!(
        "cargo::rerun-if-changed={}",
        hal_root.join("CMakeLists.txt").display()
    );
    println!(
        "cargo::rerun-if-changed={}",
        hal_root.join("cmake").display()
    );
    println!(
        "cargo::rerun-if-changed={}",
        hal_root.join("include").display()
    );
    println!(
        "cargo::rerun-if-changed={}",
        hal_root.join("src").display()
    );
    println!("cargo::rerun-if-changed={}", memory_x_src.display());
}