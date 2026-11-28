long main(long argc) {
    long *p;
    p = &argc;
    if (p[0 - 2] == 0) return 7;
    return 8;
}
