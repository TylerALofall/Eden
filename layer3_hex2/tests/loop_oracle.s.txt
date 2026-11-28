# NOTE 101 - THE TUNNEL MAP v1.2 | LAYER 3 HEX2 | GNU as twin of tests/loop.hex2
# The assembler computes every label distance; hex2 must produce the same bytes.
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
        .quad   0, 0x400000, 0x400000, 181, 181, 0x1000
start:
        jmp     begin
        .byte   0xcc, 0xcc
begin:
        mov     ebx, 3
lp:
        mov     eax, 1
        mov     edi, eax
        mov     esi, msg - ehdr + 0x400000
        mov     edx, 5
        syscall
        dec     ebx
        jnz     lp
        call    finish
        .byte   0xcc
finish:
        mov     eax, 60
        xor     edi, edi
        syscall
msg:
        .ascii  "hex2\n"
table:
        .long   start - ehdr + 0x400000
        .long   start - (. + 4)
        .byte   table - (. + 1)
loop_end:
