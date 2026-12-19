{ pkgs ? import <nixpkgs> {} }:

pkgs.mkShell {
  packages = with pkgs; [
    # C / C++ & Assembly
    gcc
    clang
    cmake
    gnumake
    gdb
    nasm
    binutils

    # Rust
    rustup

    # Ada
    gnat
    gprbuild

    # Haskell
    ghc

    # MATLAB alternative (Octave)
    octave

    # JavaScript / TypeScript
    nodejs
    typescript
  ];
}

# setelah itu jalankan:
# rustup default stable
