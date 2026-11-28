/* KCT ATOM VAULT | dual-build test driver (m2 + gcc freestanding shim) | 7-bit clean */

long sys_write(long fd, char *buf, long n);
long sys_exit(long code);

long kct_isspace(unsigned long c);
long kct_isdigit(unsigned long c);
unsigned long kct_tolower(unsigned long c);
unsigned long kct_toupper(unsigned long c);
long kct_bgetc(char *buf, unsigned long *meta);
long kct_bpeek(char *buf, unsigned long *meta);
long kct_bputc(char *buf, unsigned long *meta, unsigned long ch);
long kct_parse_u64(char *s, unsigned long *out);

void out_flush(void);
void out_c(unsigned long c);
void out_u64(unsigned long v);
void out_s64(long v);
void out_sp(void);
void out_nl(void);
void test_ctype(void);
void test_bstream(void);
void test_parse(void);
long main(void);

char outb[65536];
unsigned long outn;
char dig[32];
char sbuf[16];
unsigned long smeta[4];
unsigned long pout[2];

void out_flush(void)
{
    unsigned long p;
    long r;
    p = 0;
    while (p < outn) {
        r = sys_write(1, outb + p, outn - p);
        if (r <= 0) {
            sys_exit(4);
        }
        p = p + r;
    }
    outn = 0;
}

void out_c(unsigned long c)
{
    if (outn >= 65536) {
        out_flush();
    }
    outb[outn] = c & 255;
    outn = outn + 1;
}

void out_sp(void)
{
    out_c(32);
}

void out_nl(void)
{
    out_c(10);
}

void out_u64(unsigned long v)
{
    unsigned long n;
    if (v == 0) {
        out_c(48);
        return;
    }
    n = 0;
    while (v > 0) {
        dig[n] = (v % 10) + 48;
        v = v / 10;
        n = n + 1;
    }
    while (n > 0) {
        n = n - 1;
        out_c(dig[n]);
    }
}

void out_s64(long v)
{
    unsigned long u;
    if (v < 0) {
        out_c(45);
        u = 0 - (unsigned long)v;
        out_u64(u);
        return;
    }
    out_u64((unsigned long)v);
}

void test_ctype(void)
{
    unsigned long i;
    i = 0;
    while (i < 512) {
        out_c(67);
        out_sp();
        out_u64(i);
        out_sp();
        out_s64(kct_isspace(i));
        out_sp();
        out_s64(kct_isdigit(i));
        out_sp();
        out_u64(kct_tolower(i));
        out_sp();
        out_u64(kct_toupper(i));
        out_nl();
        i = i + 1;
    }
}

void test_bstream(void)
{
    unsigned long i;
    long r;
    smeta[0] = 8;
    smeta[1] = 0;
    smeta[2] = 0;

    /* Empty stream peek and getc must return -1 */
    out_c(66); out_sp(); out_u64(0); out_sp();
    out_s64(kct_bpeek(sbuf, smeta)); out_sp();
    out_s64(kct_bgetc(sbuf, smeta)); out_nl();

    /* Null pointer safety */
    out_c(66); out_sp(); out_u64(1); out_sp();
    out_s64(kct_bputc(0, smeta, 65)); out_sp();
    out_s64(kct_bgetc(0, smeta)); out_sp();
    out_s64(kct_bpeek(sbuf, 0)); out_nl();

    /* Fill 8 bytes including 0x00 and 0xFF, then 9th must fail with -1 */
    i = 0;
    while (i < 10) {
        r = kct_bputc(sbuf, smeta, (i * 37) & 255);
        out_c(80); out_sp(); out_u64(i); out_sp();
        out_s64(r); out_sp(); out_u64(smeta[2]); out_nl();
        i = i + 1;
    }

    /* Peek and read back all 8 bytes plus 2 EOF reads */
    i = 0;
    while (i < 10) {
        out_c(71); out_sp(); out_u64(i); out_sp();
        out_s64(kct_bpeek(sbuf, smeta)); out_sp();
        out_s64(kct_bgetc(sbuf, smeta)); out_sp();
        out_u64(smeta[1]); out_nl();
        i = i + 1;
    }

    /* Corrupt meta len > cap must fail safely with -1 */
    smeta[0] = 8;
    smeta[1] = 0;
    smeta[2] = 9;
    out_c(66); out_sp(); out_u64(2); out_sp();
    out_s64(kct_bpeek(sbuf, smeta)); out_sp();
    out_s64(kct_bgetc(sbuf, smeta)); out_nl();
}

void test_parse(void)
{
    long rc;
    pout[0] = 999;

    rc = kct_parse_u64("0", pout);
    out_c(85); out_sp(); out_u64(0); out_sp(); out_s64(rc); out_sp(); out_u64(pout[0]); out_nl();

    rc = kct_parse_u64("42", pout);
    out_c(85); out_sp(); out_u64(1); out_sp(); out_s64(rc); out_sp(); out_u64(pout[0]); out_nl();

    rc = kct_parse_u64("18446744073709551615", pout);
    out_c(85); out_sp(); out_u64(2); out_sp(); out_s64(rc); out_sp(); out_u64(pout[0]); out_nl();

    pout[0] = 777;
    rc = kct_parse_u64("18446744073709551616", pout);
    out_c(85); out_sp(); out_u64(3); out_sp(); out_s64(rc); out_sp(); out_u64(pout[0]); out_nl();

    rc = kct_parse_u64("999999999999999999999", pout);
    out_c(85); out_sp(); out_u64(4); out_sp(); out_s64(rc); out_sp(); out_u64(pout[0]); out_nl();

    rc = kct_parse_u64("", pout);
    out_c(85); out_sp(); out_u64(5); out_sp(); out_s64(rc); out_sp(); out_u64(pout[0]); out_nl();

    rc = kct_parse_u64("12a3", pout);
    out_c(85); out_sp(); out_u64(6); out_sp(); out_s64(rc); out_sp(); out_u64(pout[0]); out_nl();

    rc = kct_parse_u64("-1", pout);
    out_c(85); out_sp(); out_u64(7); out_sp(); out_s64(rc); out_sp(); out_u64(pout[0]); out_nl();

    rc = kct_parse_u64(0, pout);
    out_c(85); out_sp(); out_u64(8); out_sp(); out_s64(rc); out_sp(); out_u64(pout[0]); out_nl();

    rc = kct_parse_u64("123", 0);
    out_c(85); out_sp(); out_u64(9); out_sp(); out_s64(rc); out_sp(); out_u64(pout[0]); out_nl();
}

long main(void)
{
    outn = 0;
    test_ctype();
    test_bstream();
    test_parse();
    out_flush();
    return 0;
}
