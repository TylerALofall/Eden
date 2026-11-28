/* NOTE 101 - THE TUNNEL MAP v1.2 | KCT LIB | library batch 3 test driver (test equipment): one line per c = -1 (EOF) .. 255 - c, isspace != 0, isdigit != 0, tolower, toupper - 257 lines. A-21 subset; syscalls write 1, exit 60. */

long sys_write(long fd, char *buf, long n);
long sys_exit(long code);

long kct_isspace(unsigned long c);
long kct_isdigit(unsigned long c);
unsigned long kct_tolower(unsigned long c);
unsigned long kct_toupper(unsigned long c);

void out_flush(void);
void out_c(long c);
void out_udec(unsigned long v);
void out_dec(long v);
long main();

char outb[65536];
long outn;
char dig[32];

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

void out_udec(unsigned long v) {
    long n;
    n = 0;
    if (v == 0) { out_c('0'); return; }
    while (v > 0) { dig[n] = '0' + v % 10; v = v / 10; n++; }
    while (n > 0) { n--; out_c(dig[n]); }
}

void out_dec(long v) {
    if (v < 0) { out_c('-'); out_udec(0 - (unsigned long) v); return; }
    out_udec(v);
}

long main() {
    long c;
    c = 0 - 1;
    while (c < 256) {
        out_c('C');
        out_c(' ');
        out_dec(c);
        out_c(' ');
        out_dec(kct_isspace(c) != 0);
        out_c(' ');
        out_dec(kct_isdigit(c) != 0);
        out_c(' ');
        out_dec((long) kct_tolower(c));
        out_c(' ');
        out_dec((long) kct_toupper(c));
        out_c(10);
        c++;
    }
    out_flush();
    return 0;
}
