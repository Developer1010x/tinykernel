# Requirements

## Purpose

A small x86 kernel for learning how a computer starts and how a kernel talks to the screen and keyboard.

## Functional requirements

| ID | Requirement |
|---|---|
| F1 | Boot through Multiboot in 32-bit protected mode. |
| F2 | Print text to the VGA screen, scroll it and move the cursor. |
| F3 | Mirror output to the COM1 serial port and accept input from it. |
| F4 | Read the PS/2 keyboard. |
| F5 | Provide a prompt with line editing using Backspace. |
| F6 | `help` lists the commands, `echo` prints its text and `clear` clears the screen. |
| F7 | `calc` evaluates `<number> <operator> <number>` for `+ - * / %`. |
| F8 | Report division by zero, overflow, numbers that are too large and unknown commands. |

## Non-functional requirements

| ID | Requirement |
|---|---|
| N1 | Builds with GCC, GNU ld and Make |
| N2 | Runs in `qemu-system-i386` |
| N3 | Uses no standard library, FPU or SSE |

## Out of scope for this version

- Interrupts and timers
- Memory management and paging
- Multitasking
- A file system
