#define OBJ_A_CAP 16
#define OBJ_B_CAP 10
#define WIN_OFF 4
#define WIN_CAP 8
char obj_a[OBJ_A_CAP];
char obj_b[OBJ_B_CAP];
char rep[8192];
long repn;
struct kct_obj ha;
struct kct_obj haw;
struct kct_obj hb;
struct kct_obj hbad;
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
        obj_a[i] = 97 + i;
        i = i + 1;
    }
    i = 0;
    while (i < OBJ_B_CAP) {
        obj_b[i] = 113 + i;
        i = i + 1;
    }
    return 0;
}
long untouched() {
    long i;
    i = 0;
    while (i < OBJ_A_CAP) {
        if (obj_a[i] != 97 + i) return 0;
        i = i + 1;
    }
    i = 0;
    while (i < OBJ_B_CAP) {
        if (obj_b[i] != 113 + i) return 0;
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
long run(long k, long fn, long fd, struct kct_obj *h, unsigned long off, unsigned long n, long which) {
    long r;
    reset();
    r = 0;
    if (fn == 1) r = kct_read(fd, h, off, n);
    if (fn == 2) r = kct_write(fd, h, off, n);
    put_c(86);
    put_dec(k);
    put_s(" ret=");
    put_dec(r);
    put_s(" dst=");
    if (which == 1) put_obj(obj_a, OBJ_A_CAP);
    if (which == 2) put_obj(obj_b, OBJ_B_CAP);
    if (which == 0) {
        if (untouched() == 0) put_s(" CHANGED");
    }
    put_c(10);
    return 0;
}
long main() {
    unsigned long mx;
    long bad;
    long w;
    repn = 0;
    ha.base = obj_a;
    ha.cap = OBJ_A_CAP;
    haw.base = obj_a + WIN_OFF;
    haw.cap = WIN_CAP;
    hb.base = obj_b;
    hb.cap = OBJ_B_CAP;
    hbad.base = 0;
    hbad.cap = 0;
    mx = 0;
    mx = mx - 1;
    bad = 0;
    bad = bad - 1;
    run(1, 1, 0, &ha, 4, 12, 1);
    run(2, 1, 0, &ha, 4, 13, 1);
    run(3, 1, 0, &ha, 0, 3, 1);
    run(4, 1, 0, &ha, 16, 0, 1);
    run(5, 1, 0, &ha, 17, 0, 1);
    run(6, 1, 0, &ha, 1, mx, 1);
    run(7, 1, 0, &ha, mx, 2, 1);
    run(8, 1, 0, 0, 0, 1, 0);
    run(9, 1, 0, &hbad, 0, 1, 0);
    run(10, 1, bad, &ha, 0, 4, 1);
    run(11, 1, 1, &ha, 0, 4, 1);
    run(12, 1, bad, &ha, 16, 0, 1);
    run(13, 1, bad, &ha, 4, 13, 1);
    run(14, 1, bad, 0, 0, 1, 0);
    run(15, 1, 0, &haw, 0, 8, 1);
    run(16, 1, 0, &haw, 1, 8, 1);
    run(17, 1, 0, &ha, 2, 14, 1);
    run(18, 1, 0, &ha, 0, 16, 1);
    run(19, 2, 1, &hb, 1, 3, 2);
    run(20, 2, 1, &hb, 6, 4, 2);
    run(21, 2, 1, &hb, 6, 5, 2);
    run(22, 2, 1, &hb, 10, 0, 2);
    run(23, 2, 1, &hb, 11, 0, 2);
    run(24, 2, 1, &hb, 1, mx, 2);
    run(25, 2, 1, &hb, mx, 2, 2);
    run(26, 2, 1, 0, 0, 1, 0);
    run(27, 2, 1, &hbad, 0, 1, 0);
    run(28, 2, bad, &hb, 0, 4, 2);
    run(29, 2, 0, &hb, 0, 4, 2);
    run(30, 2, bad, &hb, 10, 0, 2);
    run(31, 2, 0, &hb, 6, 5, 2);
    run(32, 2, 0, 0, 0, 1, 0);
    run(33, 2, 1, &hb, 0, 10, 2);
    w = sys_write(2, rep, repn);
    if (w != repn) return 1;
    return 0;
}
