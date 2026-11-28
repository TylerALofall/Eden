/* NOTE 101 - THE TUNNEL MAP v1.2 | KCT LIB | library batch 2 test driver (test equipment): every case of kct/lib/LIB_BATCH_2_strings.txt, one line each, 44392 lines. A-21 subset; syscalls write 1, exit 60. */

long sys_write(long fd, char *buf, long n);
long sys_exit(long code);

unsigned long kct_strlen(char *s);
int kct_strcmp(char *a, char *b);
char *kct_strchr(char *s, int c);
int kct_strncmp(char *a, char *b, unsigned long n);

void out_flush(void);
void out_c(long c);
void out_dec(long v);
void out_f(long v);
long pz(long i);
long pz2(long i);
long cyc(long v, long k);
long hb(long i);
long cv(long k);
void build(long la, long lb);
void cmp_line(long la, long lb, long pos, long k);
void ncmp_lines(long la, long lb, long pos, long k);
void sec_len(void);
void sec_cmp(void);
void sec_ncmp(void);
void sec_chr(void);
long main();

char outb[65536];
long outn;
char dig[32];
char lbuf[80];
char ca[64];
char cb[64];
char hbuf[64];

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

void out_dec(long v) {
    long n;
    n = 0;
    if (v < 0) { out_c('-'); v = 0 - v; }
    if (v == 0) { out_c('0'); return; }
    while (v > 0) { dig[n] = '0' + v % 10; v = v / 10; n++; }
    while (n > 0) { n--; out_c(dig[n]); }
}

void out_f(long v) {
    out_c(' ');
    out_dec(v);
}

long pz(long i) {
    return 1 + (i * 37 + 11) % 255;
}

long pz2(long i) {
    return 1 + (i * 53 + 200) % 255;
}

long cyc(long v, long k) {
    long d;
    d = 1;
    if (k == 2) { d = 254; }
    if (k == 3) { d = 128; }
    return (v - 1 + d) % 255 + 1;
}

long hb(long i) {
    long v;
    v = (i * 7 + 3) % 13;
    if (v < 10) { return 97 + v; }
    return 240 + v;
}

long cv(long k) {
    if (k < 10) { return 97 + k; }
    if (k < 13) { return 240 + k; }
    if (k == 13) { return 0; }
    if (k == 14) { return 122; }
    if (k == 15) { return 0 - 1; }
    return 256 + 97;
}

void build(long la, long lb) {
    long i;
    i = 0;
    while (i < 64) { ca[i] = pz(i); cb[i] = pz2(i); i++; }
    i = 0;
    while (i < lb) { cb[i] = pz(i); i++; }
    ca[la] = 0;
    cb[lb] = 0;
}

void cmp_line(long la, long lb, long pos, long k) {
    out_c('C');
    out_f(la);
    out_f(lb);
    out_f(pos);
    out_f(k);
    out_f(kct_strcmp(ca, cb));
    out_f(kct_strcmp(cb, ca));
    out_c(10);
}

void ncmp_lines(long la, long lb, long pos, long k) {
    long n;
    n = 0;
    while (n < 15) {
        out_c('N');
        out_f(la);
        out_f(lb);
        out_f(pos);
        out_f(k);
        out_f(n);
        out_f(kct_strncmp(ca, cb, n));
        out_f(kct_strncmp(cb, ca, n));
        out_c(10);
        n++;
    }
}

void sec_len(void) {
    long o;
    long d;
    long i;
    unsigned long r;
    o = 0;
    while (o < 16) {
        d = 0;
        while (d < 48) {
            i = 0;
            while (i < 80) { lbuf[i] = pz(i); i++; }
            lbuf[o + d] = 0;
            r = kct_strlen(lbuf + o);
            out_c('L');
            out_f(o);
            out_f(d);
            out_f(r);
            out_c(10);
            d++;
        }
        o++;
    }
}

void sec_cmp(void) {
    long la;
    long lb;
    long m;
    long pos;
    long k;
    la = 0;
    while (la < 21) {
        lb = 0;
        while (lb < 21) {
            m = la;
            if (lb < m) { m = lb; }
            build(la, lb);
            cmp_line(la, lb, 0, 0);
            pos = 0;
            while (pos < m) {
                k = 1;
                while (k < 4) {
                    build(la, lb);
                    cb[pos] = cyc(cb[pos], k);
                    cmp_line(la, lb, pos, k);
                    k++;
                }
                pos++;
            }
            lb++;
        }
        la++;
    }
}

void sec_ncmp(void) {
    long la;
    long lb;
    long m;
    long pos;
    long k;
    la = 0;
    while (la < 13) {
        lb = 0;
        while (lb < 13) {
            m = la;
            if (lb < m) { m = lb; }
            build(la, lb);
            ncmp_lines(la, lb, 0, 0);
            pos = 0;
            while (pos < m) {
                k = 1;
                while (k < 4) {
                    build(la, lb);
                    cb[pos] = cyc(cb[pos], k);
                    ncmp_lines(la, lb, pos, k);
                    k++;
                }
                pos++;
            }
            lb++;
        }
        la++;
    }
}

void sec_chr(void) {
    long o;
    long t;
    long k;
    long i;
    long idx;
    char *r;
    o = 0;
    while (o < 4) {
        t = 0;
        while (t < 41) {
            k = 0;
            while (k < 17) {
                i = 0;
                while (i < 64) { hbuf[i] = hb(i); i++; }
                hbuf[o + t] = 0;
                r = kct_strchr(hbuf + o, cv(k));
                idx = 0 - 1;
                if (r != 0) { idx = (unsigned long) r - (unsigned long) (hbuf + o); }
                out_c('H');
                out_f(o);
                out_f(t);
                out_f(cv(k));
                out_f(idx);
                out_c(10);
                k++;
            }
            t++;
        }
        o++;
    }
}

long main() {
    sec_len();
    sec_cmp();
    sec_ncmp();
    sec_chr();
    out_flush();
    return 0;
}
