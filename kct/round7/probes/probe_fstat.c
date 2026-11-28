long sys_fstat(long fd, char *buf);
char st[144];
long main() {
    long r;
    r = sys_fstat(0, st);
    if (r == 0) return 0;
    return 1;
}
