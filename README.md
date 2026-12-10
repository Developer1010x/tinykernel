# tinykernel

A small 32-bit x86 kernel written in C and a little assembly. It boots in QEMU, prints to the screen, reads the keyboard and runs a tiny command shell.

This was my OS project from my 3rd semester, which I recreated after a long time.

## Features

- Multiboot entry, so QEMU can load it directly
- VGA text output with scrolling and a hardware cursor
- PS/2 keyboard input
- Serial console on COM1, mirroring the screen
- Shell with `help`, `clear`, `echo` and `calc`

## Build and run

You need `gcc`, `make`, `ld` and QEMU. On Ubuntu:

    sudo apt install build-essential qemu-system-x86
    make run

Type in the QEMU window or in the terminal. Press `Ctrl+Alt+G` if the window captures your mouse or keyboard.

## Commands

| Command | Example | Output |
|---|---|---|
| `help` | `help` | Lists the commands |
| `echo <text>` | `echo hello` | `hello` |
| `calc <a> <op> <b>` | `calc 12 * 4` | `48` |
| `clear` | `clear` | Clears the screen |

`calc` supports `+ - * / %` on whole numbers.

## Documentation

- [Requirements](docs/REQUIREMENTS.md)
- [Design](docs/DESIGN.md)
