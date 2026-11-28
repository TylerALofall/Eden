/* NOTE 101 - THE TUNNEL MAP v1.2 | KCT LIB | L0 step one: the first words. A-21 subset, built by m2 with kct_front's bare-metal front (spec: kct/l0/L0_STEP1_BUILD.txt). Calls only io_outb, io_inb, arch_halt; no syscall. */

/*
 * Sets up COM1 (port 0x3F8 = 1016): no interrupts, 115200 baud, 8 data
 * bits, no parity, 1 stop bit, FIFO on. Sends "welcome to Eden", then CR
 * (13) and LF (10) - m2 has no \r escape - waiting before each byte until
 * the line status register (0x3FD = 1021) shows bit 5, the transmit
 * holding register empty. Then halts for good.
 */

void io_outb(long port, long value);
long io_inb(long port);
void arch_halt(void);
void com1_init(void);
void com1_put(long c);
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

long main() {
    char *s;
    long i;
    com1_init();
    s = "welcome to Eden";
    i = 0;
    while (s[i] != 0) {
        com1_put(s[i]);
        i = i + 1;
    }
    com1_put(13);
    com1_put(10);
    arch_halt();
    return 0;
}
