long sys_write(long fd, char *buf, long n);
#define AREA_CAP 16
char area[AREA_CAP];
char out[4096];
long outn;
long oc(long c) { out[outn] = c; outn = outn + 1; return 0; }
long os(char *s) { long i; i = 0; while (s[i] != 0) { oc(s[i]); i = i + 1; } return 0; }
long od(long v) {
    char t[24];
    long k;
    k = 0;
    if (v < 0) { oc(45); v = 0 - v; }
    if (v == 0) { oc(48); return 0; }
    while (v > 0) { t[k] = 48 + v % 10; v = v / 10; k = k + 1; }
    while (k > 0) { k = k - 1; oc(t[k]); }
    return 0;
}
long hx(long v) { if (v < 10) return 48 + v; return 87 + v; }
long one(long tag, long k, long i, long mode, unsigned long cap) {
    struct kct_obj h;
    long r;
    long j;
    j = 0;
    while (j < AREA_CAP) { area[j] = 165; j = j + 1; }
    h.base = area + 1;
    h.cap = cap;
    if (mode == 1) h.base = 0;
    if (mode == 2) r = kct_arg(i, 0);
    if (mode != 2) r = kct_arg(i, &h);
    oc(tag); od(k); os(" ret="); od(r); os(" area=");
    j = 0;
    while (j < AREA_CAP) { oc(hx((area[j] >> 4) & 15)); oc(hx(area[j] & 15)); j = j + 1; }
    oc(10);
    return 0;
}
long fwd(long tag) {
    one(tag, 1, 0, 0, 6); one(tag, 2, 1, 0, 1); one(tag, 3, 2, 0, 10); one(tag, 4, 2, 0, 12);
    one(tag, 5, 2, 0, 9); one(tag, 6, 1, 0, 0); one(tag, 7, -1, 0, 12); one(tag, 8, 3, 0, 0);
    one(tag, 9, -1, 2, 0); one(tag, 10, 3, 1, 0); one(tag, 11, -1, 0, 0);
    return 0;
}
long rev(long tag) {
    one(tag, 11, -1, 0, 0); one(tag, 10, 3, 1, 0); one(tag, 9, -1, 2, 0); one(tag, 8, 3, 0, 0);
    one(tag, 7, -1, 0, 12); one(tag, 6, 1, 0, 0); one(tag, 5, 2, 0, 9); one(tag, 4, 2, 0, 12);
    one(tag, 3, 2, 0, 10); one(tag, 2, 1, 0, 1); one(tag, 1, 0, 0, 6);
    return 0;
}
long c3(void) { os("Nargc="); od(kct_argc()); oc(10); rev(78); return 0; }
long b2(void) { return c3(); }
long a1(void) { return b2(); }
long main() {
    outn = 0;
    os("Dargc="); od(kct_argc()); oc(10);
    fwd(68);
    a1();
    if (sys_write(1, out, outn) != outn) return 1;
    return 0;
}
