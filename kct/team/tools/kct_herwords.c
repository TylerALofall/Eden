/* kct_herwords.c - writes HER WORD LIST, level 3 (Claude, 2026-12-01; the Architect, log 1002: "level 3 should be her
 * personal list as they are taught ... Have the dictionary be pointed at" - school words only for now).
 * Usage: kct_herwords <absolute LIBRARY_INDEX.txt> <absolute dictionary render> <absolute out file>
 * A school word is an item name in the library index made of small letters and spaces only, at least two long - so the
 * letters, digits and marks (keys, level 2) and the math cards (rows of keys) are not words. Words enter in teaching
 * order: the order of the index, which is the lessons' own order (lesson, layer, item).
 * Out, in the one shape (root eden):
 *   /words/<key>/.../<key>        her words spelled key by key; each step is a ref to its key, /keys/<seven bits>
 *     .../end/dictionary          a ref to the word's entry in the big dictionary, /forms/<key>/.../end - or the value
 *                                 "not in the dictionary"
 *     .../end/order               the teaching order (1 = first taught) - a fact, not how the word is found
 *     .../end/taught/<i>          every lesson address that teaches it (citations, log 987)
 *   /in_order/<n>                 a ref to the n-th taught word, so lessons can walk her words in order
 * Nothing is copied from the dictionary: her list points. Never writes over an existing file.
 * exit 0 ok / 1 refused (reason on standard error) / 2 usage. Zero heap, zero float, no standard header. */

struct kct_obj {
    char *base;
    long cap;
};

long sys_open(char *path, long flags, long mode);
long sys_read(long fd, char *buf, long n);
long sys_write(long fd, char *buf, long n);
long sys_close(long fd);

#include "kct_argc.c"
#include "kct_arg.c"

char idx_path[4096];
char ren_path[4096];
char out_path[4096];
char *why;

char ib[1048576];
long iblen;

/* her words: names in wp (zero-terminated), cites in cp (zero-terminated) */
char wp[65536];
long wpn;
long w_name[512];
long w_len[512];
long w_cfirst[512];
long w_clast[512];
long w_found[512];
long nw;
char cpool[65536];
long cpn;
long c_off[8192];
long c_next[8192];
long nc;

long slen(char *s)
{
    long n;
    n = 0;
    while (s[n]) n++;
    return n;
}

long meq(char *a, long an, char *b, long bn)
{
    long i;
    if (an != bn) return 0;
    i = 0;
    while (i < an) { if (a[i] != b[i]) return 0; i++; }
    return 1;
}

long is_word(char *s, long n)
{
    long i;
    if (n < 2) return 0;
    if (s[0] < 97 || s[0] > 122 || s[n - 1] < 97 || s[n - 1] > 122) return 0;
    i = 0;
    while (i < n) {
        if (!((s[i] >= 97 && s[i] <= 122) || s[i] == 32)) return 0;
        i++;
    }
    return 1;
}

long add_cite(long w, char *a, long an)
{
    long i;
    long k;
    if (nc >= 8192 || cpn + an + 1 >= 65536) { why = "too many citations"; return -1; }
    i = nc; nc++;
    c_off[i] = cpn;
    k = 0;
    while (k < an) { cpool[cpn] = a[k]; cpn++; k++; }
    cpool[cpn] = 0; cpn++;
    c_next[i] = -1;
    if (w_cfirst[w] < 0) w_cfirst[w] = i; else c_next[w_clast[w]] = i;
    w_clast[w] = i;
    return 0;
}

/* one index line: address | class | name | sight | sound | fingerprint */
long take_line(char *s, long n)
{
    long f;
    long i;
    long st[6];
    long en[6];
    long w;
    long k;
    f = 0; i = 0; st[0] = 0;
    while (i + 2 < n && f < 5) {
        if (s[i] == 32 && s[i + 1] == 124 && s[i + 2] == 32) { en[f] = i; f++; st[f] = i + 3; i = i + 3; }
        else i++;
    }
    if (f < 5) { why = "an index line without six fields"; return -1; }
    en[5] = n;
    if (!is_word(s + st[2], en[2] - st[2])) return 0;
    w = 0;
    while (w < nw) {
        if (meq(wp + w_name[w], w_len[w], s + st[2], en[2] - st[2])) return add_cite(w, s + st[0], en[0] - st[0]);
        w++;
    }
    if (nw >= 512 || wpn + (en[2] - st[2]) + 1 >= 65536) { why = "too many words"; return -1; }
    w = nw; nw++;
    w_name[w] = wpn; w_len[w] = en[2] - st[2];
    k = 0;
    while (k < w_len[w]) { wp[wpn] = s[st[2] + k]; wpn++; k++; }
    wp[wpn] = 0; wpn++;
    w_cfirst[w] = -1; w_clast[w] = -1; w_found[w] = 0;
    return add_cite(w, s + st[0], en[0] - st[0]);
}

long read_index(void)
{
    long fd;
    long r;
    long a;
    long b;
    fd = sys_open(idx_path, 0, 0);
    if (fd < 0) { why = "cannot open the library index"; return -1; }
    iblen = 0;
    while (1) {
        if (iblen >= 1048576) { sys_close(fd); why = "the library index is over 1 MB"; return -1; }
        r = sys_read(fd, ib + iblen, 1048576 - iblen);
        if (r < 0) { sys_close(fd); why = "the library index cannot be read"; return -1; }
        if (r == 0) break;
        iblen = iblen + r;
    }
    sys_close(fd);
    a = 0;
    while (a < iblen) {
        b = a;
        while (b < iblen && ib[b] != 10) b++;
        if (b > a) { if (take_line(ib + a, b - a) < 0) return -1; }
        a = b + 1;
    }
    if (nw == 0) { why = "no school words in the index"; return -1; }
    return 0;
}

/* ---- the render: find which of her words have an end under /forms ---- */
char rb[65536];
long rpos;
long rlen;
long rfd;
long reof;

long rgetc(void)
{
    if (rpos >= rlen) {
        if (reof) return -1;
        rlen = sys_read(rfd, rb, 65536);
        rpos = 0;
        if (rlen <= 0) { reof = 1; rlen = 0; return -1; }
    }
    rpos++;
    return rb[rpos - 1] & 255;
}

long seq(char *a, char *b)
{
    while (*a && *a == *b) { a++; b++; }
    return *a == *b;
}

char nm[64];
char sp[4096];
long plen[512];
long depth;

/* the render has one item a line: <item name="X" ...>, <item name="X" .../> or </item>. Depth 1 is the root, depth 2
   names the branch (forms), and under forms each item is one key of a spelling until the item named end. plen[d] is
   the spelling's length after the item at depth d, or -1 when that item is not on a spelling. */
long scan_render(void)
{
    long c;
    long n;
    long self;
    long last;
    long prev;
    long d;
    long w;
    long k;
    long base;
    rfd = sys_open(ren_path, 0, 0);
    if (rfd < 0) { why = "cannot open the dictionary render"; return -1; }
    rpos = 0; rlen = 0; reof = 0; depth = 0;
    while (1) {
        c = rgetc();
        if (c < 0) break;
        if (c != 60) { while (c >= 0 && c != 10) c = rgetc(); continue; }
        c = rgetc();
        if (c == 47) {
            while (c >= 0 && c != 10) c = rgetc();
            if (depth <= 0) { why = "an end tag with nothing open"; sys_close(rfd); return -1; }
            depth--;
            continue;
        }
        if (c != 105) { while (c >= 0 && c != 10) c = rgetc(); continue; }
        while (c >= 0 && c != 34 && c != 10) c = rgetc();
        if (c != 34) { why = "an item line without a name"; sys_close(rfd); return -1; }
        n = 0;
        c = rgetc();
        while (c >= 0 && c != 34) { if (n < 63) { nm[n] = c; n++; } c = rgetc(); }
        nm[n] = 0;
        last = 0; prev = 0;
        c = rgetc();
        while (c >= 0 && c != 10) { prev = last; last = c; c = rgetc(); }
        self = (prev == 47 && last == 62);
        d = depth + 1;
        if (d >= 512) { why = "the render nests deeper than 511"; sys_close(rfd); return -1; }
        if (d == 1) plen[1] = -1;
        else if (d == 2) { if (seq(nm, "forms")) plen[2] = 0; else plen[2] = -1; }
        else if (plen[d - 1] < 0) plen[d] = -1;
        else if (seq(nm, "end")) {
            w = 0;
            while (w < nw) {
                if (meq(wp + w_name[w], w_len[w], sp, plen[d - 1])) w_found[w] = 1;
                w++;
            }
            plen[d] = -1;
        } else {
            base = plen[d - 1];
            if (base + n >= 4000) plen[d] = -1;
            else {
                k = 0;
                while (k < n) { sp[base + k] = nm[k]; k++; }
                plen[d] = base + n;
            }
        }
        if (!self) depth++;
    }
    sys_close(rfd);
    if (depth != 0) { why = "the render's items do not close"; return -1; }
    return 0;
}

/* ---- the writer ---- */
char ob[262144];
long ol;
long obad;

long oc(long c)
{
    if (ol >= 262143) { obad = 1; return -1; }
    ob[ol] = c; ol++;
    return 0;
}

long os(char *s)
{
    while (*s) { oc(*s & 255); s++; }
    return 0;
}

long onum(long v)
{
    char t[24];
    long n;
    n = 0;
    if (v == 0) return oc(48);
    while (v > 0) { t[n] = 48 + v % 10; v = v / 10; n++; }
    while (n > 0) { n--; oc(t[n]); }
    return 0;
}

long oindent(long d)
{
    long i;
    i = 0;
    while (i < d) { oc(32); oc(32); i++; }
    return 0;
}

/* the key path of one character: /keys/<seven bits> */
long okey(long c)
{
    long b;
    os("/keys");
    b = 64;
    while (b > 0) { oc(47); if (c & b) oc(49); else oc(48); b = b / 2; }
    return 0;
}

long ospell(char *s, long n)
{
    long i;
    i = 0;
    while (i < n) { oc(47); oc(s[i] & 255); i++; }
    return 0;
}

/* her words as a tree: write the children of the prefix s[0..n) at indent d */
long out_level(long pre_w, long n, long d)
{
    long w;
    long v;
    long c;
    long best;
    long done_c;
    long i;
    long k;
    long exact;
    char *s;
    /* the word that ends exactly here */
    exact = -1;
    w = 0;
    while (w < nw) {
        if (w_len[w] == n && (pre_w < 0 || meq(wp + w_name[w], n, wp + w_name[pre_w], n))) exact = w;
        w++;
    }
    if (exact >= 0 && n > 0) {
        s = wp + w_name[exact];
        oindent(d); os("<item name=\"end\">\n");
        oindent(d + 1); os("<item name=\"dictionary\" ");
        if (w_found[exact]) { os("ref=\"/forms"); ospell(s, n); os("/end\"/>\n"); }
        else os("value=\"not in the dictionary\"/>\n");
        oindent(d + 1); os("<item name=\"order\" value=\""); onum(exact + 1); os("\"/>\n");
        oindent(d + 1); os("<item name=\"taught\">\n");
        i = 0;
        k = w_cfirst[exact];
        while (k >= 0) { i++; oindent(d + 2); os("<item name=\""); onum(i); os("\" value=\""); os(cpool + c_off[k]); os("\"/>\n"); k = c_next[k]; }
        oindent(d + 1); os("</item>\n");
        oindent(d); os("</item>\n");
    }
    /* the next keys, smallest first, each once */
    done_c = -1;
    while (1) {
        best = 1000;
        v = -1;
        w = 0;
        while (w < nw) {
            if (w_len[w] > n && (pre_w < 0 || meq(wp + w_name[w], n, wp + w_name[pre_w], n))) {
                c = wp[w_name[w] + n] & 255;
                if (c > done_c && c < best) { best = c; v = w; }
            }
            w++;
        }
        if (v < 0) break;
        oindent(d); os("<item name=\""); oc(best); os("\" ref=\""); okey(best); os("\">\n");
        out_level(v, n + 1, d + 1);
        oindent(d); os("</item>\n");
        done_c = best;
    }
    return 0;
}

long say_num(long v)
{
    char t[24];
    long n;
    n = 0;
    if (v == 0) { t[0] = 48; n = 1; }
    while (v > 0) { t[n] = 48 + v % 10; v = v / 10; n++; }
    while (n > 0) { n--; sys_write(1, t + n, 1); }
    return 0;
}

long refuse(void)
{
    sys_write(2, "refused: ", 9); sys_write(2, why, slen(why)); sys_write(2, "\n", 1);
    return 1;
}

long main(void)
{
    struct kct_obj o;
    long fd;
    long w;
    long off;
    long r;
    long found;
    if (kct_argc() != 4) return 2;
    o.base = idx_path; o.cap = 4096;
    if (kct_arg(1, &o) <= 0 || idx_path[0] != 47) return 2;
    o.base = ren_path; o.cap = 4096;
    if (kct_arg(2, &o) <= 0 || ren_path[0] != 47) return 2;
    o.base = out_path; o.cap = 4096;
    if (kct_arg(3, &o) <= 0 || out_path[0] != 47) return 2;
    why = "";
    if (read_index() < 0) return refuse();
    if (scan_render() < 0) return refuse();
    ol = 0; obad = 0;
    os("<?xml version=\"1.0\" encoding=\"us-ascii\"?>\n");
    os("<!-- HER WORD LIST, level 3, made by kct_herwords (our compiler) from the school library's index and the big\n");
    os("     dictionary (log 1002: school words only for now, in teaching order). Each word is spelled key by key - every\n");
    os("     step a ref to its key in the key tree, /keys/<seven bits> - and its end points at the dictionary entry\n");
    os("     (/forms/.../end), with its teaching order and the lessons that teach it (citations). Nothing copied: it points.\n");
    os("     A word, once here, is never taken away. -->\n");
    os("<item name=\"eden\">\n");
    os("  <item name=\"words\">\n");
    out_level(-1, 0, 2);
    os("  </item>\n");
    os("  <item name=\"in_order\">\n");
    w = 0;
    while (w < nw) {
        os("    <item name=\""); onum(w + 1); os("\" ref=\"/words"); ospell(wp + w_name[w], w_len[w]); os("/end\"/>\n");
        w++;
    }
    os("  </item>\n");
    os("</item>\n");
    if (obad) { why = "the list is over 256 KB"; return refuse(); }
    fd = sys_open(out_path, 193, 420);
    if (fd < 0) { why = "the out file exists or cannot be made"; return refuse(); }
    off = 0;
    while (off < ol) {
        r = sys_write(fd, ob + off, ol - off);
        if (r <= 0) { sys_close(fd); why = "a write failed"; return refuse(); }
        off = off + r;
    }
    sys_close(fd);
    found = 0;
    w = 0;
    while (w < nw) { if (w_found[w]) found++; w++; }
    sys_write(1, "words ", 6); say_num(nw);
    sys_write(1, " in_dictionary ", 15); say_num(found);
    sys_write(1, " citations ", 11); say_num(nc);
    sys_write(1, "\n", 1);
    return 0;
}
