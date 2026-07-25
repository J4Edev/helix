gcc -m32 -ffreestanding \
-c kernel.c \
drivers/video.c \
drivers/keyboard.c \
drivers/disk.c \
user/shell.c \
lib/string.c