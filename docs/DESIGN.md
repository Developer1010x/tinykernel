# Design

## Overview

```mermaid
flowchart TD
    Q[QEMU Multiboot loader] --> B[boot.S: set up stack]
    B --> K[kernel.c: kmain]
    K --> I[console_init]
    K --> S[shell_run]
    S <--> C[console.c]
    C <--> V[VGA text buffer]
    C <--> KB[PS/2 keyboard]
    C <--> SP[COM1 serial port]
```

## Source layout

| File | Purpose |
|---|---|
| `src/boot.S` | Multiboot header, stack and entry point |
| `src/kernel.c` | `kmain`: starts the console and the shell |
| `src/console.c`, `console.h` | Screen output, keyboard and serial input |
| `src/shell.c`, `shell.h` | Line editing and commands |
| `src/io.h` | `inb` and `outb` port access |
| `linker.ld` | Memory layout |
| `Makefile` | Build and run |

## Boot process

1. The loader finds the Multiboot header (magic `0x1BADB002`, no flags) at the start of the image.
2. It loads the kernel at 1 MiB and jumps to `_start` in 32-bit protected mode with interrupts off.
3. `_start` points `esp` at a 16 KiB stack in `.bss` and calls `kmain`.
4. If `kmain` ever returns, the CPU is halted.

The kernel does not set up its own GDT or IDT yet. It keeps using the flat segments left by the loader.

## Memory layout

Set by `linker.ld`, starting at 1 MiB: `.text` (Multiboot header first), `.rodata`, `.data`, then `.bss`. There is no heap or paging.

## Console

### Screen

The VGA text buffer at `0xB8000` holds 80x25 cells of two bytes each: character and colour (light grey on black). Writing past the last row copies every row up by one. The cursor is moved through ports `0x3D4` and `0x3D5`.

### Serial port

COM1 (`0x3F8`) runs at 38400 baud, 8N1. Everything printed is also sent here, and input is accepted from it.

### Keyboard

`console_getc` polls the serial port and the PS/2 controller (status `0x64`, data `0x60`) in turn. Scancodes (set 1) are mapped to a US layout. Shift is tracked only to produce `+`, `*` and `%`.

## Shell

Input is collected in a 128-byte buffer (127 characters plus the terminator), with Backspace support. On Enter the first word is matched against the command names.

`calc` reads `<number> <operator> <number>`:

- Each number may have a leading `-`, and its digits must not exceed 2147483647.
- Overflow in `+`, `-` and `*` is caught with GCC's checked arithmetic built-ins.
- Division and remainder by zero are rejected.

## Compiler flags

| Flag | Why |
|---|---|
| `-m32` | Build 32-bit code |
| `-ffreestanding` | No standard library or hosted environment |
| `-fno-pie` | Fixed load address |
| `-fno-stack-protector` | There is no runtime support for it |
| `-fno-asynchronous-unwind-tables` | No unwind data needed |
| `-mgeneral-regs-only` | No FPU or SSE, which are not initialised |

## Testing

Checked in QEMU: commands were sent over the serial port, keys were pressed through the QEMU monitor, and screenshots were used to check scrolling and `clear`. There is no automated test suite in the repository.

## Limitations

- Input is polled, so the CPU is always busy
- Lowercase letters only
- No interrupts, memory manager, tasks or filesystem
- `ld` warns that the single load segment is readable, writable and executable

## Roadmap

1. Own GDT and IDT, keyboard interrupts and a timer
2. Memory management
3. Multitasking
