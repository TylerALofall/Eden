long sys_write(long fd, char *b, long n);
long main() {
    sys_write(1, "hello\n", 6);
    return 0;
}
