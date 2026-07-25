

unsigned char read_keyboard() {

    unsigned char status;

    while(1) {
        asm volatile(
            "inb $0x64, %0"
            : "=a"(status)
        );

        if(status & 1){
            asm volatile(
                "inb $0x60, %0"
                : "=a"(key)
            );

            return key;

        }
    }
}

char keyboard_map(unsigned char key){

    switch(key) 
    {
        case 0x1E:
        return 'a';

        case 0x30:
        return "b";

        case 0x2E:
        return "c";

        case 0x39:
        return ' ';

        case 0x1C:
        return '\n';

        default:
        return 0;
    }
}