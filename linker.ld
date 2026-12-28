OUTPUT_FORMAT(elf32-i386)
ENTRY(_kernel_entry)

SECTIONS
{
    . = 0x100000;
    .text : ALIGN(4096)
    {
        *(.text)
    }
    .data : ALIGN(4096)
    {
        *(.data)
    }
    .rodata : ALIGN(4096)
    {
        *(.rodata)
    }
    .bss : ALIGN(4096)
    {
        *(.bss)
    }

    . = ALIGN(4096);
    KERNEL_END = .;
}
