/* NOTE 101 - THE TUNNEL MAP v1.2 | LAYER 6 STEP 6.1d | C0 test t19: hello, world - the first compared OUTPUT */
long sys_write(long fd, char *buf, long n);
long main() {
    sys_write(1, "Hello, world!\n", 14);
    return 0;
}
