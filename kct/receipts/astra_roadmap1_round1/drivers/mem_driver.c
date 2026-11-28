/* NOTE 101 - THE TUNNEL MAP v1.2 | KCT LIB | library batch 1 test driver (test equipment): every case of kct/lib/LIB_BATCH_1_memory.txt, one line each, 56553 lines. A-21 subset; syscalls write 1, exit 60. */

long sys_write(long fd, char *buf, long n);
long sys_exit(long code);

void *kct_memset(void *dst, int c, unsigned long n);
void *kct_memcpy(void *dst, void *src, unsigned long n);
void *kct_memmove(void *dst, void *src, unsigned long n);
int kct_memcmp(void *a, void *b, unsigned long n);

void out_flush(void);
void out_c(long c);
void out_hex(unsigned long v, long digits);
void out_dec(long v);
void out_buf(char *p, long n);
void out_head(long tag, long a, long b, long c);
void out_flag(long ok);
void fill(char *p, long n, long seed);
long cval(long k);
void sec_set(void);
void sec_cpy(void);
void sec_move(void);
void sec_cmp(void);
void sec_overlap(void);
long main();

char outb[65536];
long outn;
char dig[32];
char buf[64];
char src[64];
char big[96];
char ca[64];
char cb[64];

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
    if (v < 0) { out_c('-'); v = 0 - v; }
    if (v == 0) { out_c('0'); return; }
    while (v > 0) { dig[n] = '0' + v % 10; v = v / 10; n++; }
    while (n > 0) { n--; out_c(dig[n]); }
}

void out_buf(char *p, long n) {
    long i;
    i = 0;
    while (i < n) { out_hex(p[i], 2); i++; }
}

void out_head(long tag, long a, long b, long c) {
    out_c(tag);
    out_c(' ');
    out_dec(a);
    out_c(' ');
    out_dec(b);
    out_c(' ');
    out_dec(c);
    out_c(' ');
}

void out_flag(long ok) {
    if (ok) { out_c('1'); } else { out_c('0'); }
    out_c(' ');
}

void fill(char *p, long n, long seed) {
    long i;
    i = 0;
    while (i < n) { p[i] = (i * 37 + seed) & 255; i++; }
}

long cval(long k) {
    if (k == 0) { return 0; }
    if (k == 1) { return 1; }
    if (k == 2) { return 127; }
    if (k == 3) { return 128; }
    if (k == 4) { return 255; }
    if (k == 5) { return 321; }
    return 0 - 1;
}

void sec_set(void) {
    long off;
    long len;
    long k;
    void *r;
    off = 0;
    while (off < 16) {
        len = 0;
        while (len < 34) {
            k = 0;
            while (k < 7) {
                fill(buf, 64, 3);
                r = kct_memset(buf + off, cval(k), len);
                out_head('S', off, len, cval(k));
                out_flag(r == buf + off);
                out_buf(buf, 64);
                out_c(10);
                k++;
            }
            len++;
        }
        off++;
    }
}

void sec_cpy(void) {
    long d;
    long s;
    long len;
    void *r;
    d = 0;
    while (d < 16) {
        s = 0;
        while (s < 16) {
            len = 0;
            while (len < 34) {
                fill(buf, 64, 3);
                fill(src, 64, 101);
                r = kct_memcpy(buf + d, src + s, len);
                out_head('C', d, s, len);
                out_flag(r == buf + d);
                out_buf(buf, 64);
                out_c(' ');
                out_buf(src, 64);
                out_c(10);
                len++;
            }
            s++;
        }
        d++;
    }
}

void sec_move(void) {
    long d;
    long s;
    long len;
    void *r;
    d = 0;
    while (d < 32) {
        s = 0;
        while (s < 32) {
            len = 0;
            while (len < 41) {
                fill(big, 96, 7);
                r = kct_memmove(big + d, big + s, len);
                out_head('M', d, s, len);
                out_flag(r == big + d);
                out_buf(big, 96);
                out_c(10);
                len++;
            }
            s++;
        }
        d++;
    }
}

void sec_cmp(void) {
    long len;
    long pos;
    long k;
    long i;
    long v1;
    long v2;
    len = 0;
    while (len < 34) {
        pos = 0;
        while (pos <= len) {
            k = 0;
            while (k < 3) {
                fill(ca, 64, 11);
                i = 0;
                while (i < 64) { cb[i] = ca[i]; i++; }
                if (k == 0) { cb[pos] = (ca[pos] + 1) & 255; }
                if (k == 1) { cb[pos] = (ca[pos] + 255) & 255; }
                if (k == 2) { cb[pos] = (ca[pos] + 128) & 255; }
                v1 = kct_memcmp(ca, cb, len);
                v2 = kct_memcmp(cb, ca, len);
                out_head('P', len, pos, k);
                out_dec(v1);
                out_c(' ');
                out_dec(v2);
                out_c(10);
                k++;
            }
            pos++;
        }
        len++;
    }
}

void sec_overlap(void) {
    long k;
    long len;
    void *r;
    k = 1;
    while (k <= 8) {
        len = 0;
        while (len < 34) {
            fill(big, 96, 7);
            r = kct_memcpy(big + 8 + k, big + 8, len);
            out_head('O', k, len, 0);
            out_flag(r == big + 8 + k);
            out_buf(big, 96);
            out_c(10);
            len++;
        }
        k++;
    }
}

long main() {
    sec_set();
    sec_cpy();
    sec_move();
    sec_cmp();
    sec_overlap();
    out_flush();
    return 0;
}
