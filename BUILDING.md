# Building MiniOS

This project is intended to build from a Linux or WSL Ubuntu shell.

Install the required tools:

```sh
sudo apt update
sudo apt install build-essential gcc-multilib g++-multilib make nasm qemu-system-x86 xorriso mtools git
```

Build and run:

```sh
make
make run
```

The Makefile defaults to the standard Ubuntu `g++` and `ld` with `-m32`.
If you have a cross toolchain installed, you can still use it:

```sh
make CXX=i686-elf-g++ LD=i686-elf-ld
```

Generated files include `kernel.img`, `os.iso`, and compiled objects under the source tree.
