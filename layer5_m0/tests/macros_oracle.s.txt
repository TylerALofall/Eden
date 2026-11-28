# NOTE 101 - THE TUNNEL MAP v1.2 | LAYER 5 M0 | GNU as twin of tests/macros.m0
# The assembler computes sizes and addresses from labels; m0 + hex2 must match.
        .intel_syntax noprefix
        .text
ehdr:
        .byte   0x7f, 0x45, 0x4c, 0x46, 2, 1, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0
        .byte   2, 0, 0x3e, 0
        .long   1
        .long   start - ehdr + 0x400000
        .long   0
        .quad   64
        .quad   0
        .byte   0, 0, 0, 0, 0x40, 0, 0x38, 0, 1, 0, 0, 0, 0, 0, 0, 0
        .long   1, 5
        .quad   0, 0x400000, 0x400000
        .quad   prog_end - ehdr
        .quad   prog_end - ehdr
        .quad   0x1000
start:
        mov     ebx, 3
lp:
        mov     eax, 1
        mov     edi, eax
        mov     esi, msg - ehdr + 0x400000
        mov     edx, 9
        syscall
        dec     ebx
        jnz     lp
        mov     eax, 60
        xor     edi, edi
        syscall
msg:
        .ascii  "M0 works\n"
data:
        .long   -1, 4294967295, -2147483648, 0
prog_end:
