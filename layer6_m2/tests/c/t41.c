/* NOTE 101 - THE TUNNEL MAP v1.2 | LAYER 6 STEP 6.2k | test t41: global and local arrays of structs, a struct array inside a struct, pointer steps over structs, compiled by m2 and by gcc+shim (A-22) */
struct cell {
    char tag;
    short val;
};
struct pt {
    long x;
    long y;
};
struct poly {
    long n;
    struct pt v[3];
};
struct pt gpts[4];
struct cell gcells[5];
long main(void) {
    struct pt lp[3];
    struct cell lc[2];
    struct poly pg;
    struct pt *p;
    struct cell *c;
    long i;
    long s;
    if (sizeof(struct cell) != 4) return 1;
    if (sizeof(struct poly) != 56) return 2;
    for (i = 0; i < 4; i++) {
        gpts[i].x = i;
        gpts[i].y = i * 10;
    }
    s = 0;
    for (i = 0; i < 4; i++) s += gpts[i].x + gpts[i].y;
    if (s != 66) return 3;
    for (i = 0; i < 5; i++) {
        gcells[i].tag = 'a' + i;
        gcells[i].val = i * 100;
    }
    if (gcells[4].tag != 'e' || gcells[3].val != 300) return 4;
    c = gcells;
    c += 2;
    if (c->tag != 'c' || c->val != 200) return 5;
    if (c - gcells != 2) return 6;
    if ((char *) c - (char *) gcells != 8) return 7;
    lp[0].x = 1;
    lp[1].x = 2;
    lp[2].x = 3;
    p = lp;
    p++;
    if (p->x != 2) return 8;
    if ((p + 1)->x != 3) return 9;
    if (&lp[2] - &lp[0] != 2) return 10;
    lc[1].val = -7;
    if (lc[1].val != -7) return 11;
    pg.n = 3;
    for (i = 0; i < pg.n; i++) pg.v[i].y = i + 1;
    s = 0;
    for (i = 0; i < 3; i++) s += pg.v[i].y;
    if (s != 6) return 12;
    p = &pg.v[1];
    if (p->y != 2) return 13;
    return 41;
}
