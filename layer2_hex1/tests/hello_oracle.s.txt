# NOTE 101 - THE TUNNEL MAP v1.2 | LAYER 2 HEX1 | label test program, GNU as twin of hello.hex1
# The assembler computes every label address; hex1 must produce the same bytes.
        .intel_syntax noprefix
        .text
ehdr:
        .byte   0x7f, 0x45, 0x4c, 0x46, 2, 1, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0
        .byte   2, 0, 0x3e, 0, 1, 0, 0, 0
        .long   start - ehdr + 0x400000
        .long   0
        .quad   64
        .quad   0
        .byte   0, 0, 0, 0, 0x40, 0, 0x38, 0, 1, 0, 0, 0, 0, 0, 0, 0
        .long   1, 5
        .quad   0, 0x400000, 0x400000, 172, 172, 0x1000
start:
        mov     eax, 1
        mov     edi, eax
        mov     esi, msg - ehdr + 0x400000
        mov     edx, 12
        syscall
        mov     eax, 60
        xor     edi, edi
        syscall
msg:
        .ascii  "Hello, hex1\n"
table:
        .long   start - ehdr + 0x400000
        .long   msg - ehdr + 0x400000
        .long   table - ehdr + 0x400000
hello_end:
