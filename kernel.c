#include "drivers/video.h"
#include "shell.h"

void kernel_main(void)
{
    clear_screen();
    print("Helix CLI");
    newline();
    newline();

    shell();

    for (;;) {
        __asm__ volatile ("hlt");
    }
}
