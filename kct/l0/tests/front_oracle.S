/* NOTE 101 - THE TUNNEL MAP v1.2 | KCT LIB | TEST EQUIPMENT ONLY (A-22), never lineage: GNU as's reading of kct_front's bare-metal front, 0x400100-0x40027F, for the byte compare of prediction F4 (kct/l0/L0_STEP1_BUILD.txt). Link: ld -m elf_x86_64 -Ttext=0x400100. */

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
    .byte 0, 0, 0, 0
kf_gdt:
    .quad 0
    .quad 0x00AF9A000000FFFF
    .quad 0x00CF92000000FFFF
kf_gdtr:
    .word 23
    .long kf_gdt
kf_idtr0:
    .word 0
    .long 0
    .byte 0, 0, 0, 0
kf_shdr0:
    .fill 64, 1, 0
fn_main:
