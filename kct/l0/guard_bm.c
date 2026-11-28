/* NOTE 101 - THE TUNNEL MAP v1.2 | KCT LIB | L0 step one: the guard page test. A-21 subset, built by m2 with kct_front's bare-metal front (spec: kct/l0/L0_STEP1_BUILD.txt). Calls only io_outb, io_inb, arch_halt; no syscall. */

/*
 * Sets up COM1 as hello_bm does, sends "guard test" CR LF, then recurses
 * without end. Each level takes 32 bytes of stack; the 16 KiB stack runs
 * out after about 512 levels and the next push lands in the guard page
 * (0x500000-0x500FFF, not present): a page fault, which the empty IDT
 * cannot deliver - so a triple fault ends the machine. The line "not
 * reached" must never appear.
 */

void io_outb(long port, long value);
long io_inb(long port);
void arch_halt(void);
void com1_init(void);
void com1_put(long c);
void com1_say(char *s);
long deep(long n);
long main();

void com1_init(void) {
    io_outb(1017, 0);
    io_outb(1019, 128);
    io_outb(1016, 1);
    io_outb(1017, 0);
    io_outb(1019, 3);
    io_outb(1018, 199);
    io_outb(1020, 3);
}

void com1_put(long c) {
    long ready;
    ready = 0;
    while (ready == 0) {
        ready = io_inb(1021) & 32;
    }
    io_outb(1016, c);
}

void com1_say(char *s) {
    long i;
    i = 0;
    while (s[i] != 0) {
        com1_put(s[i]);
        i = i + 1;
    }
    com1_put(13);
    com1_put(10);
}

long deep(long n) {
    long pad;
    pad = n;
    return deep(n + 1) + pad;
}

long main() {
    com1_init();
    com1_say("guard test");
    deep(0);
    com1_say("not reached");
    arch_halt();
    return 0;
}
