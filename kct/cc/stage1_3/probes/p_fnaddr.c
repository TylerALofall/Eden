long sys_fstat(long fd, char *buf);
long h(long a) { return a; }
long main() {
    long p;
    long q;
    p = sys_fstat;
    q = h;
    return 0;
}
