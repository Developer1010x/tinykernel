/* A very small command shell */
#include <stddef.h>
#include "console.h"
#include "shell.h"

#define LINE_MAX 128

/* Returns the text after the command name, or NULL if it does not match */
static const char *match(const char *line, const char *cmd)
{
    while (*cmd)
        if (*line++ != *cmd++)
            return NULL;
    if (*line && *line != ' ')
        return NULL;
    while (*line == ' ')
        line++;
    return line;
}

/* Returns 1 on success, 0 if there is no number, -1 if it does not fit */
static int read_number(const char **p, long *out)
{
    const char *s = *p;
    long sign = 1, value = 0;

    while (*s == ' ')
        s++;
    if (*s == '-') {
        sign = -1;
        s++;
    }
    if (*s < '0' || *s > '9')
        return 0;
    while (*s >= '0' && *s <= '9') {
        if (value > (2147483647L - (*s - '0')) / 10)
            return -1;
        value = value * 10 + (*s++ - '0');
    }
    *out = sign * value;
    *p = s;
    return 1;
}

static void calc(const char *s)
{
    long a, b, result;
    int overflow = 0;
    int status;
    char op;

    status = read_number(&s, &a);
    if (status != 1)
        goto bad_number;
    while (*s == ' ')
        s++;
    op = *s;
    if (op)
        s++;
    status = read_number(&s, &b);
    if (status != 1)
        goto bad_number;
    while (*s == ' ')
        s++;
    if (*s)
        goto usage;

    switch (op) {
    case '+': overflow = __builtin_add_overflow(a, b, &result); break;
    case '-': overflow = __builtin_sub_overflow(a, b, &result); break;
    case '*': overflow = __builtin_mul_overflow(a, b, &result); break;
    case '/':
    case '%':
        if (b == 0) {
            console_puts("cannot divide by zero\n");
            return;
        }
        result = op == '/' ? a / b : a % b;
        break;
    default:
        goto usage;
    }
    if (overflow) {
        console_puts("result too large\n");
        return;
    }
    console_putint(result);
    console_putc('\n');
    return;

bad_number:
    if (status < 0) {
        console_puts("number too large\n");
        return;
    }
usage:
    console_puts("usage: calc <number> <+ - * / %> <number>\n");
}

static void run(const char *line)
{
    const char *args;

    if (!*line)
        return;
    if (match(line, "help"))
        console_puts("commands: help, clear, echo, calc\n");
    else if (match(line, "clear"))
        console_clear();
    else if ((args = match(line, "echo"))) {
        console_puts(args);
        console_putc('\n');
    } else if ((args = match(line, "calc")))
        calc(args);
    else
        console_puts("unknown command, try help\n");
}

void shell_run(void)
{
    char line[LINE_MAX];
    int len = 0;

    console_puts("> ");
    for (;;) {
        char c = console_getc();

        if (c == '\n') {
            console_putc('\n');
            line[len] = '\0';
            run(line);
            len = 0;
            console_puts("> ");
        } else if (c == '\b') {
            if (len > 0) {
                len--;
                console_putc('\b');
            }
        } else if (c >= ' ' && len < LINE_MAX - 1) {
            line[len++] = c;
            console_putc(c);
        }
    }
}
