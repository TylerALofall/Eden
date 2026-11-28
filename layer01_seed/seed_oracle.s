# NOTE 101 - THE TUNNEL MAP v1.2 | LAYER 0+1 THE SEED / HEX0 | oracle source, GNU as syntax (R3 dual encoding)
#
# The same instructions as seed.hex0, written as mnemonics so the host
# assembler encodes them independently. Header fields e_entry and
# p_filesz/p_memsz are computed by the assembler from labels; every other
# header byte is author data (no outside check, disclosed per R3).
#
# Build:  as --64 -o seed_oracle.o seed_oracle.s
#         objcopy -O binary -j .text seed_oracle.o seed_oracle.bin

        .intel_syntax noprefix
        .text
ehdr:
        .byte   0x7f, 0x45, 0x4c, 0x46, 2, 1, 1, 0
        .byte   0, 0, 0, 0, 0, 0, 0, 0
        .short  2
        .short  0x3e
        .long   1
        .quad   _start - ehdr + 0x400000
        .quad   phdr - ehdr
        .quad   0
        .long   0
        .short  phdr - ehdr
        .short  _start - phdr
        .short  1
        .short  0, 0, 0
phdr:
        .long   1
        .long   5
        .quad   0
        .quad   0x400000
        .quad   0x400000
        .quad   seed_end - ehdr
        .quad   seed_end - ehdr
        .quad   0x1000

_start:
        push    rax
        xor     ebp, ebp
        xor     ebx, ebx
        xor     r12d, r12d
        jmp     read_char

second_nibble:
        shl     ebx, 4
        or      ebx, ecx
        mov     byte ptr [rsp], bl
        mov     eax, 1
        mov     edi, eax
        mov     rsi, rsp
        mov     edx, eax
        syscall
        cmp     rax, 1
        jne     err_write
        xor     ebp, ebp

read_char:
        xor     eax, eax
        xor     edi, edi
        mov     rsi, rsp
        mov     edx, 1
        syscall
        test    rax, rax
        js      err_read
        jz      at_eof
        movzx   eax, byte ptr [rsp]
        test    r12d, r12d
        jz      not_comment
        cmp     al, 10
        jne     read_char
        xor     r12d, r12d
        jmp     read_char

not_comment:
        cmp     al, 0x23
        jne     not_hash
        inc     r12d
        jmp     read_char

not_hash:
        cmp     al, 32
        je      read_char
        cmp     al, 9
        je      read_char
        cmp     al, 10
        je      read_char
        cmp     al, 13
        je      read_char

        mov     ecx, eax
        sub     ecx, 0x30
        cmp     ecx, 9
        jbe     have_nibble
        mov     ecx, eax
        sub     ecx, 0x61
        cmp     ecx, 5
        ja      err_char
        add     ecx, 10

have_nibble:
        test    ebp, ebp
        jnz     second_nibble
        mov     ebx, ecx
        inc     ebp
        jmp     read_char

at_eof:
        test    ebp, ebp
        jnz     err_odd
        xor     edi, edi
        jmp     do_exit

err_write:
        mov     edi, 4
        jmp     do_exit
err_read:
        mov     edi, 3
        jmp     do_exit
err_char:
        mov     edi, 1
        jmp     do_exit
err_odd:
        mov     edi, 2

do_exit:
        mov     eax, 60
        syscall
seed_end:
