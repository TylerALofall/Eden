# NOTE 101 - THE TUNNEL MAP v1.2 | LAYER 5 M0 | oracle source, GNU as syntax (R3 dual encoding)
#
# The same instructions as m0.hex2, as mnemonics. The assembler chooses
# short or near for every jump and computes every distance independently.
# e_entry, e_phoff, e_ehsize, e_phentsize and the code segment sizes come
# from labels; the other header bytes are author data (R3).
#
# Build:  as --64 -o m0_oracle.o m0_oracle.s
#         objcopy -O binary -j .text m0_oracle.o m0_oracle.bin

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
        .quad   m0_end - ehdr
        .quad   m0_end - ehdr
        .quad   0x1000
phdr_data:
        .long   1
        .long   6
        .quad   0
        .quad   0x600000
        .quad   0x600000
        .quad   0
        .quad   0x1021000
        .quad   0x1000

start:
        xor     r13d, r13d
        xor     r14d, r14d
        xor     r10d, r10d
        or      r9d, -1

main:
        call    getc
        test    eax, eax
        js      finish
        cmp     al, 10
        je      nl
        cmp     al, 32
        je      main
        cmp     al, 9
        je      main
        cmp     al, 13
        je      main
        cmp     al, 0x23
        je      comment
        cmp     al, 0x3a
        je      sigil
        cmp     al, 0x26
        je      sigil
        cmp     al, 0x40
        je      sigil
        cmp     al, 0x24
        je      sigil
        cmp     al, 0x22
        je      string
        cmp     al, 0x25
        je      number
        call    classify
        test    ecx, ecx
        jz      err_char
        jmp     wd_start

nl:
        call    put
        jmp     main

comment:
        call    getc
        test    eax, eax
        js      finish
        cmp     al, 10
        jne     comment
        jmp     nl

sigil:
        call    put
sg_loop:
        call    getc
        test    eax, eax
        js      sg_space
        cmp     al, 32
        je      sg_back
        cmp     al, 9
        je      sg_back
        cmp     al, 10
        je      sg_back
        cmp     al, 13
        je      sg_back
        call    put
        jmp     sg_loop
sg_back:
        mov     r9d, eax
sg_space:
        mov     al, 32
        call    put
        jmp     main

string:
        call    getc
        test    eax, eax
        js      err_string
        cmp     al, 0x22
        je      st_end
        call    put_hex
        jmp     string
st_end:
        mov     al, 32
        call    put
        jmp     main

# "word" is a reserved keyword in Intel syntax; the label is wd_start.
wd_start:
        mov     r12d, r13d
        mov     ebx, ecx
wd_loop:
        call    put
        call    getc
        call    classify
        test    ecx, ecx
        jz      wd_end
        cmp     ecx, ebx
        jbe     wd_loop
        mov     ebx, ecx
        jmp     wd_loop
wd_end:
        mov     r9d, eax
        cmp     ebx, 1
        jne     wd_name
        mov     al, 32
        call    put
        jmp     main
wd_name:
        mov     r15d, r13d
        sub     r15d, r12d
        cmp     r15d, 31
        ja      err_name
        mov     r13d, r12d
        call    load_name
        mov     rax, 0x454e49464544
        mov     edi, 0x600040
        cmp     rax, qword ptr [rdi]
        je      do_define
        call    mlookup
        test    rax, rax
        jz      err_undef
        mov     ecx, dword ptr [rax + 32]
        lea     rsi, [rax + 36]
em_loop:
        test    ecx, ecx
        jz      em_done
        mov     al, byte ptr [rsi]
        call    put
        inc     rsi
        dec     ecx
        jmp     em_loop
em_done:
        mov     al, 32
        call    put
        jmp     main

number:
        xor     r15d, r15d
        xor     ebx, ebx
        xor     r12d, r12d
        call    getc
        cmp     eax, 0x2d
        jne     nm_loop
        inc     r15d
        call    getc
nm_loop:
        mov     edx, eax
        sub     edx, 0x30
        cmp     edx, 9
        ja      nm_end
        imul    rbx, rbx, 10
        add     rbx, rdx
        inc     r12d
        cmp     r12d, 10
        ja      err_number
        call    getc
        jmp     nm_loop
nm_end:
        mov     r9d, eax
        test    r12d, r12d
        jz      err_number
        test    r15d, r15d
        jz      nm_pos
        mov     eax, 0x80000000
        cmp     rbx, rax
        ja      err_number
        neg     ebx
        jmp     nm_emit
nm_pos:
        mov     eax, 0xffffffff
        cmp     rbx, rax
        ja      err_number
nm_emit:
        mov     eax, ebx
        call    put_hex
        mov     eax, ebx
        shr     eax, 8
        call    put_hex
        mov     eax, ebx
        shr     eax, 16
        call    put_hex
        mov     eax, ebx
        shr     eax, 24
        call    put_hex
        mov     al, 32
        call    put
        jmp     main

do_define:
        call    next_word
        cmp     ebx, 2
        jne     err_name
        cmp     r15d, 31
        ja      err_name
        mov     r13d, r12d
        call    load_name
        mov     rax, 0x454e49464544
        mov     edi, 0x600040
        cmp     rax, qword ptr [rdi]
        je      err_name
        call    mlookup
        test    rax, rax
        jnz     err_dup
        cmp     r14d, 1024
        jae     err_macfull
        mov     r8d, r14d
        shl     r8d, 7
        add     r8d, 0x601000
        mov     esi, 0x600040
        mov     rax, qword ptr [rsi]
        mov     qword ptr [r8], rax
        mov     rax, qword ptr [rsi + 8]
        mov     qword ptr [r8 + 8], rax
        mov     rax, qword ptr [rsi + 16]
        mov     qword ptr [r8 + 16], rax
        mov     rax, qword ptr [rsi + 24]
        mov     qword ptr [r8 + 24], rax
        call    next_word
        cmp     ebx, 1
        jne     err_body
        cmp     r15d, 64
        ja      err_body
        test    r15d, 1
        jnz     err_body
        mov     r13d, r12d
        mov     dword ptr [r8 + 32], r15d
        xor     ecx, ecx
db_loop:
        cmp     ecx, r15d
        jae     db_done
        movzx   eax, byte ptr [r12 + rcx + 0x621000]
        mov     byte ptr [r8 + rcx + 36], al
        inc     ecx
        jmp     db_loop
db_done:
        inc     r14d
        jmp     main

finish:
        mov     esi, 0x621000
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
err_macfull:
        mov     edi, 8
        jmp     do_exit
err_outfull:
        mov     edi, 10
        jmp     do_exit
err_body:
        mov     edi, 12
        jmp     do_exit
err_string:
        mov     edi, 13
        jmp     do_exit
err_number:
        mov     edi, 14
do_exit:
        mov     eax, 60
        syscall

getc:
        test    r9d, r9d
        js      gc_read
        mov     eax, r9d
        or      r9d, -1
        ret
gc_read:
        test    r10d, r10d
        jnz     gc_eof
        xor     eax, eax
        xor     edi, edi
        mov     esi, 0x600000
        mov     edx, 1
        syscall
        test    rax, rax
        js      err_read
        jz      gc_eof0
        movzx   eax, byte ptr [rsi]
        ret
gc_eof0:
        mov     r10d, 1
gc_eof:
        or      eax, -1
        ret

classify:
        mov     edx, eax
        sub     edx, 0x30
        cmp     edx, 9
        jbe     cl_hex
        mov     edx, eax
        sub     edx, 0x61
        cmp     edx, 5
        jbe     cl_hex
        cmp     edx, 25
        jbe     cl_word
        mov     edx, eax
        sub     edx, 0x41
        cmp     edx, 25
        jbe     cl_word
        cmp     eax, 0x5f
        je      cl_word
        xor     ecx, ecx
        ret
cl_hex:
        mov     ecx, 1
        ret
cl_word:
        mov     ecx, 2
        ret

put:
        cmp     r13d, 0x1000000
        jae     err_outfull
        mov     byte ptr [r13 + 0x621000], al
        inc     r13d
        ret

put_hex:
        mov     edx, eax
        shr     eax, 4
        and     eax, 15
        call    hexdig
        mov     eax, edx
        and     eax, 15
        jmp     hexdig
hexdig:
        cmp     eax, 10
        jb      hd_num
        add     eax, 39
hd_num:
        add     eax, 0x30
        jmp     put

mlookup:
        mov     esi, 0x600040
        xor     ecx, ecx
        mov     eax, 0x601000
ml_loop:
        cmp     ecx, r14d
        jae     ml_none
        mov     rdx, qword ptr [rsi]
        cmp     rdx, qword ptr [rax]
        jne     ml_next
        mov     rdx, qword ptr [rsi + 8]
        cmp     rdx, qword ptr [rax + 8]
        jne     ml_next
        mov     rdx, qword ptr [rsi + 16]
        cmp     rdx, qword ptr [rax + 16]
        jne     ml_next
        mov     rdx, qword ptr [rsi + 24]
        cmp     rdx, qword ptr [rax + 24]
        jne     ml_next
        ret
ml_next:
        add     eax, 128
        inc     ecx
        jmp     ml_loop
ml_none:
        xor     eax, eax
        ret

load_name:
        xor     eax, eax
        mov     edi, 0x600040
        mov     qword ptr [rdi], rax
        mov     qword ptr [rdi + 8], rax
        mov     qword ptr [rdi + 16], rax
        mov     qword ptr [rdi + 24], rax
        xor     ecx, ecx
ln_loop:
        cmp     ecx, r15d
        jae     ln_done
        movzx   eax, byte ptr [r12 + rcx + 0x621000]
        mov     byte ptr [rdi + rcx], al
        inc     ecx
        jmp     ln_loop
ln_done:
        ret

next_word:
        call    getc
        cmp     eax, 32
        je      next_word
        cmp     eax, 9
        je      next_word
        cmp     eax, 10
        je      next_word
        cmp     eax, 13
        je      next_word
        mov     r12d, r13d
        xor     ebx, ebx
        xor     r15d, r15d
nw_loop:
        call    classify
        test    ecx, ecx
        jz      nw_end
        cmp     ecx, ebx
        jbe     nw_keep
        mov     ebx, ecx
nw_keep:
        call    put
        inc     r15d
        call    getc
        jmp     nw_loop
nw_end:
        mov     r9d, eax
        ret
m0_end:
