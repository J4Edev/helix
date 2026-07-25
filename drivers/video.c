#include "video.h"

#define VGA_WIDTH 80
#define VGA_HEIGHT 25
#define VGA_MEMORY ((volatile unsigned short *)0xB8000)
#define WHITE_ON_BLACK 0x07

static unsigned short cursor;

static void scroll_if_needed(void)
{
    unsigned short i;

    if (cursor < VGA_WIDTH * VGA_HEIGHT) {
        return;
    }

    for (i = 0; i < VGA_WIDTH * (VGA_HEIGHT - 1); ++i) {
        VGA_MEMORY[i] = VGA_MEMORY[i + VGA_WIDTH];
    }
    for (i = VGA_WIDTH * (VGA_HEIGHT - 1); i < VGA_WIDTH * VGA_HEIGHT; ++i) {
        VGA_MEMORY[i] = (WHITE_ON_BLACK << 8) | ' ';
    }
    cursor = VGA_WIDTH * (VGA_HEIGHT - 1);
}

void clear_screen(void)
{
    unsigned short i;

    for (i = 0; i < VGA_WIDTH * VGA_HEIGHT; ++i) {
        VGA_MEMORY[i] = (WHITE_ON_BLACK << 8) | ' ';
    }
    cursor = 0;
}

void put_char(char character)
{
    if (character == '\n') {
        newline();
        return;
    }

    VGA_MEMORY[cursor++] = (WHITE_ON_BLACK << 8) | (unsigned char)character;
    scroll_if_needed();
}

void newline(void)
{
    cursor += VGA_WIDTH - (cursor % VGA_WIDTH);
    scroll_if_needed();
}

void backspace(void)
{
    if (cursor == 0 || (cursor % VGA_WIDTH) == 0) {
        return;
    }

    --cursor;
    VGA_MEMORY[cursor] = (WHITE_ON_BLACK << 8) | ' ';
}

void print(const char *text)
{
    while (*text != '\0') {
        put_char(*text++);
    }
}
