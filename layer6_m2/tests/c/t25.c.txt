/* NOTE 101 - THE TUNNEL MAP v1.2 | LAYER 6 STEP 6.1d | C0 test t25: escapes copied into a global char array = 12 */
long sys_write(long fd, char *buf, long n);
char line[16];
long main() {
    char *s;
    long i;
    s = "tab\there\\ok\n";
    i = 0;
    while (s[i]) {
        line[i] = s[i];
        i = i + 1;
    }
    sys_write(1, line, i);
    return i;
}
