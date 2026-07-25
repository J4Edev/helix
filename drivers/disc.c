void read_disk()
{

    asm volatile(
        "mov $0x02, %ah;"
        "mov $0x01, %al;"
        "mov $0x00, %ch;"
        "mov $0x02, %cl;"
        "mov $0x00, %dh;"
        "int $0x13;"
    );
}