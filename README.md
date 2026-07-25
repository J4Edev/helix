# Helix

Helix is a deliberately tiny, bootable x86 OS. It has no Linux kernel, GRUB,
libc, filesystem, or scheduler. It boots through the BIOS, displays a VGA text
shell, and recognizes one command:

```
Helix CLI

> status
OS STATUS: WORKING
```

Any other command prints `UNKNOWN COMMAND`.

## Files

```
boot.asm            BIOS boot sector: loads the C kernel and jumps to it
kernel.c            kernel entry point: clears VGA and starts the shell
shell.c / shell.h    command input and the `status` command
drivers/video.c      VGA 80x25 text output
drivers/keyboard.c   PS/2 keyboard scan-code input
linker.ld            places the kernel at physical address 0x10000
Makefile             builds the raw bootable disk image
```

The older `user/` and `drivers/disc.*` experiments are not part of the build.

## Prerequisites

Build in a Linux shell (including WSL) with `gcc` that supports `-m16`, GNU
`binutils`, NASM, GNU Make, and QEMU installed. On Ubuntu/WSL:

```sh
sudo apt install build-essential nasm qemu-system-x86
```

## Build and run

```sh
make
qemu-system-i386 -drive format=raw,file=build/helix.img
# or: make run
```

In QEMU, type `status` using lowercase letters and press Enter.

## Boot flow

1. BIOS reads the first disk sector into memory at `0x7C00` and starts
   `boot.asm`.
2. The boot sector uses BIOS interrupt `0x13` to load the next 16 sectors into
   memory at `0x10000`.
3. It far-jumps to `0x1000:0`, which is `kernel_main()` in the 16-bit C kernel.
4. `kernel_main()` clears VGA text memory at `0xB8000`, writes the banner, and
   enters `shell()`.
5. The shell polls keyboard ports `0x64` and `0x60`, echoes input, and compares
   it with `status`.

The kernel must fit in 16 sectors (8192 bytes); the Makefile checks this.
