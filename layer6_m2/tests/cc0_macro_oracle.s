# NOTE 101 - THE TUNNEL MAP v1.2 | LAYER 6 STEP 6.1a | GNU as twin of tests/cc0_macro_test.m0
# Same instructions as mnemonics, same order. The assembler does every encoding.
# Must assemble with 0 relocations.
        .intel_syntax noprefix
        .text
c_begin:
        jmp     c_far
        je      c_far
        jne     c_far
        jb      c_far
        jae     c_far
        ja      c_far
        jbe     c_far
        js      c_far
        jns     c_far
        jle     c_far
        call    c_far
        mov     rax, qword ptr [0x600000]
        mov     rbx, qword ptr [0x600008]
        mov     rcx, qword ptr [0x600010]
        mov     qword ptr [0x600018], rax
        mov     qword ptr [0x600020], 0x12345678
        inc     qword ptr [0x600028]
        lea     rsi, [rax + 0x601000]
        movzx   eax, byte ptr [rcx + 0x601000]
        movzx   edx, byte ptr [rcx + 0x601001]
        movzx   eax, byte ptr [rsi + 0x601000]
        movzx   edx, byte ptr [rdi + 0x601000]
        movzx   eax, byte ptr [rsi]
        movzx   eax, byte ptr [rdi]
        mov     byte ptr [rbx + 0x701000], al
        mov     byte ptr [rdi + 0x701000], dl
        mov     byte ptr [rdi], dl
        mov     rbx, rax
        mov     rcx, rax
        mov     rsi, rax
        mov     rdx, rax
        mov     rdi, rax
        mov     rdi, rbx
        mov     rax, rdi
        add     rax, rbx
        sub     rax, rbx
        add     rax, rcx
        add     rsi, rax
        sub     rdx, rax
        add     rax, 2
        sub     rax, 0x30
        add     rcx, 4
        add     rdi, 10
        add     edx, 0x30
        imul    rax, rax, 10
        neg     rax
        div     rcx
        xor     eax, eax
        xor     edi, edi
        xor     edx, edx
        inc     rsi
        inc     rdi
        dec     rsi
        dec     rdi
        dec     rcx
        mov     eax, 0x12345678
        mov     ecx, 10
        mov     edx, 0x100000
        mov     esi, c_far - c_begin + 0x400000
        mov     edi, 0x600120
        mov     rax, -2
        mov     al, 10
        test    rax, rax
        test    rdx, rdx
        test    al, al
        cmp     rax, rbx
        cmp     eax, edx
        cmp     al, 0x2f
        cmp     dl, 0x2a
        cmp     rax, 18
        cmp     rax, 0x7fffffff
        cmp     rbx, 0x1000000
        cmp     rdi, 0x600120
        ret
        syscall
        push    rax
        pop     rax
        push    rcx
        pop     rcx
# added in piece 6.1b
        mov     rax, rbx
        movzx   ecx, byte ptr [rsi]
        mov     byte ptr [rdi], al
        mov     rax, qword ptr [rbx*8 + 0x1703000]
        mov     qword ptr [rbx*8 + 0x1703800], rax
        shl     rdi, 5
        shl     rax, 3
        add     rdi, 0x1701000
        add     rax, 0x3d00
        mov     eax, dword ptr [rsi]
        mov     eax, dword ptr [rsi + 4]
        push    rsi
        pop     rsi
        add     rsi, 4
# added in piece 6.1d
        inc     rcx
        shr     eax, 4
        and     eax, 15
        and     rax, -8
        imul    rax, rbx
        shr     rax, 3
        sub     rax, rcx
        push    rbx
        pop     rbx
c_far:
