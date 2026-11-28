# NOTE 101 - THE TUNNEL MAP v1.2 | LAYER 4 CATM | oracle source, GNU as syntax (R3 dual encoding)
#
# The same instructions as catm.hex2, as mnemonics. The assembler chooses
# short or near for every jump and computes every distance independently.
# e_entry, e_phoff, e_ehsize, e_phentsize and the code segment sizes come
# from labels; the other header bytes are author data (R3).
#
# Build:  as --64 -o catm_oracle.o catm_oracle.s
#         objcopy -O binary -j .text catm_oracle.o catm_oracle.bin

        .intel_syntax noprefix
        .text
ehdr:
        .byte   0x7f, 0x45, 0x4c, 0x46, 2, 1, 1, 0
        .byte   0, 0, 0, 0, 0, 0, 0, 0
        .short  2
        .short  0x3e
        .long   1
        .quad   start - ehdr + 0x400000
        .quad   phdr_code - ehdr
        .quad   0
        .long   0
        .short  phdr_code - ehdr
        .short  phdr_data - phdr_code
        .short  2
        .short  0, 0, 0
phdr_code:
        .long   1
        .long   5
        .quad   0
        .quad   0x400000
        .quad   0x400000
        .quad   catm_end - ehdr
        .quad   catm_end - ehdr
        .quad   0x1000
phdr_data:
        .long   1
        .long   6
        .quad   0
        .quad   0x600000
        .quad   0x600000
        .quad   0
        .quad   0x1001000
        .quad   0x1000

start:
        xor     r13d, r13d
        xor     r12d, r12d
next_char:
        call    getc
        test    eax, eax
        js      list_eof
        cmp     al, 10
        je      end_line
        test    al, al
        jz      err_path
        cmp     r12d, 255
        jae     err_path
        mov     byte ptr [r12 + 0x600000], al
        inc     r12d
        jmp     next_char
end_line:
        call    do_file
        jmp     next_char
list_eof:
        test    r12d, r12d
        jz      flush
        call    do_file

flush:
        mov     esi, 0x601000
        mov     edx, r13d
fl_loop:
        test    rdx, rdx
        jz      exit_ok
        mov     eax, 1
        mov     edi, eax
        syscall
        test    rax, rax
        jle     err_write
        add     rsi, rax
        sub     rdx, rax
        jmp     fl_loop
exit_ok:
        xor     edi, edi
        jmp     do_exit

err_read:
        mov     edi, 3
        jmp     do_exit
err_write:
        mov     edi, 4
        jmp     do_exit
err_path:
        mov     edi, 5
        jmp     do_exit
err_open:
        mov     edi, 12
        jmp     do_exit
err_close:
        mov     edi, 13
        jmp     do_exit
err_big:
        mov     edi, 14
do_exit:
        mov     eax, 60
        syscall

getc:
        xor     eax, eax
        xor     edi, edi
        mov     esi, 0x600100
        mov     edx, 1
        syscall
        test    rax, rax
        js      err_read
        jz      gc_eof
        movzx   eax, byte ptr [rsi]
        ret
gc_eof:
        or      eax, -1
        ret

do_file:
        test    r12d, r12d
        jz      err_path
        mov     byte ptr [r12 + 0x600000], 0
        mov     eax, 2
        mov     edi, 0x600000
        xor     esi, esi
        xor     edx, edx
        syscall
        test    rax, rax
        js      err_open
        mov     r14d, eax
        cmp     r13d, 0xfffffc
        ja      err_big
        mov     r15d, r13d
        add     r13d, 4
read_more:
        mov     edx, 0x1000000
        sub     edx, r13d
        jz      full_check
        xor     eax, eax
        mov     edi, r14d
        lea     esi, [r13 + 0x601000]
        syscall
        test    rax, rax
        js      err_read
        jz      file_done
        add     r13d, eax
        jmp     read_more
full_check:
        xor     eax, eax
        mov     edi, r14d
        mov     esi, 0x600100
        mov     edx, 1
        syscall
        test    rax, rax
        js      err_read
        jnz     err_big
file_done:
        mov     eax, r13d
        sub     eax, r15d
        sub     eax, 4
        mov     dword ptr [r15 + 0x601000], eax
        mov     eax, 3
        mov     edi, r14d
        syscall
        test    rax, rax
        jnz     err_close
        xor     r12d, r12d
        ret
catm_end:
