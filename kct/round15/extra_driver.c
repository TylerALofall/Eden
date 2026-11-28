long sys_write(long fd, char *buf, long n);
#define BUF_CAP 8
char buf[BUF_CAP];
char o[128];
long on;
long oc(long c) { o[on] = c; on = on + 1; return 0; }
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
long main() {
    struct kct_obj h;
    long r;
    long j;
    on = 0;
    j = 0;
    while (j < BUF_CAP) { buf[j] = 165; j = j + 1; }
    h.base = buf + 1;
    h.cap = 3;
    od(kct_argc());
    oc(32);
    r = kct_arg(1, &h);
    od(r);
    oc(32);
    j = 0;
    while (j < BUF_CAP) { oc(hx((buf[j] >> 4) & 15)); oc(hx(buf[j] & 15)); j = j + 1; }
    oc(10);
    sys_write(1, o, on);
    return 0;
}
