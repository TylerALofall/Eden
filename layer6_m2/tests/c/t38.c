/* NOTE 101 - THE TUNNEL MAP v1.2 | LAYER 6 STEP 6.2h | test t38: casts and void pointers, compiled by m2 and by gcc+shim (A-22) */
long main(void) {
    long l;
    int i;
    unsigned int u;
    long *pl;
    void *vp;
    long a[2];
    l = 300;
    if ((char) l != 44) return 1;
    if ((unsigned int) -1 != 4294967295) return 2;
    i = -1;
    if (((unsigned long) i >> 63) != 1) return 3;
    l = 70000;
    if ((short) l != 4464) return 4;
    l = 65536;
    l = l * 65536 + 5;
    if ((int) l != 5) return 5;
    a[0] = 7;
    a[1] = 9;
    vp = a;
    pl = (long *) vp;
    if (pl[1] != 9) return 6;
    u = 3000000000;
    if ((long) u != 3000000000) return 7;
    if ((char) 'A' + 1 != 66) return 8;
    (void) l;
    vp = &i;
    if (*(int *) vp != -1) return 9;
    return 38;
}
