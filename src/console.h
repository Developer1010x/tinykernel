#ifndef CONSOLE_H
#define CONSOLE_H

void console_init(void);
void console_clear(void);
void console_putc(char c);
void console_puts(const char *s);
void console_putint(long value);
char console_getc(void);

#endif
