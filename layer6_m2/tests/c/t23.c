/* NOTE 101 - THE TUNNEL MAP v1.2 | LAYER 6 STEP 6.1d | C0 test t23: a string walked with a pointer, char literals = 3 */
long sys_write(long fd, char *buf, long n);
long len0(char *s) {
    char *p;
    p = s;
    while (*p) {
        p = p + 1;
    }
    return p - s;
}
long main() {
    char *msg;
    msg = "pointer walk\n";
    sys_write(1, msg, len0(msg));
    if ('A' == 65) {
        if ('\n' == 10) {
            return len0("abc") + 'a' - 97;
        }
    }
    return 99;
}
