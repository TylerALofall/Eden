long g(int fd) {
    if (fd == -1) return 5;
    if (fd < 0) return 6;
    return 7;
}
long main() {
    long a;
    a = 0;
    a = a - 1;
    if (g(a) != 5) return 1;
    if (g(3) != 7) return 2;
    return 9;
}
