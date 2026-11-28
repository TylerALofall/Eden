char buf[8];
long fnv_check(char *s, long n, long want_hi, long want_lo) {
    unsigned long h;
    long hi;
    long lo;
    long i;
    h = 3421674724;
    h = h << 32;
    h = h | 2216829733;
    i = 0;
    while (i < n) {
        h = h ^ (s[i] & 255);
        h = h * 1099511628211;
        i++;
    }
    hi = h >> 32;
    lo = h & 4294967295;
    if (hi != want_hi) return 1;
    if (lo != want_lo) return 2;
    return 0;
}
long main() {
    long r;
    r = fnv_check("foobar", 6, 2241085809, 4147734504);
    if (r != 0) return r;
    r = fnv_check("foobar", 6, 2241085809, 4147734505);
    if (r != 2) return 9;
    return 0;
}
