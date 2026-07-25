CC = gcc
LD = ld
OBJCOPY = objcopy
NASM = nasm

BUILD = build
KERNEL_SECTORS = 16
KERNEL_BYTES = $(shell echo $$(( $(KERNEL_SECTORS) * 512 )))
CFLAGS = -m16 -march=i386 -ffreestanding -fno-pie -fno-stack-protector \
         -fno-asynchronous-unwind-tables -fno-unwind-tables -Wall -Wextra -Os

KERNEL_OBJECTS = $(BUILD)/kernel.o $(BUILD)/shell.o $(BUILD)/video.o $(BUILD)/keyboard.o

all: $(BUILD)/helix.img

$(BUILD):
	mkdir -p $(BUILD)

$(BUILD)/boot.bin: boot.asm | $(BUILD)
	$(NASM) -f bin boot.asm -o $@

$(BUILD)/kernel.o: kernel.c drivers/video.h shell.h | $(BUILD)
	$(CC) $(CFLAGS) -c $< -o $@

$(BUILD)/shell.o: shell.c shell.h drivers/keyboard.h drivers/video.h | $(BUILD)
	$(CC) $(CFLAGS) -c $< -o $@

$(BUILD)/video.o: drivers/video.c drivers/video.h | $(BUILD)
	$(CC) $(CFLAGS) -c $< -o $@

$(BUILD)/keyboard.o: drivers/keyboard.c drivers/keyboard.h | $(BUILD)
	$(CC) $(CFLAGS) -c $< -o $@

$(BUILD)/kernel.elf: $(KERNEL_OBJECTS) linker.ld
	$(LD) -m elf_i386 -T linker.ld -o $@ $(KERNEL_OBJECTS)

$(BUILD)/kernel.bin: $(BUILD)/kernel.elf
	$(OBJCOPY) -O binary $< $@
	@test $$(wc -c < $@) -le $(KERNEL_BYTES) || (echo "Kernel is larger than $(KERNEL_SECTORS) sectors"; rm -f $@; false)

$(BUILD)/kernel.padded: $(BUILD)/kernel.bin
	cp $< $@
	truncate -s $(KERNEL_BYTES) $@

$(BUILD)/helix.img: $(BUILD)/boot.bin $(BUILD)/kernel.padded
	cat $(BUILD)/boot.bin $(BUILD)/kernel.padded > $@

run: $(BUILD)/helix.img
	qemu-system-i386 -drive format=raw,file=$(BUILD)/helix.img

clean:
	rm -rf $(BUILD)

.PHONY: all run clean
