char rec[KCT_FDINFO_CAP];
long sys_write(long fd, char *buf, long n);
long main() {
    struct kct_obj h;
    long r;
    h.base = rec;
    h.cap = KCT_FDINFO_CAP;
    r = kct_fdinfo(0, &h);
    if (r != 0) return 100 - r;
    sys_write(1, rec, KCT_FDINFO_CAP);
    return 0;
}
