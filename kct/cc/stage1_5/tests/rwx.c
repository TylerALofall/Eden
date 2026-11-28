long sys_read(long fd, char *b, long n);
long sys_write(long fd, char *b, long n);
long sys_exit(long c);
long main() {
    char b[4];
    long n;
    n = sys_read(0, b, 4);
    sys_write(1, b, n);
    sys_exit(9);
    return 0;
}
