#include "drivers/keyboard.h"
#include "drivers/video.h"
#include "shell.h"

#define COMMAND_SIZE 16

static int strings_equal(const char *left, const char *right)
{
    while (*left != '\0' && *left == *right) {
        ++left;
        ++right;
    }
    return *left == *right;
}

static void run_command(const char *command)
{
    if (strings_equal(command, "status")) {
        print("OS STATUS: WORKING");
    } else {
        print("UNKNOWN COMMAND");
    }
}

void shell(void)
{
    char command[COMMAND_SIZE];
    unsigned short length;
    char character;

    for (;;) {
        print("> ");
        length = 0;

        for (;;) {
            character = keyboard_read_char();

            if (character == 0) {
                continue;
            }
            if (character == '\n') {
                command[length] = '\0';
                newline();
                break;
            }
            if (character == '\b') {
                if (length > 0) {
                    --length;
                    backspace();
                }
                continue;
            }
            if (length < COMMAND_SIZE - 1) {
                command[length++] = character;
                put_char(character);
            }
        }

        run_command(command);
        newline();
    }
}
