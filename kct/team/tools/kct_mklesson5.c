/* kct_mklesson5.c - Pure KCT C99 Lesson 5 builder & CLASS_LIST_PATCH_LESSON5.txt generator.
 *
 * Usage: kct_mklesson5 <abs PROPOSED_MATH_MEMBERS.txt> <abs svg_root> <abs out_l5_dir> <abs out_patch.txt>
 *   - Reads PROPOSED_MATH_MEMBERS.txt (layers 1..5, 3,206 members: 6 marks + 3,200 cards)
 *   - Writes CLASS_LIST_PATCH_LESSON5.txt (exact lines to replace "  LAYER 1  TO FILL" in CLASS_LIST_1.txt)
 *   - Parses each of the 3,200 SVGs (svg, rect, circle, text only) and writes 5.x.y.card recipes:
 *       dot @1.1.1 @3.1.1 <cx> <cy>   (for #f43f5e rose -> Lesson 3 red)
 *       dot @1.1.1 @3.2.2 <cx> <cy>   (for #22d3ee cyan -> Lesson 3 cyan)
 *       char @1.2.<d+1>               (for digits 0..9 -> Lesson 1 layer 2)
 *       char @5.1.<m>                 (for marks = + - * / ? -> Lesson 5 layer 1)
 *       char space                    (for space)
 *   - Writes ITEMS.xml (all 3,206 Lesson 5 items in ITEM_SHAPE_1.xml 6-tag shape).
 *
 * Zero float, zero heap, zero standard headers, 100% frozen KCT chain.
 */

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

char prop_path[4096];
char svg_root[4096];
char out_dir[4096];
char patch_path[4096];
char fpath[8192];

char propbuf[524288];
char svgbuf[65536];
char cardbuf[65536];
char patchbuf[524288];
long patchlen;
char xmlbuf[1048576];
long xmllen;

long app(char *dst, long at, long cap, char *s)
{
    long i;
    i = 0;
    while (s[i] && at < cap - 1) { dst[at] = s[i]; at++; i++; }
    dst[at] = 0;
    return at;
}

long appn(char *dst, long at, long cap, long v)
{
    char tmp[32];
    long n;
    if (v < 0) { if (at < cap - 1) { dst[at] = 45; at++; } v = -v; }
    if (v == 0) { if (at < cap - 1) { dst[at] = 48; at++; } dst[at] = 0; return at; }
    n = 0;
    while (v > 0 && n < 30) { tmp[n] = 48 + (v % 10); v = v / 10; n++; }
    while (n > 0 && at < cap - 1) { n--; dst[at] = tmp[n]; at++; }
    dst[at] = 0;
    return at;
}

long match(char *s, char *p)
{
    long i;
    i = 0;
    while (p[i]) { if (s[i] != p[i]) return 0; i++; }
    return 1;
}

long seq(char *a, char *b)
{
    long i;
    i = 0;
    while (a[i] && b[i] && a[i] == b[i]) i++;
    return a[i] == 0 && b[i] == 0;
}

long read_all(char *p, char *buf, long cap)
{
    long fd;
    long tot;
    long g;
    fd = sys_open(p, 0, 0);
    if (fd < 0) return -1;
    tot = 0;
    while (tot < cap - 1) {
        g = sys_read(fd, buf + tot, cap - 1 - tot);
        if (g < 0) { sys_close(fd); return -1; }
        if (g == 0) break;
        tot += g;
    }
    sys_close(fd);
    buf[tot] = 0;
    return tot;
}

long write_all(char *p, char *buf, long n)
{
    long fd;
    long off;
    long w;
    fd = sys_open(p, 577, 420);
    if (fd < 0) return -1;
    off = 0;
    while (off < n) {
        w = sys_write(fd, buf + off, n - off);
        if (w <= 0) { sys_close(fd); return -1; }
        off += w;
    }
    if (sys_close(fd) < 0) return -1;
    return 0;
}

long hex1(long c)
{
    if (c >= 48 && c <= 57) return c - 48;
    if (c >= 97 && c <= 102) return c - 87;
    if (c >= 65 && c <= 70) return c - 55;
    return -1;
}

long parse_hex6(char *s, long *rr, long *gg, long *bb)
{
    long a;
    long b;
    if (s[0] != 35) return -1;
    a = hex1(s[1]); b = hex1(s[2]); if (a < 0 || b < 0) return -1; *rr = a * 16 + b;
    a = hex1(s[3]); b = hex1(s[4]); if (a < 0 || b < 0) return -1; *gg = a * 16 + b;
    a = hex1(s[5]); b = hex1(s[6]); if (a < 0 || b < 0) return -1; *bb = a * 16 + b;
    return 0;
}

long find_attr(char *tag, long tlen, char *name, char *out, long cap)
{
    long i;
    long nlen;
    long o;
    nlen = 0;
    while (name[nlen]) nlen++;
    i = 0;
    while (i + nlen + 2 < tlen) {
        if (match(tag + i, name) && tag[i + nlen] == 61 && tag[i + nlen + 1] == 34) {
            if (i == 0 || tag[i - 1] == 32 || tag[i - 1] == 9 || tag[i - 1] == 10) {
                i = i + nlen + 2;
                o = 0;
                while (i < tlen && tag[i] != 34) {
                    if (o < cap - 1) { out[o] = tag[i]; o++; }
                    i++;
                }
                out[o] = 0;
                return o;
            }
        }
        i++;
    }
    return -1;
}

long pnum(char *s)
{
    long i;
    long v;
    i = 0;
    v = 0;
    while (s[i] >= 48 && s[i] <= 57) { v = v * 10 + (s[i] - 48); i++; }
    return v;
}

long svg_to_card(char *rel_svg, char *out_card_name)
{
    long n;
    long p;
    long end;
    long tlen;
    long clen;
    long w;
    long h;
    long br;
    long bg;
    long bb;
    long cr;
    long cg;
    long cb;
    long cx;
    long cy;
    long tx;
    long ty;
    long i;
    long at;
    long ch;
    char val[256];
    char txt[256];

    at = 0;
    at = app(fpath, at, 8192, svg_root);
    if (at > 0 && fpath[at - 1] != 47) at = app(fpath, at, 8192, "/");
    app(fpath, at, 8192, rel_svg);
    n = read_all(fpath, svgbuf, 65536);
    if (n <= 0) return -1;

    clen = app(cardbuf, 0, 65536, "CARD 1\n");
    p = 0;
    while (p < n) {
        while (p < n && svgbuf[p] != 60) p++;
        if (p >= n) break;
        end = p + 1;
        while (end < n && svgbuf[end] != 62) end++;
        if (end >= n) return -1;
        tlen = end - p;
        if (match(svgbuf + p, "<svg ")) {
            if (find_attr(svgbuf + p, tlen, "width", val, 256) < 0) return -1;
            w = pnum(val);
            if (find_attr(svgbuf + p, tlen, "height", val, 256) < 0) return -1;
            h = pnum(val);
            clen = app(cardbuf, clen, 65536, "size ");
            clen = appn(cardbuf, clen, 65536, w);
            clen = app(cardbuf, clen, 65536, " ");
            clen = appn(cardbuf, clen, 65536, h);
            clen = app(cardbuf, clen, 65536, "\n");
        } else if (match(svgbuf + p, "<rect ")) {
            if (find_attr(svgbuf + p, tlen, "fill", val, 256) < 0) return -1;
            if (parse_hex6(val, &br, &bg, &bb) < 0) return -1;
            clen = app(cardbuf, clen, 65536, "background ");
            clen = appn(cardbuf, clen, 65536, br);
            clen = app(cardbuf, clen, 65536, " ");
            clen = appn(cardbuf, clen, 65536, bg);
            clen = app(cardbuf, clen, 65536, " ");
            clen = appn(cardbuf, clen, 65536, bb);
            clen = app(cardbuf, clen, 65536, "\n");
        } else if (match(svgbuf + p, "<circle ")) {
            if (find_attr(svgbuf + p, tlen, "cx", val, 256) < 0) return -1;
            cx = pnum(val);
            if (find_attr(svgbuf + p, tlen, "cy", val, 256) < 0) return -1;
            cy = pnum(val);
            if (find_attr(svgbuf + p, tlen, "fill", val, 256) < 0) return -1;
            if (parse_hex6(val, &cr, &cg, &cb) < 0) return -1;
            clen = app(cardbuf, clen, 65536, "dot @1.1.1 ");
            if (cr == 244 && cg == 63 && cb == 94) clen = app(cardbuf, clen, 65536, "@3.1.1 ");
            else if (cr == 34 && cg == 211 && cb == 238) clen = app(cardbuf, clen, 65536, "@3.2.2 ");
            else return -1;
            clen = appn(cardbuf, clen, 65536, cx);
            clen = app(cardbuf, clen, 65536, " ");
            clen = appn(cardbuf, clen, 65536, cy);
            clen = app(cardbuf, clen, 65536, "\n");
        } else if (match(svgbuf + p, "<text ")) {
            if (find_attr(svgbuf + p, tlen, "x", val, 256) < 0) return -1;
            tx = pnum(val);
            if (find_attr(svgbuf + p, tlen, "y", val, 256) < 0) return -1;
            ty = pnum(val);
            clen = app(cardbuf, clen, 65536, "text ");
            clen = appn(cardbuf, clen, 65536, tx);
            clen = app(cardbuf, clen, 65536, " ");
            clen = appn(cardbuf, clen, 65536, ty);
            clen = app(cardbuf, clen, 65536, " middle\n");
            /* Read text content up to </text> */
            p = end + 1;
            i = 0;
            while (p < n && svgbuf[p] != 60) {
                if (i < 255) { txt[i] = svgbuf[p]; i++; }
                p++;
            }
            txt[i] = 0;
            i = 0;
            while (txt[i]) {
                ch = txt[i] & 255;
                if (ch == 32) {
                    clen = app(cardbuf, clen, 65536, "char space\n");
                } else if (ch >= 48 && ch <= 57) {
                    clen = app(cardbuf, clen, 65536, "char @1.2.");
                    clen = appn(cardbuf, clen, 65536, (ch - 48) + 1);
                    clen = app(cardbuf, clen, 65536, "\n");
                } else if (ch == 61) clen = app(cardbuf, clen, 65536, "char @5.1.1\n");
                else if (ch == 43) clen = app(cardbuf, clen, 65536, "char @5.1.2\n");
                else if (ch == 45) clen = app(cardbuf, clen, 65536, "char @5.1.3\n");
                else if (ch == 42) clen = app(cardbuf, clen, 65536, "char @5.1.4\n");
                else if (ch == 47) clen = app(cardbuf, clen, 65536, "char @5.1.5\n");
                else if (ch == 63) clen = app(cardbuf, clen, 65536, "char @5.1.6\n");
                else if (ch == 195 && (txt[i + 1] & 255) == 151) {
                    /* UTF-8 multiplication sign U+00D7 -> * @5.1.4 */
                    clen = app(cardbuf, clen, 65536, "char @5.1.4\n");
                    i++;
                } else if (ch == 195 && (txt[i + 1] & 255) == 183) {
                    /* UTF-8 division sign U+00F7 -> / @5.1.5 */
                    clen = app(cardbuf, clen, 65536, "char @5.1.5\n");
                    i++;
                } else if (ch == 226 && (txt[i + 1] & 255) == 136 && (txt[i + 2] & 255) == 146) {
                    /* UTF-8 minus sign U+2212 -> - @5.1.3 */
                    clen = app(cardbuf, clen, 65536, "char @5.1.3\n");
                    i += 2;
                } else return -1;
                i++;
            }
            continue;
        }
        p = end + 1;
    }

    at = 0;
    at = app(fpath, at, 8192, out_dir);
    if (at > 0 && fpath[at - 1] != 47) at = app(fpath, at, 8192, "/");
    app(fpath, at, 8192, out_card_name);
    return write_all(fpath, cardbuf, clen);
}

long split_pipe(char *line, long llen, long idx, char *dst, long cap)
{
    long p;
    long cur;
    long o;
    p = 0; cur = 0;
    while (p < llen && cur < idx) {
        if (p + 2 < llen && line[p] == 32 && line[p + 1] == 124 && line[p + 2] == 32) {
            cur++; p += 3;
        } else p++;
    }
    if (cur != idx) { dst[0] = 0; return 0; }
    o = 0;
    while (p < llen) {
        if (p + 2 < llen && line[p] == 32 && line[p + 1] == 124 && line[p + 2] == 32) break;
        if (o < cap - 1) { dst[o] = line[p]; o++; }
        p++;
    }
    dst[o] = 0;
    return o;
}

void xadd(char *s) { xmllen = app(xmlbuf, xmllen, 1048576, s); }

void padd(char *s) { patchlen = app(patchbuf, patchlen, 524288, s); }

long main(void)
{
    struct kct_obj o;
    long n;
    long p;
    long lend;
    long llen;
    long lyr;
    long per_line;
    long cards_done;
    long at;
    char addr[64];
    char mem[128];
    char rel[128];
    char cls[64];
    char sgt[64];
    char snd[64];

    if (kct_argc() != 5) return 2;
    o.base = prop_path; o.cap = 4096; if (kct_arg(1, &o) <= 0 || prop_path[0] != 47) return 2;
    o.base = svg_root; o.cap = 4096; if (kct_arg(2, &o) <= 0 || svg_root[0] != 47) return 2;
    o.base = out_dir; o.cap = 4096; if (kct_arg(3, &o) <= 0 || out_dir[0] != 47) return 2;
    o.base = patch_path; o.cap = 4096; if (kct_arg(4, &o) <= 0 || patch_path[0] != 47) return 2;

    n = read_all(prop_path, propbuf, 524288);
    if (n <= 0) return 1;

    patchlen = 0; patchbuf[0] = 0;
    xmllen = 0; xmlbuf[0] = 0;
    xadd("<items>\n");

    lyr = 0;
    per_line = 0;
    cards_done = 0;
    p = 0;
    while (p < n) {
        lend = p;
        while (lend < n && propbuf[lend] != 10) lend++;
        llen = lend - p;
        if (llen > 0 && propbuf[lend - 1] == 13) llen--;

        if (match(propbuf + p, "Layer 1 marks")) {
            lyr = 1;
            padd("  LAYER 1  marks       = + - * / ?\n");
        } else if (match(propbuf + p, "Layer 2 add")) {
            if (per_line > 0) padd("\n");
            lyr = 2; per_line = 0;
            padd("  LAYER 2  add        ");
        } else if (match(propbuf + p, "Layer 3 subtract")) {
            if (per_line > 0) padd("\n");
            lyr = 3; per_line = 0;
            padd("  LAYER 3  subtract   ");
        } else if (match(propbuf + p, "Layer 4 multiply")) {
            if (per_line > 0) padd("\n");
            lyr = 4; per_line = 0;
            padd("  LAYER 4  multiply   ");
        } else if (match(propbuf + p, "Layer 5 divide")) {
            if (per_line > 0) padd("\n");
            lyr = 5; per_line = 0;
            padd("  LAYER 5  divide     ");
        } else if (llen > 4 && propbuf[p] == 53 && propbuf[p + 1] == 46) {
            split_pipe(propbuf + p, llen, 0, addr, 64);
            split_pipe(propbuf + p, llen, 1, mem, 128);
            split_pipe(propbuf + p, llen, 2, rel, 128);

            if (lyr == 1) {
                app(cls, 0, 64, "5 math / 1 marks");
                app(sgt, app(sgt, 0, 64, addr), 64, ".ppm");
                app(snd, app(snd, 0, 64, addr), 64, ".wav");
                xadd("<item>\n<class>"); xadd(cls);
                xadd("</class>\n<name>"); xadd(mem);
                xadd("</name>\n<sound>"); xadd(snd);
                xadd("</sound>\n<sight>"); xadd(sgt);
                xadd("</sight>\n<context>l5</context>\n<description>mark</description>\n</item>\n");
            } else if (lyr >= 2 && lyr <= 5) {
                if (lyr == 2) app(cls, 0, 64, "5 math / 2 add");
                else if (lyr == 3) app(cls, 0, 64, "5 math / 3 subtract");
                else if (lyr == 4) app(cls, 0, 64, "5 math / 4 multiply");
                else app(cls, 0, 64, "5 math / 5 divide");

                if (per_line >= 6) {
                    padd("\n                       ");
                    per_line = 0;
                }
                padd(" \""); padd(mem); padd("\"");
                per_line++;

                app(sgt, app(sgt, 0, 64, addr), 64, ".card");
                if (svg_to_card(rel, sgt) < 0) return 1;
                cards_done++;

                xadd("<item>\n<class>"); xadd(cls);
                xadd("</class>\n<name>"); xadd(mem);
                xadd("</name>\n<sound>none</sound>\n<sight>"); xadd(sgt);
                xadd("</sight>\n<context>l5</context>\n<description>card</description>\n</item>\n");
            }
        }
        p = lend + 1;
    }
    if (per_line > 0) padd("\n");
    xadd("</items>\n");

    if (cards_done != 3200) return 1;
    if (write_all(patch_path, patchbuf, patchlen) < 0) return 1;
    at = 0;
    at = app(fpath, at, 8192, out_dir);
    if (at > 0 && fpath[at - 1] != 47) at = app(fpath, at, 8192, "/");
    app(fpath, at, 8192, "ITEMS.xml");
    if (write_all(fpath, xmlbuf, xmllen) < 0) return 1;
    return 0;
}
