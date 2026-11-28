/* NOTE 101 - THE TUNNEL MAP v1.2 | LAYER 6 STEP 6.1e | C0 test t27: count lines, words, bytes of stdin; print them in decimal */
long sys_read(long fd, char *buf, long n);
long sys_write(long fd, char *buf, long n);
char buf[4096];
char out[32];
long put_num(long v) {
    long i;
    long j;
    char t;
    i = 0;
    if (v == 0) {
        out[0] = '0';
        i = 1;
    }
    while (v > 0) {
        out[i] = '0' + v % 10;
        v = v / 10;
        i = i + 1;
    }
    j = 0;
    while (j < i / 2) {
        t = out[j];
        out[j] = out[i - 1 - j];
        out[i - 1 - j] = t;
        j = j + 1;
    }
    out[i] = '\n';
    sys_write(1, out, i + 1);
    return i;
}
long main() {
    long n;
    long k;
    long bytes;
    long lines;
    long words;
    long inword;
    char c;
    bytes = 0;
    lines = 0;
    words = 0;
    inword = 0;
    n = sys_read(0, buf, 4096);
    while (n > 0) {
        k = 0;
        while (k < n) {
            c = buf[k];
            bytes = bytes + 1;
            if (c == '\n') lines = lines + 1;
            if (c == ' ' || c == '\n' || c == '\t') {
                inword = 0;
            } else {
                if (!inword) {
                    words = words + 1;
                    inword = 1;
                }
            }
            k = k + 1;
        }
        n = sys_read(0, buf, 4096);
    }
    put_num(lines);
    put_num(words);
    put_num(bytes);
    return 0;
}
