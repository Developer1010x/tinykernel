#include "console.h"
#include "shell.h"

void kmain(void)
{
    console_init();
    console_puts("tinykernel\ntype help for commands\n\n");
    shell_run();
}
