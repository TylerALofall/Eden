/* NOTE 101 - THE TUNNEL MAP v1.2 | KCT | Round 2 Part A slice_driver.c (Gemini, A-21 subset, 7-bit clean, no # lines) */
/* Capacity evidence rule: every array uses one named constant OBJ_CAP (24) in both declaration and .cap assignment. */

long sys_write(long fd, char *buf, long n);
long sys_exit(long code);

struct kct_obj {
    char *base;
    unsigned long cap;
};

long kct_copy(struct kct_obj *dst, unsigned long doff,
              struct kct_obj *src, unsigned long soff, unsigned long n);

void out_flush(void);
void out_c(unsigned long c);
void out_s(char *s);
void out_u64(unsigned long v);
void out_hex2(unsigned long b);
void fill_pat(char *buf, unsigned long cap, unsigned long seed);
void emit_vec(unsigned long vid, long ret, struct kct_obj *dst);
long main(void);

char outb[8192];
unsigned long outn;
char hex_tab[17];

#define OBJ_CAP 24
char buf_dst[OBJ_CAP];
char buf_src[OBJ_CAP];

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
    if (outn >= 8192) {
        out_flush();
    }
    outb[outn] = c & 255;
    outn = outn + 1;
}

void out_s(char *s)
{
    unsigned long i;
    i = 0;
    while (s[i] != 0) {
        out_c(s[i]);
        i = i + 1;
    }
}

void out_u64(unsigned long v)
{
    char d[24];
    unsigned long n;
    if (v == 0) {
        out_c(48);
        return;
    }
    n = 0;
    while (v > 0) {
        d[n] = (v % 10) + 48;
        v = v / 10;
        n = n + 1;
    }
    while (n > 0) {
        n = n - 1;
        out_c(d[n]);
    }
}

void out_hex2(unsigned long b)
{
    unsigned long v;
    v = b & 255;
    out_c(hex_tab[(v >> 4) & 15]);
    out_c(hex_tab[v & 15]);
}

void fill_pat(char *buf, unsigned long cap, unsigned long seed)
{
    unsigned long i;
    i = 0;
    while (i < cap) {
        buf[i] = (seed + i) & 255;
        i = i + 1;
    }
}

void emit_vec(unsigned long vid, long ret, struct kct_obj *dst)
{
    unsigned long i;
    out_c(86);
    out_u64(vid);
    out_s(" ret=");
    out_u64((unsigned long)ret);
    out_s(" dst=");
    i = 0;
    while (i < dst->cap) {
        out_hex2(dst->base[i]);
        i = i + 1;
    }
    out_c(10);
}

long main(void)
{
    struct kct_obj dst;
    struct kct_obj src;
    struct kct_obj bad;
    unsigned long big_n;
    long r;
    unsigned long i;

    outn = 0;
    i = 0;
    while (i < 16) {
        if (i < 10) {
            hex_tab[i] = 48 + i;
        } else {
            hex_tab[i] = 87 + i;
        }
        i = i + 1;
    }
    hex_tab[16] = 0;

    dst.base = buf_dst;
    dst.cap = OBJ_CAP;
    src.base = buf_src;
    src.cap = OBJ_CAP;

    /* V1: exact room (doff + n == cap) -> 0 */
    fill_pat(buf_dst, OBJ_CAP, 160);
    fill_pat(buf_src, OBJ_CAP, 16);
    r = kct_copy(&dst, 16, &src, 0, 8);
    emit_vec(1, r, &dst);

    /* V2: one byte too many -> 3, dst unchanged */
    fill_pat(buf_dst, OBJ_CAP, 160);
    fill_pat(buf_src, OBJ_CAP, 16);
    r = kct_copy(&dst, 17, &src, 0, 8);
    emit_vec(2, r, &dst);

    /* V3: doff == cap, n == 0 -> 0, dst unchanged */
    fill_pat(buf_dst, OBJ_CAP, 160);
    r = kct_copy(&dst, 24, &src, 0, 0);
    emit_vec(3, r, &dst);

    /* V4: doff > cap -> 3, dst unchanged */
    fill_pat(buf_dst, OBJ_CAP, 160);
    r = kct_copy(&dst, 25, &src, 0, 0);
    emit_vec(4, r, &dst);

    /* V5: n near top of unsigned long (wrap attempt) -> 3, dst unchanged */
    fill_pat(buf_dst, OBJ_CAP, 160);
    big_n = 0;
    big_n = big_n - 1;
    r = kct_copy(&dst, 4, &src, 0, big_n);
    emit_vec(5, r, &dst);

    /* V6: source range too short -> 4, dst unchanged */
    fill_pat(buf_dst, OBJ_CAP, 160);
    r = kct_copy(&dst, 0, &src, 20, 8);
    emit_vec(6, r, &dst);

    /* V7: overlap backward in one object (doff > soff) -> 0 */
    fill_pat(buf_dst, OBJ_CAP, 65);
    r = kct_copy(&dst, 4, &dst, 2, 8);
    emit_vec(7, r, &dst);

    /* V8: overlap forward in one object (doff < soff) -> 0 */
    fill_pat(buf_dst, OBJ_CAP, 65);
    r = kct_copy(&dst, 2, &dst, 4, 8);
    emit_vec(8, r, &dst);

    /* V9: null dst -> 1, dst unchanged */
    fill_pat(buf_dst, OBJ_CAP, 160);
    r = kct_copy(0, 0, &src, 0, 4);
    emit_vec(9, r, &dst);

    /* V10: null src -> 2, dst unchanged */
    fill_pat(buf_dst, OBJ_CAP, 160);
    r = kct_copy(&dst, 0, 0, 0, 4);
    emit_vec(10, r, &dst);

    /* V11: dst->base == 0 -> 1 */
    fill_pat(buf_dst, OBJ_CAP, 160);
    bad.base = 0;
    bad.cap = OBJ_CAP;
    r = kct_copy(&bad, 0, &src, 0, 4);
    emit_vec(11, r, &dst);

    /* V12: src->base == 0 -> 2 */
    fill_pat(buf_dst, OBJ_CAP, 160);
    r = kct_copy(&dst, 0, &bad, 0, 4);
    emit_vec(12, r, &dst);

    out_flush();
    return 0;
}
