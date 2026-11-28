/* NOTE 101 - THE TUNNEL MAP v1.2 | LAYER 6 STEP 6.2j | test t40: structs - layout, . and ->, nested, self-reference, & on members, compiled by m2 and by gcc+shim (A-22) */
struct point {
    long x;
    long y;
};
struct rec {
    char c;
    int i;
    short s;
    long l;
    struct point p;
    char name[5];
    struct rec *next;
};
struct rec g;
long sum(struct point *p);
long sum(struct point *p) {
    return p->x + p->y;
}
long main(void) {
    struct point a;
    struct rec r;
    struct rec *rp;
    long *lp;
    a.x = 3;
    a.y = 4;
    if (sum(&a) != 7) return 1;
    if (sizeof(struct point) != 16) return 2;
    if (sizeof(struct rec) != 56) return 3;
    r.c = 'k';
    r.i = -5;
    r.s = 300;
    r.l = 1000000;
    r.p.x = 10;
    r.p.y = 20;
    r.name[0] = 'h';
    r.name[4] = 'o';
    r.next = &g;
    g.l = 77;
    rp = &r;
    if (rp->c != 'k') return 4;
    if (rp->i + rp->s != 295) return 5;
    if (rp->p.x + rp->p.y != 30) return 6;
    if (rp->next->l != 77) return 7;
    rp->next->l += 3;
    if (g.l != 80) return 8;
    lp = &rp->p.y;
    *lp = 21;
    if (r.p.y != 21) return 9;
    if (sum(&rp->p) != 31) return 10;
    if (r.name[0] != 'h' || r.name[4] != 'o') return 11;
    if ((char *) &r.l - (char *) &r != 16) return 12;
    rp->i++;
    if (r.i != -4) return 13;
    return 40;
}
