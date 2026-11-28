/* NOTE 101 - THE TUNNEL MAP v1.2 | KCT LIB | L0 step two: the divide test. A-21 subset, built by m2 with kct_front2's bare-metal front (spec: kct/l0/L0_STEP2_BUILD.txt). Calls only io_outb, io_inb, arch_halt; no syscall. */

/*
 * Sets up COM1 as hello_bm does, says "divide test" CR LF, then divides by
 * zero: the CPU raises a divide error (vector 0), the IDT sends it to the
 * panic printer on the fault stack, which says "PANIC 00" CR LF and halts.
 * The line "not reached" must never appear.
 */

void io_outb(long port, long value);
long io_inb(long port);
void arch_halt(void);
void com1_init(void);
void com1_put(long c);
void com1_say(char *s);
long main();

long zero;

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

long main() {
    long r;
    com1_init();
    com1_say("divide test");
    r = 7 / zero;
    com1_say("not reached");
    arch_halt();
    return r;
}
