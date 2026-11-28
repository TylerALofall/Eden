/* NOTE 101 - THE TUNNEL MAP v1.2 | KCT LIB | HARNESS CONTROL (test equipment, never L0, never in an image): a fault with an empty IDT must end QEMU (-no-reboot) */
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
    lidt zero_idtr
    ud2
2:  hlt
    jmp 2b
.section .rodata
.align 8
zero_idtr: .word 0
.long 0
