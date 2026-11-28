# NOTE 101 - THE TUNNEL MAP v1.2 | LAYER 6 STEP 6.0 | GNU as twin of tests/macro_table_test.m0
# The same instructions as mnemonics, in the same order. The assembler does
# every encoding. $t_far in M0 is 0x400000 + position; here it is computed
# from labels the same way. Must assemble with 0 relocations.
        .intel_syntax noprefix
        .text
t_begin:
        jmp     t_far
        je      t_far
        jne     t_far
        call    t_far
        push    rax
        push    rbx
        pop     rax
        pop     rbx
        push    rbp
        pop     rbp
        mov     rbp, rsp
        mov     rsp, rbp
        sub     rsp, 0x12345678
        add     rsp, 0x12345678
        ret
        mov     rax, 0x12345678
        mov     rax, -2
        mov     eax, 0x12345678
        mov     eax, t_far - t_begin + 0x400000
        movabs  rax, 0x1122334455667788
        lea     rax, [rbp - 0x12345]
        movzx   eax, byte ptr [rax]
        movsx   rax, word ptr [rax]
        movzx   eax, word ptr [rax]
        movsxd  rax, dword ptr [rax]
        mov     eax, dword ptr [rax]
        mov     rax, qword ptr [rax]
        mov     byte ptr [rbx], al
        mov     word ptr [rbx], ax
        mov     dword ptr [rbx], eax
        mov     qword ptr [rbx], rax
        add     rax, rbx
        sub     rbx, rax
        mov     rax, rbx
        mov     rbx, rax
        imul    rax, rbx
        xchg    rax, rbx
        cqo
        idiv    rbx
        div     rbx
        xor     edx, edx
        mov     rax, rdx
        and     rax, rbx
        or      rax, rbx
        xor     rax, rbx
        not     rax
        neg     rax
        mov     rcx, rax
        shl     rbx, cl
        sar     rbx, cl
        shr     rbx, cl
        add     rax, 0x12345678
        imul    rax, rax, 0x12345678
        cmp     rbx, rax
        test    rax, rax
        sete    al
        setne   al
        setl    al
        setle   al
        setg    al
        setge   al
        setb    al
        setbe   al
        seta    al
        setae   al
        movzx   eax, al
        movzx   eax, ax
        mov     eax, eax
        movsx   rax, al
        movsx   rax, ax
        movsxd  rax, eax
        syscall
        mov     rdi, qword ptr [rbp + 0x20]
        mov     rsi, qword ptr [rbp + 0x18]
        mov     rdx, qword ptr [rbp + 0x10]
        mov     rdi, rax
t_far:
