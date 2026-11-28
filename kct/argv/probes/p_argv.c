long sys_write(long fd, char *buf, long n);
long main(long argc) {
    long *p;
    char *s;
    long i;
    long n;
    p = &argc;
    i = 1;
    while (i <= argc) {
        s = p[i];
        n = 0;
        while (s[n] != 0) n = n + 1;
        sys_write(1, s, n);
        sys_write(1, "|", 1);
        i = i + 1;
    }
    if (p[argc + 1] != 0) return 9;
    return 0;
}
