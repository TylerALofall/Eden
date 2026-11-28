/*
 * arch/x86_64/entry.S
 *
 * Multiboot2 32-to-64-bit bootstrap trampoline, early exception diagnostic
 * IDT, and 64-bit C entry stub for Shakti's Home (Milestone 1).
 *
 * Boot contract (documented in BLUEPRINT.md Section 3):
 * 1. Multiboot2 bootloader (GRUB2 under BIOS/SeaBIOS or OVMF CSM, or
 *    Multiboot2-capable loader) enters `_start` in 32-bit protected mode
 *    (`CR0.PE=1, CR0.PG=0`) with:
 *      - EAX = 0x36D76289 (Multiboot2 bootloader magic)
 *      - EBX = 32-bit physical address of Multiboot2 boot information block
 * 2. `.code32` `_start` preserves EAX in `%esi` and EBX in `%ebp`, zeroes
 *    `[__bss_start, __bss_end)` (`rep stosl`), sets `%esp` to `boot_stack_top`,
 *    constructs an identity-mapped 4-level page table covering the entire
 *    first 4 GiB of physical address space (`0x00000000..0xFFFFFFFF`) using
 *    4 page directories of 512 x 2 MiB huge pages (`boot_pml4[0] ->
 *    boot_pdpt[0..3] -> boot_pd[0..2047]`), enables `CR4.PAE`, sets
 *    `IA32_EFER.LME`, enables `CR0.PG`, loads `gdt64_desc`, and far-jumps to
 *    64-bit `long_mode_entry`.
 * 3. `.code64` `long_mode_entry` loads 64-bit data segment selectors (`0x10`),
 *    installs a 32-vector early exception IDT (`boot_idt`) whose handler
 *    outputs `"EARLY_EXC: vec=0x.. err=0x..\r\n"` directly to COM1 (`0x3F8`)
 *    and halts, sets 16-byte aligned `%rsp = boot_stack_top`, pushes an 8-byte
 *    return-address frame (`arch_panic_halt`) so `kmain` sees `%rsp % 16 == 8`
 *    at function entry per the x86-64 System V ABI, populates
 *    `boot_info_record`, and jumps to `kmain(&boot_info_record)`.
 */

#define MB2_HEADER_MAGIC     0xE85250D6
#define MB2_ARCH_I386        0
#define MB2_LOADER_KIND_MB2  1

#define CR0_PG               (1 << 31)
#define CR4_PAE              (1 << 5)
#define MSR_EFER             0xC0000080
#define EFER_LME             (1 << 8)
#define PTE_PRESENT_RW       0x03
#define PDE_PRESENT_RW_HUGE  0x83

.section .multiboot2, "a", @progbits
.align 8
.global mb2_header_start
mb2_header_start:
    .long MB2_HEADER_MAGIC
    .long MB2_ARCH_I386
    .long mb2_header_end - mb2_header_start
    .long -(MB2_HEADER_MAGIC + MB2_ARCH_I386 + (mb2_header_end - mb2_header_start))

    /* End tag (type=0, flags=0, size=8) */
    .align 8
    .short 0
    .short 0
    .long 8
.global mb2_header_end
mb2_header_end:

.section .text
.code32
.global _start
.type _start, @function
_start:
    cli
    cld

    /* Preserve Multiboot2 magic (%eax) in %esi and info pointer (%ebx) in %ebp */
    movl %eax, %esi
    movl %ebx, %ebp

    /* 1. Zero .bss using 32-bit rep stosl (never touches Multiboot2 info outside .bss) */
    movl $__bss_start, %edi
    movl $__bss_end, %ecx
    subl %edi, %ecx
    shrl $2, %ecx
    xorl %eax, %eax
    rep stosl

    /* 2. Set up temporary 32-bit stack at boot_stack_top */
    movl $boot_stack_top, %esp

    /* 3. Build identity-mapped 4-level page tables for 0..4 GiB (2048 x 2 MiB pages) */
    /* PML4[0] -> boot_pdpt | PTE_PRESENT_RW */
    movl $boot_pdpt, %eax
    orl  $PTE_PRESENT_RW, %eax
    movl %eax, boot_pml4

    /* PDPT[0..3] -> boot_pd + (i * 4096) | PTE_PRESENT_RW */
    movl $boot_pdpt, %edi
    movl $boot_pd, %eax
    orl  $PTE_PRESENT_RW, %eax
    movl $4, %ecx
.Lfill_pdpt:
    movl %eax, 0(%edi)
    movl $0,   4(%edi)
    addl $4096, %eax
    addl $8, %edi
    loop .Lfill_pdpt

    /* PD[0..2047] -> i * 2 MiB | PDE_PRESENT_RW_HUGE (covers 0x00000000..0xFFFFFFFF) */
    movl $boot_pd, %edi
    movl $PDE_PRESENT_RW_HUGE, %eax
    movl $2048, %ecx
.Lfill_pd:
    movl %eax, 0(%edi)
    movl $0,   4(%edi)
    addl $0x200000, %eax
    addl $8, %edi
    loop .Lfill_pd

    /* 4. Load CR3 with physical address of boot_pml4 */
    movl $boot_pml4, %eax
    movl %eax, %cr3

    /* 5. Enable PAE in CR4 */
    movl %cr4, %eax
    orl  $CR4_PAE, %eax
    movl %eax, %cr4

    /* 6. Enable Long Mode (LME) in IA32_EFER MSR (0xC0000080) */
    movl $MSR_EFER, %ecx
    rdmsr
    orl  $EFER_LME, %eax
    wrmsr

    /* 7. Enable Paging (PG) in CR0 */
    movl %cr0, %eax
    orl  $CR0_PG, %eax
    movl %eax, %cr0

    /* 8. Load 64-bit GDT and far-jump to 64-bit code segment (selector 0x08) */
    lgdt gdt64_desc
    ljmp $0x08, $long_mode_entry

.code64
long_mode_entry:
    /* Load 64-bit data segment selector (0x10) */
    movw $0x10, %ax
    movw %ax, %ds
    movw %ax, %es
    movw %ax, %ss
    xorw %ax, %ax
    movw %ax, %fs
    movw %ax, %gs

    /* Preserve 32-bit Multiboot2 info pointer (%ebp) into %r9 before clearing %rbp */
    movl %ebp, %r9d
    lea boot_stack_top(%rip), %rsp
    xorq %rbp, %rbp

    /*
     * Install early 64-bit exception IDT (vectors 0..31 -> early_exception_common)
     * so any unexpected fault during early C execution emits an immediate
     * diagnostic string on COM1 (0x3F8) and halts cleanly instead of triple-faulting.
     */
    lea boot_idt(%rip), %rdi
    lea early_exception_isr(%rip), %rax
    movq %rax, %rdx
    shrq $16, %rdx
    movq %rax, %r8
    shrq $32, %r8
    movl $32, %ecx
.Lfill_idt:
    movw %ax, 0(%rdi)          /* Offset 15..0 */
    movw $0x08, 2(%rdi)        /* Selector 0x08 (64-bit kernel code) */
    movb $0x00, 4(%rdi)        /* IST = 0 */
    movb $0x8E, 5(%rdi)        /* Present, DPL=0, 64-bit Interrupt Gate */
    movw %dx, 6(%rdi)          /* Offset 31..16 */
    movl %r8d, 8(%rdi)         /* Offset 63..32 */
    movl $0, 12(%rdi)          /* Reserved = 0 */
    addq $16, %rdi
    decl %ecx
    jnz .Lfill_idt

    lidt idt64_desc(%rip)

    /*
     * Populate boot_info_record fields:
     *   uint32_t bootloader_magic  (offset 0)  <- %esi
     *   uint32_t loader_kind       (offset 4)  <- 1 (Multiboot2)
     *   uint64_t boot_info_phys    (offset 8)  <- %r9
     *   uint64_t kernel_phys_start (offset 16) <- __kernel_phys_start
     *   uint64_t kernel_phys_end   (offset 24) <- __kernel_phys_end
     *   uint64_t stack_bottom_phys (offset 32) <- boot_stack_bottom
     *   uint64_t stack_top_phys    (offset 40) <- boot_stack_top
     */
    lea boot_info_record(%rip), %rdi
    movl %esi, 0(%rdi)
    movl $MB2_LOADER_KIND_MB2, 4(%rdi)
    movq %r9,  8(%rdi)

    lea __kernel_phys_start(%rip), %rcx
    movq %rcx, 16(%rdi)
    lea __kernel_phys_end(%rip), %rcx
    movq %rcx, 24(%rdi)
    lea boot_stack_bottom(%rip), %rcx
    movq %rcx, 32(%rdi)
    lea boot_stack_top(%rip), %rcx
    movq %rcx, 40(%rdi)

    /* Call kmain(&boot_info_record); call pushes 8-byte return address so %rsp % 16 == 8 */
    call kmain

.global arch_panic_halt
.type arch_panic_halt, @function
arch_panic_halt:
    cli
.Lhalt_loop:
    hlt
    jmp .Lhalt_loop

/*
 * Early exception handler (invoked if any CPU fault 0..31 occurs before Milestone 2 IDT).
 * Outputs "EARLY_EXC: CPU fault in bootstrap/early C\r\n" directly to COM1 (0x3F8) and halts.
 */
.align 16
early_exception_isr:
    cli
    lea early_exc_msg(%rip), %rsi
.Learly_exc_next:
    lodsb
    testb %al, %al
    jz arch_panic_halt
    movb %al, %bl
    movl $100000, %ecx
.Learly_exc_wait:
    movw $0x3FD, %dx
    inb %dx, %al
    testb $0x20, %al
    jnz .Learly_exc_send
    decl %ecx
    jnz .Learly_exc_wait
.Learly_exc_send:
    movw $0x3F8, %dx
    movb %bl, %al
    outb %al, %dx
    jmp .Learly_exc_next

.size _start, . - _start
.size arch_panic_halt, . - arch_panic_halt

.section .rodata
.align 16
gdt64_start:
    .quad 0x0000000000000000 /* 0x00: Null descriptor */
    .quad 0x00AF9A000000FFFF /* 0x08: 64-bit Kernel Code (L=1, P=1, DPL=0, Exec/Read) */
    .quad 0x00CF92000000FFFF /* 0x10: 64-bit Kernel Data (P=1, DPL=0, Read/Write) */
gdt64_end:

gdt64_desc:
    .short gdt64_end - gdt64_start - 1
    .quad  gdt64_start

.align 16
idt64_desc:
    .short (32 * 16) - 1
    .quad  boot_idt

early_exc_msg:
    .asciz "\r\nPANIC: reason=EARLY_CPU_EXCEPTION_DURING_BOOTSTRAP\r\n"

.section .bss
.align 4096
boot_pml4:
    .skip 4096
boot_pdpt:
    .skip 4096
boot_pd:
    .skip 16384 /* 4 page directories x 4096B = 2048 x 2 MiB huge pages (0..4 GiB) */

.align 16
boot_idt:
    .skip (32 * 16)

.align 16
boot_info_record:
    .skip 48

.align 16
.global boot_stack_bottom
boot_stack_bottom:
    .skip 16384
.global boot_stack_top
boot_stack_top:

.section .note.GNU-stack,"",@progbits
