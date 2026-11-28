#define OBJ_A_CAP 24
#define OBJ_B_CAP 12
char obj_a[OBJ_A_CAP];
char obj_b[OBJ_B_CAP];
char outb[4096];
long outn;
struct kct_obj ha;
struct kct_obj hb;
struct kct_obj htwin;
struct kct_obj hbad;
long put_c(long c) { outb[outn] = c; outn = outn + 1; return 0; }
long put_s(char *s) { long i; i = 0; while (s[i] != 0) { put_c(s[i]); i = i + 1; } return 0; }
long put_dec(long v) { char t[24]; long k; k = 0;
    if (v == 0) { put_c(48); return 0; } while (v > 0) { t[k] = 48 + v % 10; v = v / 10; k = k + 1; } while (k > 0) { k = k - 1; put_c(t[k]); } return 0; }
long hexc(long v) { if (v < 10) return 48 + v; return 87 + v; }
long b_at(long i) {
    if (i == 0) return 128;
    if (i == 1) return 255;
    if (i == 2) return 0;
    if (i == 3) return 127;
    if (i == 4) return 165;
    if (i == 5) return 90;
    if (i == 6) return 195;
    if (i == 7) return 60;
    if (i == 8) return 16;
    if (i == 9) return 239;
    if (i == 10) return 66;
    return 189;
}
long reset() { long i; i = 0; while (i < OBJ_A_CAP) { obj_a[i] = i; i = i + 1; }
    i = 0;
    while (i < OBJ_B_CAP) { obj_b[i] = b_at(i); i = i + 1; } return 0; }
long untouched() { long i; i = 0; while (i < OBJ_A_CAP) { if (obj_a[i] != i) return 0; i = i + 1; }
    i = 0;
    while (i < OBJ_B_CAP) { if (obj_b[i] != b_at(i)) return 0; i = i + 1; } return 1; }
long emit(long k, long r, struct kct_obj *d) {
    unsigned long i;
    put_c(86); put_dec(k); put_s(" ret="); put_dec(r); put_s(" dst=");
    if (d != 0) { if (d->base != 0) { i = 0; while (i < d->cap) { put_c(hexc((d->base[i] >> 4) & 15)); put_c(hexc(d->base[i] & 15)); i = i + 1; } } }
    if (d == 0) { if (untouched() == 0) put_s(" CHANGED"); }
    if (d != 0) { if (d->base == 0) { if (untouched() == 0) put_s(" CHANGED"); } }
    put_c(10);
    return 0;
}
long run(long k, struct kct_obj *d, unsigned long doff, struct kct_obj *s, unsigned long soff, unsigned long n) {
    long r;
    reset();
    r = kct_copy(d, doff, s, soff, n);
    emit(k, r, d);
    return 0;
}
long main() {
    unsigned long mx;
    long w;
    outn = 0;
    ha.base = obj_a; ha.cap = OBJ_A_CAP;
    hb.base = obj_b; hb.cap = OBJ_B_CAP;
    htwin.base = obj_a; htwin.cap = OBJ_A_CAP;
    hbad.base = 0; hbad.cap = 0;
    mx = 0; mx = mx - 1;
    run(1, &ha, 12, &hb, 0, 12);
    run(2, &ha, 13, &hb, 0, 12);
    run(3, &ha, 24, &hb, 12, 0);
    run(4, &ha, 25, &hb, 0, 0);
    run(5, &ha, 8, &hb, 0, mx);
    run(6, &ha, 0, &hb, 8, 5);
    run(7, &ha, 0, &ha, 3, 12);
    run(8, &ha, 3, &ha, 0, 12);
    run(9, 0, 0, &hb, 0, 1);
    run(10, &ha, 0, 0, 0, 1);
    run(11, &hbad, 0, 0, 0, 1);
    run(12, &ha, 25, &hbad, 0, 0);
    run(13, &ha, 24, &hb, 12, 1);
    run(14, &ha, 0, &hb, 13, 0);
    run(15, &ha, 4, &ha, 4, 8);
    run(16, &ha, mx, &hb, 0, 2);
    run(17, &ha, 1, &hb, mx, 2);
    run(18, &ha, 2, &hb, 3, 4);
    run(19, &ha, 2, &htwin, 0, 10);
    run(20, 0, 0, 0, 0, 0);
    w = sys_write(1, outb, outn);
    if (w != outn) return 1;
    return 0;
}
