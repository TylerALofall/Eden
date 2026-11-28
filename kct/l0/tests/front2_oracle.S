/* NOTE 101 - THE TUNNEL MAP v1.2 | KCT LIB | TEST EQUIPMENT ONLY (A-22), never lineage: GNU as's reading of kct_front2's bare-metal front, 0x400100-0x4004BF, for the byte compare of prediction Q3 (kct/l0/L0_STEP2_BUILD.txt). Link: ld -m elf_x86_64 -Ttext=0x400100. */
    .text
    .code32
    .globl kf_stub32
kf_stub32:
    cli
    cld
    lidt kf_idtr0
    movl %eax, 0x50C000
    movl %ebx, 0x50C008
    movl $0x505000, %edi
    xorl %eax, %eax
    movl $0x1C00, %ecx
    rep stosl
    movl $0x506003, 0x505000
    movl $0x507003, 0x506000
    movl $0x508003, 0x506008
    movl $0x509003, 0x506010
    movl $0x50A003, 0x506018
    movl $0x507000, %edi
    movl $0x83, %eax
    movl $2048, %ecx
kf_pd_loop:
    movl %eax, (%edi)
    addl $0x200000, %eax
    addl $8, %edi
    loop kf_pd_loop
    movl $0x50B003, 0x507010
    movl $0x50B000, %edi
    movl $0x400003, %eax
    movl $512, %ecx
kf_pt_loop:
    movl %eax, (%edi)
    addl $0x1000, %eax
    addl $8, %edi
    loop kf_pt_loop
    movl $0, 0x50B800
    movl $0x505000, %eax
    movl %eax, %cr3
    movl %cr4, %eax
    orl $0x20, %eax
    movl %eax, %cr4
    movl $0xC0000080, %ecx
    rdmsr
    orl $0x100, %eax
    wrmsr
    lgdt kf_gdtr
    movl %cr0, %eax
    orl $0x80000000, %eax
    movl %eax, %cr0
    ljmp $0x08, $kf_long

    .code64
kf_long:
    movw $0x10, %ax
    movl %eax, %ds
    movl %eax, %es
    movl %eax, %ss
    movl %eax, %fs
    movl %eax, %gs
    movq $0x505000, %rsp
    movl $0x50C100, %edi
    xorl %eax, %eax
    movl $256, %ecx
    rep stosl
    movl $0x50E000, 0x50C424
    movw $0x68, 0x50C466
    movl $kf_vectab, %esi
    movl $0x50C100, %edi
    movl $32, %ecx
kf_idt_loop:
    movl (%rsi), %eax
    movw %ax, (%rdi)
    movw $0x0008, 2(%rdi)
    movb $1, 4(%rdi)
    movb $0x8E, 5(%rdi)
    shrl $16, %eax
    movw %ax, 6(%rdi)
    addq $4, %rsi
    addq $16, %rdi
    loop kf_idt_loop
    lidt kf_idtr64
    movw $0x18, %ax
    ltr %ax
    call fn_main
kf_halt:
    cli
    hlt
    jmp kf_halt
fn_io_outb:
    pushq %rbp
    movq %rsp, %rbp
    movq 0x18(%rbp), %rdx
    movq 0x10(%rbp), %rax
    outb %al, %dx
    popq %rbp
    ret
fn_io_inb:
    pushq %rbp
    movq %rsp, %rbp
    movq 0x10(%rbp), %rdx
    xorl %eax, %eax
    inb %dx, %al
    popq %rbp
    ret
fn_arch_halt:
    cli
    hlt
    jmp fn_arch_halt
kf_exc00:
    movb $0x00, %al
    {disp32} jmp kf_panic
kf_exc01:
    movb $0x01, %al
    {disp32} jmp kf_panic
kf_exc02:
    movb $0x02, %al
    {disp32} jmp kf_panic
kf_exc03:
    movb $0x03, %al
    {disp32} jmp kf_panic
kf_exc04:
    movb $0x04, %al
    {disp32} jmp kf_panic
kf_exc05:
    movb $0x05, %al
    {disp32} jmp kf_panic
kf_exc06:
    movb $0x06, %al
    {disp32} jmp kf_panic
kf_exc07:
    movb $0x07, %al
    {disp32} jmp kf_panic
kf_exc08:
    movb $0x08, %al
    {disp32} jmp kf_panic
kf_exc09:
    movb $0x09, %al
    {disp32} jmp kf_panic
kf_exc0a:
    movb $0x0a, %al
    {disp32} jmp kf_panic
kf_exc0b:
    movb $0x0b, %al
    {disp32} jmp kf_panic
kf_exc0c:
    movb $0x0c, %al
    {disp32} jmp kf_panic
kf_exc0d:
    movb $0x0d, %al
    {disp32} jmp kf_panic
kf_exc0e:
    movb $0x0e, %al
    {disp32} jmp kf_panic
kf_exc0f:
    movb $0x0f, %al
    {disp32} jmp kf_panic
kf_exc10:
    movb $0x10, %al
    {disp32} jmp kf_panic
kf_exc11:
    movb $0x11, %al
    {disp32} jmp kf_panic
kf_exc12:
    movb $0x12, %al
    {disp32} jmp kf_panic
kf_exc13:
    movb $0x13, %al
    {disp32} jmp kf_panic
kf_exc14:
    movb $0x14, %al
    {disp32} jmp kf_panic
kf_exc15:
    movb $0x15, %al
    {disp32} jmp kf_panic
kf_exc16:
    movb $0x16, %al
    {disp32} jmp kf_panic
kf_exc17:
    movb $0x17, %al
    {disp32} jmp kf_panic
kf_exc18:
    movb $0x18, %al
    {disp32} jmp kf_panic
kf_exc19:
    movb $0x19, %al
    {disp32} jmp kf_panic
kf_exc1a:
    movb $0x1a, %al
    {disp32} jmp kf_panic
kf_exc1b:
    movb $0x1b, %al
    {disp32} jmp kf_panic
kf_exc1c:
    movb $0x1c, %al
    {disp32} jmp kf_panic
kf_exc1d:
    movb $0x1d, %al
    {disp32} jmp kf_panic
kf_exc1e:
    movb $0x1e, %al
    {disp32} jmp kf_panic
kf_exc1f:
    movb $0x1f, %al
    {disp32} jmp kf_panic
kf_panic:
    movb %al, %bl
    movl $kf_panic_msg, %esi
    movl $6, %ecx
kf_pm_loop:
    movb (%rsi), %al
    call kf_putc
    incq %rsi
    loop kf_pm_loop
    movb %bl, %al
    shrb $4, %al
    call kf_puthex
    movb %bl, %al
    andb $0x0f, %al
    call kf_puthex
    movb $13, %al
    call kf_putc
    movb $10, %al
    call kf_putc
kf_panic_halt:
    cli
    hlt
    jmp kf_panic_halt
kf_puthex:
    cmpb $10, %al
    jb kf_ph_dig
    addb $0x57, %al
    jmp kf_ph_out
kf_ph_dig:
    addb $0x30, %al
kf_ph_out:
kf_putc:
    movb %al, %ah
kf_pc_wait:
    movw $0x3FD, %dx
    inb %dx, %al
    testb $0x20, %al
    jz kf_pc_wait
    movw $0x3F8, %dx
    movb %ah, %al
    outb %al, %dx
    ret
kf_panic_msg:
    .ascii "PANIC "
kf_vectab:
    .long kf_exc00
    .long kf_exc01
    .long kf_exc02
    .long kf_exc03
    .long kf_exc04
    .long kf_exc05
    .long kf_exc06
    .long kf_exc07
    .long kf_exc08
    .long kf_exc09
    .long kf_exc0a
    .long kf_exc0b
    .long kf_exc0c
    .long kf_exc0d
    .long kf_exc0e
    .long kf_exc0f
    .long kf_exc10
    .long kf_exc11
    .long kf_exc12
    .long kf_exc13
    .long kf_exc14
    .long kf_exc15
    .long kf_exc16
    .long kf_exc17
    .long kf_exc18
    .long kf_exc19
    .long kf_exc1a
    .long kf_exc1b
    .long kf_exc1c
    .long kf_exc1d
    .long kf_exc1e
    .long kf_exc1f
kf_idtr64:
    .word 0x1FF
    .quad 0x50C100
    .byte 0, 0, 0, 0, 0
kf_gdt:
    .quad 0
    .quad 0x00AF9A000000FFFF
    .quad 0x00CF92000000FFFF
    .byte 0x67, 0x00, 0x00, 0xC4, 0x50, 0x89, 0x00, 0x00
    .long 0, 0
kf_gdtr:
    .word 39
    .long kf_gdt
kf_idtr0:
    .word 0
    .long 0
    .byte 0, 0, 0, 0
kf_shdr0:
    .fill 64, 1, 0
fn_main:
