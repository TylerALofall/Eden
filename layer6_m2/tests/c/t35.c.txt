/* NOTE 101 - THE TUNNEL MAP v1.2 | LAYER 6 STEP 6.2e | test t35: bitwise & | ^ ~ and shifts << >>, compiled by m2 and by gcc+shim (A-22) */
long sys_write(long fd, char *buf, long n);
long main() {
    long a;
    long l;
    int i;
    unsigned int u;
    unsigned long ul;
    char out[4];
    a = 12;
    if ((a & 10) != 8) return 1;
    if ((a | 3) != 15) return 2;
    if ((a ^ 5) != 9) return 3;
    if (~a != -13) return 4;
    if ((1 << 10) != 1024) return 5;
    if ((a >> 2) != 3) return 6;
    i = -16;
    if ((i >> 2) != -4) return 7;
    u = 0x80000000;
    if ((u >> 31) != 1) return 8;
    if ((u << 1) != 0) return 9;
    if (~u != 0x7fffffff) return 10;
    ul = 1;
    if ((ul << 40) != 1099511627776) return 11;
    l = -1;
    if ((l >> 60) != -1) return 12;
    if ((a & 4 && 2) != 1) return 13;
    if ((~0 & 0xff) != 255) return 14;
    if ((a << 1 < 25) != 1) return 15;
    ul = 0;
    ul = ul - 1;
    if ((ul >> 63) != 1) return 16;
    out[0] = 'b';
    out[1] = 'i';
    out[2] = 't';
    out[3] = 10;
    sys_write(1, out, 4);
    return (a << 2) | 3;
}
