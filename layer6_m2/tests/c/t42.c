/* t42 - 6.2l: & on a struct or array that is the FIRST member (offset 0), through a pointer.
   Before 6.2l, m2 deleted the pointer's own load and gave the address of the pointer variable.
   Predicted by hand before the run: every check holds, exit 42 (gcc + shim gives 42). */

struct inner
{
    long x;
    long y;
};

struct outer
{
    struct inner in;
    long n;
};

struct holder
{
    char buf[8];
    long k;
};

struct box
{
    struct outer *o;
    long k;
};

long main()
{
    struct outer v;
    struct outer *p;
    struct holder h;
    struct holder *hp;
    struct box b;
    struct box *bp;
    struct inner *q;
    char *c;
    v.in.x = 1;
    v.in.y = 2;
    v.n = 3;
    h.buf[0] = 1;
    p = &v;
    hp = &h;
    b.o = p;
    bp = &b;
    q = &p->in;
    q->x = 10;
    if (v.in.x != 10) return 1;
    q = &(p->in);
    q->y = 20;
    if (v.in.y != 20) return 2;
    q = &(*p).in;
    q->x = 30;
    if (v.in.x != 30) return 3;
    q = &bp->o->in;
    q->x = 40;
    if (v.in.x != 40) return 4;
    c = (char *)&hp->buf;
    c[0] = 5;
    if (h.buf[0] != 5) return 5;
    if (p != &v) return 6;
    if (hp != &h) return 7;
    return 42;
}
