/*
DRIVER      fdinfo_driver.c (ROUND 11, Task 11-B - Gemini)
PURPOSE     Bench driver for kct_fdinfo on fd 0.
            Mode 1 (normal): runs kct_fdinfo(0, ...) into exact cap 9 buffer
            and 1-byte-displaced 16-byte buffer with 0xA5 guard bytes, plus
            pre-check tests (-4101/-4102) and one trailing sys_read(0) byte
            to prove kct_fdinfo never consumes fd 0 or changes its position.
*/

long sys_read(long fd, char *buf, long n);
long sys_write(long fd, char *buf, long n);

struct kct_obj {
    char *base;
    unsigned long cap;
};

long kct_fdinfo(int fd, struct kct_obj *dst);

char outb[1024];
long outn;

void put_c(long c)
{
    if (outn < 1024) {
        outb[outn] = (char)c;
        outn = outn + 1;
    }
}

void put_s(char *s)
{
    long i;
    i = 0;
    while (s[i] != 0) {
        put_c(s[i]);
        i = i + 1;
    }
}

void put_hex1(unsigned long v)
{
    if (v < 10) {
        put_c(48 + (long)v);
    } else {
        put_c(97 + (long)(v - 10));
    }
}

void put_hex2(unsigned long b)
{
    put_hex1((b >> 4) & 15);
    put_hex1(b & 15);
}

void put_num(long v)
{
    char d[32];
    long k;
    unsigned long u;
    if (v < 0) {
        put_c(45);
        u = (unsigned long)(0 - v);
    } else {
        u = (unsigned long)v;
    }
    if (u == 0) {
        put_c(48);
        return;
    }
    k = 0;
    while (u > 0) {
        d[k] = (char)(48 + (u % 10));
        u = u / 10;
        k = k + 1;
    }
    while (k > 0) {
        k = k - 1;
        put_c(d[k]);
    }
}

void fill_a5(char *p, unsigned long n)
{
    unsigned long i;
    i = 0;
    while (i < n) {
        p[i] = (char)165;
        i = i + 1;
    }
}

void dump_bytes(char *p, unsigned long n)
{
    unsigned long i;
    i = 0;
    while (i < n) {
        put_hex2((unsigned long)(p[i] & 255));
        i = i + 1;
    }
}

long main(void)
{
    char exact[KCT_FDINFO_CAP];
    char big[16];
    char ch[1];
    struct kct_obj o_exact;
    struct kct_obj o_disp;
    struct kct_obj o_bad;
    struct kct_obj o_short;
    struct kct_obj o_zero;
    long r;

    outn = 0;

    /* Pre-check 1: null dst on closed fd -1 -> -4101 */
    r = kct_fdinfo(-1, 0);
    put_s("PRE_NULL_DST "); put_num(r); put_c(10);

    /* Pre-check 2: null base + cap 0 on closed fd -1 -> -4101 */
    o_bad.base = 0;
    o_bad.cap = 0;
    r = kct_fdinfo(-1, &o_bad);
    put_s("PRE_NULL_BASE "); put_num(r); put_c(10);

    /* Pre-check 3: cap 8 with real base on closed fd -1 -> -4102, bytes A5 */
    fill_a5(exact, KCT_FDINFO_CAP);
    o_short.base = exact;
    o_short.cap = 8;
    r = kct_fdinfo(-1, &o_short);
    put_s("PRE_CAP8 "); put_num(r); put_c(32); dump_bytes(exact, KCT_FDINFO_CAP); put_c(10);

    /* Pre-check 4: cap 0 with real base on closed fd -1 -> -4102, bytes A5 */
    fill_a5(exact, KCT_FDINFO_CAP);
    o_zero.base = exact;
    o_zero.cap = 0;
    r = kct_fdinfo(-1, &o_zero);
    put_s("PRE_CAP0 "); put_num(r); put_c(32); dump_bytes(exact, KCT_FDINFO_CAP); put_c(10);

    /* Case A: fd 0 with exact cap 9 */
    fill_a5(exact, KCT_FDINFO_CAP);
    o_exact.base = exact;
    o_exact.cap = KCT_FDINFO_CAP;
    r = kct_fdinfo(0, &o_exact);
    put_s("FD0_EXACT "); put_num(r); put_c(32);
    put_num((long)o_exact.cap); put_c(32);
    dump_bytes(exact, KCT_FDINFO_CAP); put_c(10);

    /* Case B: fd 0 with 1-byte-displaced base (cap 12 inside 16-byte A5 buffer) */
    fill_a5(big, 16);
    o_disp.base = big + 1;
    o_disp.cap = 12;
    r = kct_fdinfo(0, &o_disp);
    put_s("FD0_DISP "); put_num(r); put_c(32);
    put_num((long)o_disp.cap); put_c(32);
    dump_bytes(big, 16); put_c(10);

    /* Verify fd 0 was not consumed: read 1 byte */
    ch[0] = 0;
    r = sys_read(0, ch, 1);
    put_s("AFTER_READ "); put_num(r); put_c(32);
    if (r == 1) {
        put_hex2((unsigned long)(ch[0] & 255));
    } else {
        put_s("NONE");
    }
    put_c(10);

    sys_write(1, outb, outn);
    return 0;
}
