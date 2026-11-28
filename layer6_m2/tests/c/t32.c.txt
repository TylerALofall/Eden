/* NOTE 101 - THE TUNNEL MAP v1.2 | LAYER 6 STEP 6.2c | test t32: for, break, continue, compiled by m2 and by gcc+shim (A-22) */
long sys_write(long fd, char *buf, long n);
char out[16];
long main() {
    long i;
    long j;
    long s;
    long n;
    long k;
    s = 0;
    for (i = 0; i < 10; i = i + 1) s = s + i;
    if (s != 45) return 1;
    s = 0;
    for (i = 0; i < 10; i = i + 1) {
        if (i % 2) continue;
        s = s + i;
    }
    if (s != 20) return 2;
    n = 0;
    for (;;) {
        n = n + 1;
        if (n == 7) break;
    }
    if (n != 7) return 3;
    s = 0;
    for (i = 0; i < 4; i = i + 1) {
        for (j = 0; j < 4; j = j + 1) {
            if (j == i) break;
            s = s + 10;
        }
    }
    if (s != 60) return 4;
    k = 0;
    i = 0;
    while (i < 10) {
        i = i + 1;
        if (i > 5) continue;
        k = k + 1;
    }
    if (k != 5) return 5;
    i = 0;
    while (1) {
        i = i + 1;
        if (i == 3) break;
    }
    if (i != 3) return 6;
    k = 0;
    for (i = 0; i < 3; ) {
        k = k + 1;
        i = i + 1;
    }
    if (k != 3) return 7;
    i = 5;
    for (; i > 0; i = i - 1) {
    }
    if (i != 0) return 8;
    s = 0;
    for (i = 0; i < 3; i = i + 1) {
        j = 0;
        while (j < 5) {
            j = j + 1;
            if (j == 2) continue;
            if (j == 4) break;
            s = s + 1;
        }
    }
    if (s != 6) return 9;
    out[0] = 'f';
    out[1] = 'o';
    out[2] = 'r';
    out[3] = 10;
    sys_write(1, out, 4);
    return 60 + s;
}
