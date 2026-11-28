long *sys_argp(void);
long kct_argc(void) {
    long *p;
    p = sys_argp();
    return p[0];
}
long kct_arg(long i, struct kct_obj *dst) {
    long *p;
    long argc;
    char *s;
    unsigned long n;
    unsigned long j;
    if (dst == 0) return -4103;
    if (dst->base == 0) return -4103;
    p = sys_argp();
    argc = p[0];
    if (i < 0) return -4104;
    if (i >= argc) return -4104;
    if (dst->cap == 0) return -4105;
    s = (char *)p[1 + i];
    n = 0;
    while (n < dst->cap) {
        if (s[n] == 0) break;
        n++;
    }
    if (n >= dst->cap) return -4105;
    j = 0;
    while (j <= n) {
        dst->base[j] = s[j];
        j++;
    }
    return (long)n;
}
