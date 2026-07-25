#define VIDEO_MEMORY 0xB8000

unsigned short * video = (unsigned short)*VIDEO_MEMORY;

int cursor = 0;

void clear_screen() {

    for(int i = 0; i < 80 * 25; i++) {
        video[i] = (0x07 << 8) | ' ';
    }
}

void put_char(char c) {
    video[cursor] = (0x07 << 8) | c;
    cursor++;

}

void print(char* text) {
    while(*text) {
        put_char(*text);
        text++;
    }
}

void newline() {
    cursor += 80 - (cursor % 80);
}