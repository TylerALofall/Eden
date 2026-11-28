/* PROBE: kct/catalog/kct_fnv64.c against the published FNV-1a 64 values - the empty
   string (the offset basis, cbf29ce484222325) and "foobar" (85944171f73967e8).
   Prints each as two decimal halves, high then low, one line each. */
char fv_out[64];
long fv_n;

long fv_c(long c)
{
    fv_out[fv_n] = c;
    fv_n += 1;
    return 0;
}

long fv_num(long v)
{
    char t[24];
    long k;
    k = 0;
    if (v == 0) return fv_c(48);
    while (v > 0) {
        t[k] = 48 + v % 10;
        v = v / 10;
        k += 1;
    }
    while (k > 0) {
        k = k - 1;
        fv_c(t[k] & 255);
    }
    return 0;
}

long fv_line(char *s, long n)
{
    unsigned long h;
    long hi;
    long lo;
    h = kct_fnv64_start();
    h = kct_fnv64_add(h, s, n);
    hi = h >> 32;
    lo = h & 4294967295;
    fv_num(hi);
    fv_c(32);
    fv_num(lo);
    fv_c(10);
    return 0;
}

long main(void)
{
    struct kct_obj o;
    long w;
    fv_n = 0;
    fv_line("", 0);
    fv_line("foobar", 6);
    o.base = fv_out;
    o.cap = 64;
    w = kct_write(1, &o, 0, fv_n);
    if (w != fv_n) return 1;
    return 0;
}
