/* NOTE 101 - THE TUNNEL MAP v1.2 | KCT LIB | cartridge kct_front2: the front swap for L0 step two - kct_front plus an IDT, a TSS with its own fault stack and PANIC on COM1 (spec: kct/l0/L0_STEP2_BUILD.txt). A-21 subset, built by m2. Syscalls: read 0, write 1, exit 60. */

/*
 * Reads m2's M0 output on stdin. Refuses unless its front is exactly the
 * front M2.c emit_front writes: tpl() below holds emit_front's own text,
 * copied from M2.c lines 2211-2248 by program, not retyped; only the
 * three 10-digit size fields may differ. Writes m2's macro table as read,
 * then the bare-metal front (front() below: ELF header with three program
 * headers, the Multiboot2 header, the 32-bit stub, the 64-bit bring-up,
 * the builtins io_outb, io_inb, arch_halt, the GDT), then the rest of
 * m2's output as read. The Linux builtins are not carried over.
 * Code size written: m2's size - 298 (m2's front) + 1216 (this front:
 * code, tables, 32 fault stubs, the panic printer, the GDT with a TSS
 * descriptor, pad bytes, one null section header -
 * GRUB 2.12 refuses an ELF with no section header table).
 * Exit 0 written; 3 read failed; 4 write failed; 5 the front is not m2's;
 * 6 input over 1 MiB (m2 caps an array at 1 MiB); 7 the two code size
 * fields differ or are under 298;
 * 8 the program calls a Linux builtin (an @sys_ reference).
 */

long sys_read(long fd, char *buf, long n);
long sys_write(long fd, char *buf, long n);
long sys_exit(long code);

void t(char *s);
long tn(void);
void tpl(void);
void out_flush(void);
void out_c(long c);
void e(char *s);
void edec(long v);
void ehex2(long v);
void front(long filesz, long dsz);
long main();

char in[1048576];
long inlen;
long cur;
long bad;
long t1end;
long nf;
long f1;
long f2;
long f3;
char outb[65536];
long outn;
char dig[32];

void t(char *s) {
    long i;
    i = 0;
    while (s[i] != 0) {
        if (cur >= inlen) { bad = 1; return; }
        if (in[cur] != s[i]) { bad = 1; }
        cur = cur + 1;
        i = i + 1;
    }
}

long tn(void) {
    long v;
    long i;
    long c;
    v = 0;
    if (cur + 11 > inlen) { bad = 1; return 0; }
    if (in[cur] != '%') { bad = 1; }
    i = 1;
    while (i <= 10) {
        c = in[cur + i];
        if (c < '0') { bad = 1; }
        if (c > '9') { bad = 1; }
        v = v * 10 + c - '0';
        i = i + 1;
    }
    cur = cur + 11;
    nf = nf + 1;
    if (nf == 1) { f1 = v; }
    if (nf == 2) { f2 = v; }
    if (nf == 3) { f3 = v; }
    return v;
}

void tpl(void) {
    t("DEFINE push_rax 50\nDEFINE push_rbx 53\nDEFINE pop_rax 58\nDEFINE pop_rbx 5b\n");
    t("DEFINE push_rbp 55\nDEFINE pop_rbp 5d\nDEFINE mov_rbp_rsp 4889e5\nDEFINE mov_rsp_rbp 4889ec\n");
    t("DEFINE sub_rsp_imm32 4881ec\nDEFINE add_rsp_imm32 4881c4\nDEFINE call_rel32 e8\nDEFINE ret c3\n");
    t("DEFINE mov_rax_imm32 48c7c0\nDEFINE mov_eax_imm32 b8\nDEFINE movabs_rax_imm64 48b8\n");
    t("DEFINE lea_rax_rbp_disp32 488d85\nDEFINE load_u8 0fb600\nDEFINE load_s16 480fbf00\n");
    t("DEFINE load_u16 0fb700\nDEFINE load_s32 486300\nDEFINE load_u32 8b00\nDEFINE load_64 488b00\n");
    t("DEFINE store_8 8803\nDEFINE store_16 668903\nDEFINE store_32 8903\nDEFINE store_64 488903\n");
    t("DEFINE add_rax_rbx 4801d8\nDEFINE sub_rbx_rax 4829c3\nDEFINE mov_rax_rbx 4889d8\n");
    t("DEFINE mov_rbx_rax 4889c3\nDEFINE imul_rax_rbx 480fafc3\nDEFINE xchg_rax_rbx 4893\n");
    t("DEFINE cqo 4899\nDEFINE idiv_rbx 48f7fb\nDEFINE div_rbx 48f7f3\nDEFINE xor_edx_edx 31d2\n");
    t("DEFINE mov_rax_rdx 4889d0\nDEFINE and_rax_rbx 4821d8\nDEFINE or_rax_rbx 4809d8\n");
    t("DEFINE xor_rax_rbx 4831d8\nDEFINE not_rax 48f7d0\nDEFINE neg_rax 48f7d8\nDEFINE mov_rcx_rax 4889c1\n");
    t("DEFINE shl_rbx_cl 48d3e3\nDEFINE sar_rbx_cl 48d3fb\nDEFINE shr_rbx_cl 48d3eb\n");
    t("DEFINE add_rax_imm32 4805\nDEFINE imul_rax_imm32 4869c0\nDEFINE cmp_rbx_rax 4839c3\n");
    t("DEFINE test_rax_rax 4885c0\nDEFINE sete_al 0f94c0\nDEFINE setne_al 0f95c0\nDEFINE setl_al 0f9cc0\n");
    t("DEFINE setle_al 0f9ec0\nDEFINE setg_al 0f9fc0\nDEFINE setge_al 0f9dc0\nDEFINE setb_al 0f92c0\n");
    t("DEFINE setbe_al 0f96c0\nDEFINE seta_al 0f97c0\nDEFINE setae_al 0f93c0\nDEFINE zext_8 0fb6c0\n");
    t("DEFINE zext_16 0fb7c0\nDEFINE zext_32 89c0\nDEFINE sext_8 480fbec0\nDEFINE sext_16 480fbfc0\n");
    t("DEFINE sext_32 4863c0\nDEFINE jmp_rel32 e9\nDEFINE je_rel32 0f84\nDEFINE jne_rel32 0f85\n");
    t("DEFINE syscall 0f05\nDEFINE mov_rdi_rbp_disp8 488b7d\nDEFINE mov_rsi_rbp_disp8 488b75\n");
    t("DEFINE mov_rdx_rbp_disp8 488b55\nDEFINE mov_rdi_rax 4889c7\n");
    t1end = cur;
    t("7f 45 4c 46 02 01 01 00 00 00 00 00 00 00 00 00\n02 00 3e 00 %1\n$rt_start %0\n%64 %0\n%0 %0\n");
    t("%0 40 00 38 00 02 00 00 00 00 00 00 00\n%1 %5\n%0 %0\n%4194304 %0\n%4194304 %0\n");
    tn();
    t(" %0\n");
    tn();
    t(" %0\n");
    t("%4096 %0\n%1 %6\n%0 %0\n%6291456 %0\n%6291456 %0\n%0 %0\n");
    tn();
    t(" %0\n");
    t("%4096 %0\n");
    t(":rt_start\ncall_rel32 @fn_main\nmov_rdi_rax\nmov_eax_imm32 %60\nsyscall\n");
    t(":sys_read\npush_rbp\nmov_rbp_rsp\nmov_rdi_rbp_disp8 20\nmov_rsi_rbp_disp8 18\nmov_rdx_rbp_disp8 10\nmov_eax_imm32 %0\nsyscall\npop_rbp\nret\n");
    t(":sys_write\npush_rbp\nmov_rbp_rsp\nmov_rdi_rbp_disp8 20\nmov_rsi_rbp_disp8 18\nmov_rdx_rbp_disp8 10\nmov_eax_imm32 %1\nsyscall\npop_rbp\nret\n");
    t(":sys_open\npush_rbp\nmov_rbp_rsp\nmov_rdi_rbp_disp8 20\nmov_rsi_rbp_disp8 18\nmov_rdx_rbp_disp8 10\nmov_eax_imm32 %2\nsyscall\npop_rbp\nret\n");
    t(":sys_close\npush_rbp\nmov_rbp_rsp\nmov_rdi_rbp_disp8 10\nmov_eax_imm32 %3\nsyscall\npop_rbp\nret\n");
    t(":sys_exit\npush_rbp\nmov_rbp_rsp\nmov_rdi_rbp_disp8 10\nmov_eax_imm32 %60\nsyscall\n");
}

void out_flush(void) {
    long p;
    long r;
    p = 0;
    while (p < outn) {
        r = sys_write(1, outb + p, outn - p);
        if (r <= 0) { sys_exit(4); }
        p = p + r;
    }
    outn = 0;
}

void out_c(long c) {
    if (outn >= 65536) { out_flush(); }
    outb[outn] = c;
    outn++;
}

void e(char *s) {
    long i;
    i = 0;
    while (s[i] != 0) { out_c(s[i]); i++; }
}

void edec(long v) {
    long n;
    n = 0;
    out_c('%');
    if (v == 0) { out_c('0'); return; }
    while (v > 0) { dig[n] = '0' + v % 10; v = v / 10; n++; }
    while (n > 0) { n--; out_c(dig[n]); }
}

void ehex2(long v) {
    char *hx;
    hx = "0123456789abcdef";
    out_c(hx[(v >> 4) & 15]);
    out_c(hx[v & 15]);
}

void front(long filesz, long dsz) {
    long k;
    e("7f 45 4c 46 02 01 01 00 00 00 00 00 00 00 00 00\n02 00 3e 00 %1\n$kf_stub32 %0\n%64 %0\n%1152 %0\n");
    e("%0 40 00 38 00 03 00 40 00 01 00 00 00\n");
    e("%1 %5\n%0 %0\n%4194304 %0\n%4194304 %0\n");
    edec(filesz);
    e(" %0\n");
    edec(filesz);
    e(" %0\n%4096 %0\n");
    e("%1 %6\n%0 %0\n%6291456 %0\n%6291456 %0\n%0 %0\n");
    edec(dsz);
    e(" %0\n%4096 %0\n");
    e("%1 %6\n%0 %0\n%5242880 %0\n%5242880 %0\n%0 %0\n%57344 %0\n%4096 %0\n");
    e("d6 50 52 e8 00 00 00 00 18 00 00 00 12 af ad 17 00 00 00 00 08 00 00 00\n");
    e(":kf_stub32\nfa\nfc\n0f 01 1d $kf_idtr0\n");
    e("a3 00 c0 50 00\n89 1d 08 c0 50 00\n");
    e("bf 00 50 50 00\n31 c0\nb9 00 1c 00 00\nf3 ab\n");
    e("c7 05 00 50 50 00 03 60 50 00\n");
    e("c7 05 00 60 50 00 03 70 50 00\n");
    e("c7 05 08 60 50 00 03 80 50 00\n");
    e("c7 05 10 60 50 00 03 90 50 00\n");
    e("c7 05 18 60 50 00 03 a0 50 00\n");
    e("bf 00 70 50 00\nb8 83 00 00 00\nb9 00 08 00 00\n");
    e(":kf_pd_loop\n89 07\n05 00 00 20 00\n83 c7 08\ne2 &kf_pd_loop\n");
    e("c7 05 10 70 50 00 03 b0 50 00\n");
    e("bf 00 b0 50 00\nb8 03 00 40 00\nb9 00 02 00 00\n");
    e(":kf_pt_loop\n89 07\n05 00 10 00 00\n83 c7 08\ne2 &kf_pt_loop\n");
    e("c7 05 00 b8 50 00 00 00 00 00\n");
    e("b8 00 50 50 00\n0f 22 d8\n");
    e("0f 20 e0\n83 c8 20\n0f 22 e0\n");
    e("b9 80 00 00 c0\n0f 32\n0d 00 01 00 00\n0f 30\n");
    e("0f 01 15 $kf_gdtr\n");
    e("0f 20 c0\n0d 00 00 00 80\n0f 22 c0\n");
    e("ea $kf_long 08 00\n");
    e(":kf_long\n66 b8 10 00\n8e d8\n8e c0\n8e d0\n8e e0\n8e e8\n");
    e("48 c7 c4 00 50 50 00\n");
    e("bf 00 c1 50 00\n31 c0\nb9 00 01 00 00\nf3 ab\n");
    e("c7 04 25 24 c4 50 00 00 e0 50 00\n");
    e("66 c7 04 25 66 c4 50 00 68 00\n");
    e("be $kf_vectab\nbf 00 c1 50 00\nb9 20 00 00 00\n");
    e(":kf_idt_loop\n8b 06\n66 89 07\n66 c7 47 02 08 00\nc6 47 04 01\nc6 47 05 8e\n");
    e("c1 e8 10\n66 89 47 06\n48 83 c6 04\n48 83 c7 10\ne2 &kf_idt_loop\n");
    e("0f 01 1c 25 $kf_idtr64\n66 b8 18 00\n0f 00 d8\n");
    e("e8 @fn_main\n");
    e(":kf_halt\nfa\nf4\neb &kf_halt\n");
    e(":fn_io_outb\n55\n48 89 e5\n48 8b 55 18\n48 8b 45 10\nee\n5d\nc3\n");
    e(":fn_io_inb\n55\n48 89 e5\n48 8b 55 10\n31 c0\nec\n5d\nc3\n");
    e(":fn_arch_halt\nfa\nf4\neb &fn_arch_halt\n");
    k = 0;
    while (k < 32) {
        e(":kf_exc");
        ehex2(k);
        e("\nb0 ");
        ehex2(k);
        e("\ne9 @kf_panic\n");
        k = k + 1;
    }
    e(":kf_panic\n88 c3\nbe $kf_panic_msg\nb9 06 00 00 00\n");
    e(":kf_pm_loop\n8a 06\ne8 @kf_putc\n48 ff c6\ne2 &kf_pm_loop\n");
    e("88 d8\nc0 e8 04\ne8 @kf_puthex\n88 d8\n24 0f\ne8 @kf_puthex\n");
    e("b0 0d\ne8 @kf_putc\nb0 0a\ne8 @kf_putc\n");
    e(":kf_panic_halt\nfa\nf4\neb &kf_panic_halt\n");
    e(":kf_puthex\n3c 0a\n72 &kf_ph_dig\n04 57\neb &kf_ph_out\n:kf_ph_dig\n04 30\n:kf_ph_out\n");
    e(":kf_putc\n88 c4\n:kf_pc_wait\n66 ba fd 03\nec\na8 20\n74 &kf_pc_wait\n66 ba f8 03\n88 e0\nee\nc3\n");
    e(":kf_panic_msg\n50 41 4e 49 43 20\n");
    e(":kf_vectab\n");
    k = 0;
    while (k < 32) {
        e("$kf_exc");
        ehex2(k);
        e("\n");
        k = k + 1;
    }
    e(":kf_idtr64\nff 01 00 c1 50 00 00 00 00 00\n00 00 00 00 00\n");
    e(":kf_gdt\n00 00 00 00 00 00 00 00\nff ff 00 00 00 9a af 00\nff ff 00 00 00 92 cf 00\n");
    e("67 00 00 c4 50 89 00 00 00 00 00 00 00 00 00 00\n");
    e(":kf_gdtr\n27 00 $kf_gdt\n");
    e(":kf_idtr0\n00 00 00 00 00 00\n00 00 00 00\n");
    e(":kf_shdr0\n00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00\n00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00\n00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00\n00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00\n");
}

long main() {
    long n;
    long go;
    long i;
    inlen = 0;
    go = 1;
    while (go) {
        if (inlen >= 1048576) {
            n = sys_read(0, dig, 1);
            if (n > 0) { sys_exit(6); }
            go = 0;
        } else {
            n = sys_read(0, in + inlen, 1048576 - inlen);
            if (n < 0) { sys_exit(3); }
            if (n == 0) { go = 0; } else { inlen = inlen + n; }
        }
    }
    cur = 0;
    bad = 0;
    nf = 0;
    tpl();
    if (bad) { sys_exit(5); }
    if (nf != 3) { sys_exit(5); }
    if (f1 != f2) { sys_exit(7); }
    if (f1 < 298) { sys_exit(7); }
    i = cur;
    while (i + 5 <= inlen) {
        if (in[i] == '@') {
            if (in[i + 1] == 's') {
                if (in[i + 2] == 'y') {
                    if (in[i + 3] == 's') {
                        if (in[i + 4] == '_') { sys_exit(8); }
                    }
                }
            }
        }
        i = i + 1;
    }
    i = 0;
    while (i < t1end) { out_c(in[i]); i = i + 1; }
    front(f1 - 298 + 1216, f3);
    i = cur;
    while (i < inlen) { out_c(in[i]); i = i + 1; }
    out_flush();
    return 0;
}
