/*
 * arch/x86_64/kernel.ld
 *
 * Explicit physical memory layout for Shakti's Home (Milestone 1).
 * Loaded at 1 MiB (0x00100000) with 4 KiB page alignment.
 * Multiboot2 header is placed in the first 32 KiB as required by spec.
 */
OUTPUT_FORMAT(elf64-x86-64)
OUTPUT_ARCH(i386:x86-64)
ENTRY(_start)

SECTIONS
{
    . = 0x00100000;
    __kernel_phys_start = .;

    .text ALIGN(4K) : {
        KEEP(*(.multiboot2))
        *(.text .text.*)
    }

    .rodata ALIGN(4K) : {
        *(.rodata .rodata.*)
    }

    .data ALIGN(4K) : {
        *(.data .data.*)
    }

    .bss ALIGN(4K) : {
        __bss_start = .;
        *(COMMON)
        *(.bss .bss.*)
        . = ALIGN(8);
        __bss_end = .;
    }

    . = ALIGN(4K);
    __kernel_phys_end = .;

    /DISCARD/ : {
        *(.eh_frame)
        *(.note .note.*)
        *(.comment)
    }
}
