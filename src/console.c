/* VGA text output and keyboard input, mirrored on the first serial port */
#include <stdint.h>
#include "console.h"
#include "io.h"

#define COLS 80
#define ROWS 25
#define ATTR 0x0700
#define COM1 0x3F8

static volatile uint16_t *const vga = (uint16_t *)0xB8000;
static int row, col;

static void move_cursor(void)
{
    uint16_t pos = row * COLS + col;

    outb(0x3D4, 0x0F);
    outb(0x3D5, pos & 0xFF);
    outb(0x3D4, 0x0E);
    outb(0x3D5, pos >> 8);
}

static void scroll(void)
{
    for (int i = 0; i < COLS * (ROWS - 1); i++)
        vga[i] = vga[i + COLS];
    for (int i = COLS * (ROWS - 1); i < COLS * ROWS; i++)
        vga[i] = ATTR | ' ';
    row = ROWS - 1;
}

static void serial_putc(char c)
{
    while (!(inb(COM1 + 5) & 0x20))
        ;
    outb(COM1, c);
}

void console_clear(void)
{
    for (int i = 0; i < COLS * ROWS; i++)
        vga[i] = ATTR | ' ';
    row = col = 0;
    move_cursor();
}

void console_init(void)
{
    outb(COM1 + 1, 0x00);   /* no interrupts */
    outb(COM1 + 3, 0x80);   /* set baud divisor */
    outb(COM1 + 0, 0x03);   /* 38400 */
    outb(COM1 + 1, 0x00);
    outb(COM1 + 3, 0x03);   /* 8N1 */
    outb(COM1 + 2, 0xC7);   /* enable FIFO */
    console_clear();
}

void console_putc(char c)
{
    if (c == '\n') {
        serial_putc('\r');
        serial_putc('\n');
        col = 0;
        row++;
    } else if (c == '\b') {
        if (col > 0) {
            col--;
            vga[row * COLS + col] = ATTR | ' ';
            serial_putc('\b');
            serial_putc(' ');
            serial_putc('\b');
        }
    } else {
        serial_putc(c);
        vga[row * COLS + col] = ATTR | (uint8_t)c;
        if (++col == COLS) {
            col = 0;
            row++;
        }
    }
    if (row == ROWS)
        scroll();
    move_cursor();
}

void console_puts(const char *s)
{
    while (*s)
        console_putc(*s++);
}

void console_putint(long value)
{
    char buf[12];
    int n = 0;
    unsigned long v = value;

    if (value < 0) {
        console_putc('-');
        v = -v;
    }
    do {
        buf[n++] = '0' + v % 10;
        v /= 10;
    } while (v);
    while (n)
        console_putc(buf[--n]);
}

/* US layout, unshifted keys only (scancode set 1) */
static const char keymap[58] = {
    0, 0, '1', '2', '3', '4', '5', '6', '7', '8', '9', '0', '-', '=', '\b',
    0, 'q', 'w', 'e', 'r', 't', 'y', 'u', 'i', 'o', 'p', '[', ']', '\n',
    0, 'a', 's', 'd', 'f', 'g', 'h', 'j', 'k', 'l', ';', '\'', '`',
    0, '\\', 'z', 'x', 'c', 'v', 'b', 'n', 'm', ',', '.', '/', 0, '*', 0, ' '
};

char console_getc(void)
{
    static int shift;

    for (;;) {
        if (inb(COM1 + 5) & 0x01) {
            char c = inb(COM1);
            if (c == '\r')
                return '\n';
            if (c == 127)
                return '\b';
            return c;
        }
        if (!(inb(0x64) & 0x01))
            continue;

        uint8_t code = inb(0x60);
        if (code == 0x2A || code == 0x36) {
            shift = 1;
        } else if (code == 0xAA || code == 0xB6) {
            shift = 0;
        } else if (code < sizeof(keymap) && keymap[code]) {
            /* just enough shifting for calculator input */
            if (shift && code == 0x0D)
                return '+';
            if (shift && code == 0x09)
                return '*';
            if (shift && code == 0x06)
                return '%';
            return keymap[code];
        }
    }
}
