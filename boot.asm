; Helix BIOS boot sector.
; BIOS loads this sector at physical address 0x7C00.

bits 16
org 0x7C00

KERNEL_SECTORS equ 16
KERNEL_SEGMENT equ 0x1000       ; physical address 0x10000

start:
    cli
    xor ax, ax
    mov ds, ax
    mov es, ax
    mov ss, ax
    mov esp, 0x7C00            ; GCC's -m16 code uses the 32-bit stack pointer
    sti

    mov [boot_drive], dl        ; BIOS supplies the boot drive in DL

    ; Read sectors 2 through 17 into 0x1000:0x0000.
    mov ax, KERNEL_SEGMENT
    mov es, ax
    xor bx, bx
    mov ah, 0x02                ; BIOS disk service: read sectors
    mov al, KERNEL_SECTORS
    mov ch, 0                   ; cylinder 0
    mov cl, 2                   ; sector 2 (sector 1 is this boot sector)
    mov dh, 0                   ; head 0
    mov dl, [boot_drive]
    int 0x13
    jc disk_error
    cmp al, KERNEL_SECTORS
    jne disk_error

    jmp KERNEL_SEGMENT:0x0000

disk_error:
    mov si, disk_error_message
    call print_string
    cli
.halt:
    hlt
    jmp .halt

print_string:
    mov ah, 0x0E                ; BIOS teletype output
.next:
    lodsb
    test al, al
    jz .done
    int 0x10
    jmp .next
.done:
    ret

boot_drive db 0
disk_error_message db 'Disk error', 0

times 510 - ($ - $$) db 0
dw 0xAA55
