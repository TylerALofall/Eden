/* the captain's judging driver, round 6 task 6-C: Gemini's 28 blind vectors (built from the card only) on Astra's kct_decimal_field (unchanged); A = 24 bytes "A".."X", reset before every vector */
#define OBJ_A_CAP 24
char obj_a[OBJ_A_CAP];
char rep[8192];
long repn;
struct kct_obj ha;
struct kct_obj hbad;
long sys_write(long fd, char *buf, long n);
long put_c(long c) { rep[repn] = c; repn = repn + 1; return 0; }
long put_s(char *s) { long i; i = 0; while (s[i] != 0) { put_c(s[i]); i = i + 1; } return 0; }
long put_dec(long v) {
    char t[24];
    long k;
    k = 0;
    if (v < 0) {
        put_c(45);
        v = 0 - v;
    }
    if (v == 0) {
        put_c(48);
        return 0;
    }
    while (v > 0) {
        t[k] = 48 + v % 10;
        v = v / 10;
        k = k + 1;
    }
    while (k > 0) {
        k = k - 1;
        put_c(t[k]);
    }
    return 0;
}
long hexc(long v) {
    if (v < 10) return 48 + v;
    return 87 + v;
}
long reset() {
    long i;
    i = 0;
    while (i < OBJ_A_CAP) {
        obj_a[i] = 65 + i;
        i = i + 1;
    }
    return 0;
}
long untouched() {
    long i;
    i = 0;
    while (i < OBJ_A_CAP) {
        if (obj_a[i] != 65 + i) return 0;
        i = i + 1;
    }
    return 1;
}
long put_obj(char *p, long n) {
    long i;
    i = 0;
    while (i < n) {
        put_c(hexc((p[i] >> 4) & 15));
        put_c(hexc(p[i] & 15));
        i = i + 1;
    }
    return 0;
}
long run(long k, struct kct_obj *h, unsigned long off, unsigned long value, unsigned long width, long which) {
    long r;
    reset();
    r = kct_decimal_field(h, off, value, width);
    put_c(86);
    put_dec(k);
    put_s(" ret=");
    put_dec(r);
    put_s(" dst=");
    if (which == 1) put_obj(obj_a, OBJ_A_CAP);
    if (which == 0) {
        if (untouched() == 0) put_s(" CHANGED");
    }
    put_c(10);
    return 0;
}
long main() {
    unsigned long mx;
    unsigned long mxm1;
    unsigned long half;
    unsigned long highbit;
    long w;
    repn = 0;
    ha.base = obj_a;
    ha.cap = OBJ_A_CAP;
    hbad.base = 0;
    hbad.cap = OBJ_A_CAP;
    mx = 0;
    mx = mx - 1;
    mxm1 = mx - 1;
    half = mx / 2;
    highbit = half + 1;
    run(1, &ha, 0, 0, 0, 1);
    run(2, &ha, 0, 0, 1, 1);
    run(3, &ha, 0, 0, 7, 1);
    run(4, &ha, 0, 7, 0, 1);
    run(5, &ha, 0, 9, 3, 1);
    run(6, &ha, 0, 10, 2, 1);
    run(7, &ha, 0, 12345, 3, 1);
    run(8, &ha, 0, 12345, 5, 1);
    run(9, &ha, 0, 12345, 8, 1);
    run(10, &ha, 4, 0, 20, 1);
    run(11, &ha, 0, mx, 0, 1);
    run(12, &ha, 4, mx, 20, 1);
    run(13, &ha, 2, mxm1, 10, 1);
    run(14, &ha, 2, half, 20, 1);
    run(15, &ha, 2, highbit, 19, 1);
    run(16, &ha, 5, 987654321, 12, 1);
    run(17, &ha, 17, 123, 7, 1);
    run(18, &ha, 18, 123, 7, 1);
    run(19, &ha, 22, 123, 0, 1);
    run(20, &ha, 5, mx, 0, 1);
    run(21, &ha, 0, 0, 21, 1);
    run(22, &ha, 0, 1, mx, 1);
    run(23, &ha, 24, 0, 0, 1);
    run(24, &ha, 25, 0, 0, 1);
    run(25, &ha, mx, 0, 0, 1);
    run(26, 0, 25, 0, 21, 0);
    run(27, &hbad, 0, 42, 5, 0);
    run(28, &hbad, 25, 42, 21, 0);
    w = sys_write(1, rep, repn);
    if (w != repn) return 1;
    return 0;
}
