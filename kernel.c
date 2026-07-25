#include "drivers/video.h"
#include "drivers/keyboard.h"
#include "user/shell.h"


void kernel_main()
{

    clear_screen();


    print("Starting MYOS...");
    newline();


    shell();


    while(1)
    {

    }

}