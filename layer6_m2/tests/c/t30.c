/* NOTE 101 - THE TUNNEL MAP v1.2 | LAYER 6 STEP 6.1e | C0 test t30: a string with an embedded zero byte and escaped quotes, 7 bytes = 98 */
long sys_write(long fd, char *buf, long n);
long main() {
    char *s;
    s = "a\0b\"q\'\n";
    sys_write(1, s, 7);
    return s[2] + s[1];
}
