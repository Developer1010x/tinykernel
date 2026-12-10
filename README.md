# tinykernel

A small 32-bit x86 kernel written in C, booted with Multiboot in QEMU.

- VGA text output and polled PS/2 keyboard input
- Serial console on COM1
- A shell with `help`, `clear`, `echo` and `calc`

## Build and run

    sudo apt install qemu-system-x86
    make run
