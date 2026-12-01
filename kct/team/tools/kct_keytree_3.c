/* kct_keytree_3.c - writes THE KEY TREE, version 3: the same tree as version 2 (keys 32-127), in the ONE SHAPE -
 * every node an item named 0 or 1, each leaf an item whose value is its key's class (log 986: the shape Astra's review
 * proved; logs 1002-1003). A key's code, hex and Unicode number are read from its path, not stored ("no model needs
 * it by heart"). Root item eden, branch keys: a ref to a key is /keys/<bit>/.../<bit> (seven bits).
 * Usage: kct_keytree <absolute output file>
 * The tree starts at the absolute bottom, on/off, and splits 0 / 1 at every level. Seven levels down, each path
 * IS one key: the path's bits are the key's code. Only her keys exist: ASCII 32-127 - a branch that reaches none of
 * them is not written. No IDs: a thing's place is its path. No words: the word tree is filled later from the
 * dictionary, and her lessons point into this tree.
 * exit 0 ok / 1 refused (output too big, write failed) / 2 usage. Zero heap, zero float, no standard header. */

struct kct_obj {
    char *base;
    long cap;
};

long sys_open(char *path, long flags, long mode);
long sys_write(long fd, char *buf, long n);
long sys_close(long fd);

#include "kct_argc.c"
#include "kct_arg.c"

char out_path[4096];
char x[262144];
long xl;
long xbad;

long xch(long c)
{
    if (xl >= 262143) { xbad = 1; return -1; }
    x[xl] = c; xl++; x[xl] = 0;
    return 0;
}

long xadd(char *s)
{
    long i;
    i = 0;
    while (s[i]) { xch(s[i]); i++; }
    return 0;
}

long xnum(long v)
{
    char t[32];
    long n;
    n = 0;
    if (v == 0) return xch(48);
    while (v > 0) { t[n] = 48 + (v % 10); v = v / 10; n++; }
    while (n > 0) { n--; xch(t[n]); }
    return 0;
}

long xhex2(long v)
{
    char *h;
    h = "0123456789ABCDEF";
    xch(h[(v / 16) % 16]);
    xch(h[v % 16]);
    return 0;
}

/* the first d bits of a path whose value is p, most significant first */
long xbits(long p, long d)
{
    long b;
    b = 1;
    while (d > 1) { b = b * 2; d--; }
    while (b > 0) { if (p & b) xch(49); else xch(48); b = b / 2; }
    return 0;
}

long xindent(long d)
{
    long i;
    i = 0;
    while (i < d + 2) { xch(32); xch(32); i++; }
    return 0;
}

/* a character as XML text: the five that XML reserves are written as entities */
long xtext(long c)
{
    if (c == 38) return xadd("&amp;");
    if (c == 60) return xadd("&lt;");
    if (c == 62) return xadd("&gt;");
    if (c == 34) return xadd("&quot;");
    if (c == 39) return xadd("&apos;");
    return xch(c);
}

char *key_class(long c)
{
    if (c >= 48 && c <= 57) return "digit";
    if (c >= 65 && c <= 90) return "capital";
    if (c >= 97 && c <= 122) return "small";
    if (c == 127) return "control";
    if (c == 32) return "space";
    return "mark";
}

long leaf(long c)
{
    xindent(7);
    xadd("<item name=\""); xnum(c % 2);
    xadd("\" value=\""); xadd(key_class(c));
    return xadd("\"/>\n");
}

/* the node at depth d whose path has value p: write its two children that reach a key 32-127 */
long node(long p, long d)
{
    long b;
    long q;
    long e;
    long span;
    long lo;
    long hi;
    b = 0;
    while (b < 2) {
        q = p * 2 + b;
        e = d + 1;
        span = 1;
        lo = e;
        while (lo < 7) { span = span * 2; lo++; }
        lo = q * span;
        hi = lo + span - 1;
        if (hi >= 32 && lo <= 127) {
            if (e == 7) leaf(q);
            else {
                xindent(e - 1);
                xadd("<item name=\""); xnum(b);
                xadd("\">\n");
                node(q, e);
                xindent(e - 1);
                xadd("</item>\n");
            }
        }
        b++;
    }
    return 0;
}

long main(void)
{
    struct kct_obj o;
    long fd;
    long w;
    long off;
    if (kct_argc() != 2) return 2;
    o.base = out_path; o.cap = 4096;
    if (kct_arg(1, &o) <= 0 || out_path[0] != 47) return 2;
    xl = 0; xbad = 0;
    xadd("<?xml version=\"1.0\" encoding=\"us-ascii\"?>\n");
    xadd("<!-- THE KEY TREE, version 3, made by kct_keytree (our compiler), in the one shape. From the absolute bottom: on/off,\n");
    xadd("     then 0 / 1 at every level. Seven levels down, each path IS one key - its bits are the key's code; the leaf's value is\n");
    xadd("     its class (space, mark, digit, capital, small, control). Only her keys exist (ASCII 32-127): a branch that reaches\n");
    xadd("     none of them is not written. No IDs: a key is found by its path, /keys/<seven bits>; its code, hex and Unicode\n");
    xadd("     number are read from the path. The words grow on these leaves (her list points at them). -->\n");
    xadd("<item name=\"eden\">\n");
    xadd("  <item name=\"keys\">\n");
    node(0, 0);
    xadd("  </item>\n");
    xadd("</item>\n");
    if (xbad) return 1;
    fd = sys_open(out_path, 193, 420);
    if (fd < 0) return 1;
    off = 0;
    while (off < xl) {
        w = sys_write(fd, x + off, xl - off);
        if (w <= 0) { sys_close(fd); return 1; }
        off = off + w;
    }
    sys_close(fd);
    return 0;
}
