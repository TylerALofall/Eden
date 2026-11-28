/* NOTE 101 - THE TUNNEL MAP v1.2 | KCT LIB | WORKFLOW 1 test driver: prints the count of one bits for every unsigned char and unsigned short, 100000 xorshift64 values (unsigned int: the low 32 bits) and 2^k, 2^k-1, ~2^k for k 0-63. A-21 subset; syscalls write 1, exit 60. */

long sys_write(long fd, char *buf, long n);
long sys_exit(long code);

unsigned int stdc_count_ones_uc(unsigned char x);
unsigned int stdc_count_ones_us(unsigned short x);
unsigned int stdc_count_ones_ui(unsigned int x);
unsigned int stdc_count_ones_ul(unsigned long x);
unsigned int stdc_count_ones_ull(unsigned long x);

void out_flush(void);
void out_c(long c);
void out_s(char *s);
void out_hex(unsigned long v, long digits);
void out_dec(long v);
void row(char *tag, unsigned long v, long digits, long count);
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

void out_s(char *s) {
    long i;
    i = 0;
    while (s[i] != 0) { out_c(s[i]); i++; }
}

void out_hex(unsigned long v, long digits) {
    long i;
    long d;
    i = digits - 1;
    while (i >= 0) {
        d = (v >> (i * 4)) & 15;
        if (d < 10) { out_c('0' + d); } else { out_c('a' + d - 10); }
        i--;
    }
}

void out_dec(long v) {
    long n;
    n = 0;
    if (v == 0) { out_c('0'); return; }
    while (v > 0) { dig[n] = '0' + v % 10; v = v / 10; n++; }
    while (n > 0) { n--; out_c(dig[n]); }
}

void row(char *tag, unsigned long v, long digits, long count) {
    out_s(tag);
    out_c(' ');
    out_hex(v, digits);
    out_c(' ');
    out_dec(count);
    out_c(10);
}

long main() {
    long i;
    unsigned long s;
    unsigned long x;
    unsigned long lo;
    i = 0;
    while (i < 256) { row("uc", i, 2, stdc_count_ones_uc(i)); i++; }
    i = 0;
    while (i < 65536) { row("us", i, 4, stdc_count_ones_us(i)); i++; }
    s = 1;
    i = 0;
    while (i < 100000) {
        s = s ^ (s << 13);
        s = s ^ (s >> 7);
        s = s ^ (s << 17);
        lo = s & 0xFFFFFFFF;
        row("ui", lo, 8, stdc_count_ones_ui(lo));
        row("ul", s, 16, stdc_count_ones_ul(s));
        row("ull", s, 16, stdc_count_ones_ull(s));
        i++;
    }
    i = 0;
    while (i < 64) {
        x = 1;
        x = x << i;
        row("ul", x, 16, stdc_count_ones_ul(x));
        row("ul", x - 1, 16, stdc_count_ones_ul(x - 1));
        row("ul", ~x, 16, stdc_count_ones_ul(~x));
        i++;
    }
    out_flush();
    return 0;
}
