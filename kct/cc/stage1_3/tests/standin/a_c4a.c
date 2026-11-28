long sys_fstat(long fd, char *buf);
long sys_read(long fd, char *buf, long n);
long kct_fdinfo(long fd, struct kct_obj *dst) {
    char st[KCT_STAT_CAP];
    long r;
    long mode;
    long kind;
    long i;
    if (dst == 0) return -4101;
    if (dst->base == 0) return -4101;
    if (dst->cap < KCT_FDINFO_CAP) return -4102;
    r = sys_fstat(fd, st);
    if (r != 0) return r;
    r = sys_read(fd, st, 0);
    mode = (st[24] & 255) + (st[25] & 255) * 256;
    kind = 3;
    if ((mode & 61440) == 32768) kind = 1;
    if ((mode & 61440) == 4096) kind = 2;
    dst->base[0] = kind;
    i = 1;
    while (i < 9) {
        dst->base[i] = 0;
        if (kind == 1) dst->base[i] = st[47 + i];
        i++;
    }
    return 0;
}
