/*
 * arch/x86_64/idt_stubs.S
 *
 * 32 per-vector x86-64 exception stubs (vectors 0..31) and dynamic IDT loader.
 * Replaces the generic early stub once 64-bit C runtime is entered.
 */

.section .text
.code64

.macro ISR_NOERR vec
.align 8
isr_stub_\vec:
    pushq $0
    pushq $\vec
    jmp isr_common_stub
.endm

.macro ISR_ERR vec
.align 8
isr_stub_\vec:
    pushq $\vec
    jmp isr_common_stub
.endm

ISR_NOERR 0
ISR_NOERR 1
ISR_NOERR 2
ISR_NOERR 3
ISR_NOERR 4
ISR_NOERR 5
ISR_NOERR 6
ISR_NOERR 7
ISR_ERR   8
ISR_NOERR 9
ISR_ERR   10
ISR_ERR   11
ISR_ERR   12
ISR_ERR   13
ISR_ERR   14
ISR_NOERR 15
ISR_NOERR 16
ISR_ERR   17
ISR_NOERR 18
ISR_NOERR 19
ISR_NOERR 20
ISR_ERR   21
ISR_NOERR 22
ISR_NOERR 23
ISR_NOERR 24
ISR_NOERR 25
ISR_NOERR 26
ISR_NOERR 27
ISR_NOERR 28
ISR_ERR   29
ISR_ERR   30
ISR_NOERR 31

isr_common_stub:
    cld
    pushq %rax
    pushq %rbx
    pushq %rcx
    pushq %rdx
    pushq %rsi
    pushq %rdi
    pushq %rbp
    pushq %r8
    pushq %r9
    pushq %r10
    pushq %r11
    pushq %r12
    pushq %r13
    pushq %r14
    pushq %r15

    movq %rsp, %rdi       /* arg1: const struct shakti_exc_frame *frame */
    movq %cr2, %rsi       /* arg2: uint64_t cr2 */
    andq $-16, %rsp       /* Enforce 16-byte stack alignment for C ABI */
    call shakti_exc_dispatch

    /* shakti_exc_dispatch never returns; fallback halt */
    cli
.Lexc_halt:
    hlt
    jmp .Lexc_halt

.global shakti_idt_init_and_load
.type shakti_idt_init_and_load, @function
shakti_idt_init_and_load:
    lea runtime_idt(%rip), %rdi
    lea isr_stub_table(%rip), %rsi
    xorl %ecx, %ecx
.Lidt_loop:
    movq (%rsi, %rcx, 8), %rax
    movq %rax, %rdx
    shrq $16, %rdx
    movq %rax, %r8
    shrq $32, %r8

    movw %ax, 0(%rdi)     /* Offset 15..0 */
    movw $0x08, 2(%rdi)   /* Kernel 64-bit code segment */
    movb $0x00, 4(%rdi)   /* IST = 0 */
    movb $0x8E, 5(%rdi)   /* Present, DPL=0, 64-bit Interrupt Gate */
    movw %dx, 6(%rdi)     /* Offset 31..16 */
    movl %r8d, 8(%rdi)    /* Offset 63..32 */
    movl $0, 12(%rdi)     /* Reserved = 0 */

    addq $16, %rdi
    incq %rcx
    cmpq $32, %rcx
    jb .Lidt_loop

    lidt runtime_idt_desc(%rip)
    ret

.section .rodata
.align 8
isr_stub_table:
    .quad isr_stub_0,  isr_stub_1,  isr_stub_2,  isr_stub_3
    .quad isr_stub_4,  isr_stub_5,  isr_stub_6,  isr_stub_7
    .quad isr_stub_8,  isr_stub_9,  isr_stub_10, isr_stub_11
    .quad isr_stub_12, isr_stub_13, isr_stub_14, isr_stub_15
    .quad isr_stub_16, isr_stub_17, isr_stub_18, isr_stub_19
    .quad isr_stub_20, isr_stub_21, isr_stub_22, isr_stub_23
    .quad isr_stub_24, isr_stub_25, isr_stub_26, isr_stub_27
    .quad isr_stub_28, isr_stub_29, isr_stub_30, isr_stub_31

.align 16
runtime_idt_desc:
    .short (32 * 16) - 1
    .quad  runtime_idt

.section .bss
.align 16
runtime_idt:
    .skip (32 * 16)

.section .note.GNU-stack,"",@progbits
