# NOTE 101 - THE TUNNEL MAP v1.2 | LAYER 3 HEX2-GEN2 (A-34) | oracle source, GNU as syntax (R3 dual encoding) for hex2_gen2.hex1
#
# The same instructions as hex2.hex1, as mnemonics, so the host assembler
# encodes them and computes every jump and call distance independently.
# e_entry, e_phoff, e_ehsize, e_phentsize and the code segment sizes come
# from labels; the other header bytes are author data (R3).
#
# Build:  as --64 -o hex2_oracle.o hex2_oracle.s
#         objcopy -O binary -j .text hex2_oracle.o hex2_oracle.bin

        .intel_syntax noprefix
        .text
ehdr:
        .byte   0x7f, 0x45, 0x4c, 0x46, 2, 1, 1, 0
        .byte   0, 0, 0, 0, 0, 0, 0, 0
        .short  2
        .short  0x3e
        .long   1
        .quad   _start - ehdr + 0x400000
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
        .quad   hex2_end - ehdr
        .quad   hex2_end - ehdr
        .quad   0x1000
phdr_data:
        .long   1
        .long   6
        .quad   0
        .quad   0x600000
        .quad   0x600000
        .quad   0
        .quad   0x301000
        .quad   0x1000

_start:
        xor     ebp, ebp
        xor     ebx, ebx
        xor     r12d, r12d
        xor     r13d, r13d
        xor     r14d, r14d
        xor     r15d, r15d
        xor     r8d, r8d

main_loop:
        call    getc
        test    eax, eax
        js      at_eof
        test    r12d, r12d
        jz      not_comment
        cmp     al, 10
        jne     main_loop
        xor     r12d, r12d
        jmp     main_loop
not_comment:
        cmp     al, 0x23
        jne     not_hash
        inc     r12d
        jmp     main_loop
not_hash:
        cmp     al, 32
        je      main_loop
        cmp     al, 9
        je      main_loop
        cmp     al, 10
        je      main_loop
        cmp     al, 13
        je      main_loop
        cmp     al, 0x3a
        je      label_def
        cmp     al, 0x24
        je      ref_abs
        cmp     al, 0x26
        je      ref_rel8
        cmp     al, 0x40
        je      ref_rel32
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
        jnz     second
        mov     ebx, ecx
        inc     ebp
        jmp     main_loop
second:
        shl     ebx, 4
        or      ebx, ecx
        mov     eax, ebx
        call    put_byte
        xor     ebp, ebp
        jmp     main_loop

at_eof:
        test    ebp, ebp
        jnz     err_odd
        xor     r9d, r9d
fix_loop:
        cmp     r9d, r15d
        jae     flush
        mov     esi, r9d
        shl     esi, 6
        add     esi, 0x701000
        call    lookup
        test    rax, rax
        jz      err_undef
        mov     eax, dword ptr [rax + 32]
        mov     edx, dword ptr [rsi + 32]
        mov     ebx, dword ptr [rsi + 36]
        call    compute
        cmp     ebx, 1
        jne     patch4
        mov     byte ptr [rdx + 0x801000], al
        jmp     fix_next
patch4:
        mov     dword ptr [rdx + 0x801000], eax
fix_next:
        inc     r9d
        jmp     fix_loop
flush:
        mov     esi, 0x801000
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

err_char:
        mov     edi, 1
        jmp     do_exit
err_odd:
        mov     edi, 2
        jmp     do_exit
err_read:
        mov     edi, 3
        jmp     do_exit
err_write:
        mov     edi, 4
        jmp     do_exit
err_name:
        mov     edi, 5
        jmp     do_exit
err_dup:
        mov     edi, 6
        jmp     do_exit
err_undef:
        mov     edi, 7
        jmp     do_exit
err_symfull:
        mov     edi, 8
        jmp     do_exit
err_fixfull:
        mov     edi, 9
        jmp     do_exit
err_outfull:
        mov     edi, 10
        jmp     do_exit
err_range:
        mov     edi, 11
do_exit:
        mov     eax, 60
        syscall

label_def:
        test    ebp, ebp
        jnz     err_odd
        call    read_name
        mov     esi, 0x600000
        call    lookup
        test    rax, rax
        jnz     err_dup
        cmp     r14d, 16384
        jae     err_symfull
        mov     edi, r14d
        shl     edi, 6
        add     edi, 0x601000
        call    copy_name
        lea     eax, [r13 + 0x400000]
        mov     dword ptr [rdi + 32], eax
        inc     r14d
        jmp     main_loop

ref_abs:
        xor     ebx, ebx
        jmp     ref_common
ref_rel8:
        mov     ebx, 1
        jmp     ref_common
ref_rel32:
        mov     ebx, 2
ref_common:
        test    ebp, ebp
        jnz     err_odd
        call    read_name
        mov     esi, 0x600000
        call    lookup
        test    rax, rax
        jz      ref_forward
        mov     eax, dword ptr [rax + 32]
        mov     edx, r13d
        call    compute
        call    emit
        jmp     main_loop
ref_forward:
        cmp     r15d, 16384
        jae     err_fixfull
        mov     edi, r15d
        shl     edi, 6
        add     edi, 0x701000
        call    copy_name
        mov     dword ptr [rdi + 32], r13d
        mov     dword ptr [rdi + 36], ebx
        inc     r15d
        xor     eax, eax
        call    emit
        jmp     main_loop

getc:
        test    r8d, r8d
        jnz     gc_eof
        xor     eax, eax
        xor     edi, edi
        mov     esi, 0x600020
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

read_name:
        xor     eax, eax
        mov     esi, 0x600000
        mov     qword ptr [rsi], rax
        mov     qword ptr [rsi + 8], rax
        mov     qword ptr [rsi + 16], rax
        mov     qword ptr [rsi + 24], rax
        xor     r10d, r10d
        xor     r8d, r8d
rn_loop:
        call    getc
        test    eax, eax
        js      rn_eof
        cmp     al, 0x5f
        je      rn_store
        mov     ecx, eax
        sub     ecx, 0x30
        cmp     ecx, 9
        jbe     rn_store
        mov     ecx, eax
        sub     ecx, 0x61
        cmp     ecx, 25
        jbe     rn_store
        cmp     al, 32
        je      rn_end
        cmp     al, 9
        je      rn_end
        cmp     al, 10
        je      rn_end
        cmp     al, 13
        je      rn_end
        jmp     err_char
rn_store:
        cmp     r10d, 31
        jae     err_name
        mov     byte ptr [r10 + 0x600000], al
        inc     r10d
        jmp     rn_loop
rn_eof:
        inc     r8d
rn_end:
        test    r10d, r10d
        jz      err_name
        ret

lookup:
        xor     ecx, ecx
        mov     eax, 0x601000
lk_loop:
        cmp     ecx, r14d
        jae     lk_none
        mov     rdx, qword ptr [rsi]
        cmp     rdx, qword ptr [rax]
        jne     lk_next
        mov     rdx, qword ptr [rsi + 8]
        cmp     rdx, qword ptr [rax + 8]
        jne     lk_next
        mov     rdx, qword ptr [rsi + 16]
        cmp     rdx, qword ptr [rax + 16]
        jne     lk_next
        mov     rdx, qword ptr [rsi + 24]
        cmp     rdx, qword ptr [rax + 24]
        jne     lk_next
        ret
lk_next:
        add     eax, 64
        inc     ecx
        jmp     lk_loop
lk_none:
        xor     eax, eax
        ret

copy_name:
        mov     esi, 0x600000
        mov     rax, qword ptr [rsi]
        mov     qword ptr [rdi], rax
        mov     rax, qword ptr [rsi + 8]
        mov     qword ptr [rdi + 8], rax
        mov     rax, qword ptr [rsi + 16]
        mov     qword ptr [rdi + 16], rax
        mov     rax, qword ptr [rsi + 24]
        mov     qword ptr [rdi + 24], rax
        ret

put_byte:
        cmp     r13d, 0x100000
        jae     err_outfull
        mov     byte ptr [r13 + 0x801000], al
        inc     r13d
        ret

put_dword:
        call    put_byte
        shr     eax, 8
        call    put_byte
        shr     eax, 8
        call    put_byte
        shr     eax, 8
        call    put_byte
        ret

compute:
        test    ebx, ebx
        jz      cp_ret
        cmp     ebx, 1
        je      cp_rel8
        lea     ecx, [rdx + 0x400004]
        sub     eax, ecx
        ret
cp_rel8:
        lea     ecx, [rdx + 0x400001]
        sub     eax, ecx
        movsx   ecx, al
        cmp     ecx, eax
        jne     err_range
cp_ret:
        ret

emit:
        cmp     ebx, 1
        je      put_byte
        jmp     put_dword
hex2_end:
