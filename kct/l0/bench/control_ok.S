/* NOTE 101 - THE TUNNEL MAP v1.2 | KCT LIB | HARNESS CONTROL (test equipment, never L0, never in an image): proves the QEMU + GRUB bench prints COM1 bytes */
.section .multiboot2, "a"
.align 8
mb2_start:
.long 0xE85250D6
.long 0
.long mb2_end - mb2_start
.long -(0xE85250D6 + 0 + (mb2_end - mb2_start))
.word 0, 0
.long 8
mb2_end:
.section .text
.code32
.globl _start
_start:
    cli
    mov $0x3F8, %dx
    mov $msg, %esi
1:  lodsb
    test %al, %al
    jz 2f
    outb %al, %dx
    jmp 1b
2:  hlt
    jmp 2b
.section .rodata
msg: .asciz "harness ok\r\n"
