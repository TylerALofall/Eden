/* NOTE 101 - THE TUNNEL MAP v1.2 | LAYER 6 STEP 6.1e | C0 test t26: cat - stdin to stdout in 4096-byte reads; exit = bytes % 256 */
long sys_read(long fd, char *buf, long n);
long sys_write(long fd, char *buf, long n);
char buf[4096];
long main() {
    long n;
    long total;
    total = 0;
    n = sys_read(0, buf, 4096);
    while (n > 0) {
        sys_write(1, buf, n);
        total = total + n;
        n = sys_read(0, buf, 4096);
    }
    return total % 256;
}
