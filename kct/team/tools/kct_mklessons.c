/* kct_mklessons.c - Pure KCT C99 generator for Lessons 1, 2, 3, and 4 recipes and ITEMS.xml.
 *
 * Usage: kct_mklessons <abs out_root>
 *   Writes into <out_root>/lesson1/, lesson2/, lesson3/, lesson4/:
 *     - All 7-bit recipe files (.dot, .word, .level, .color, .shape)
 *     - ITEMS.xml for each lesson in ITEM_SHAPE_1.xml canonical 6-tag shape.
 *
 * Zero float, zero heap, zero standard headers, 100% frozen KCT chain.
 */

struct kct_obj {
    char *base;
    long cap;
};

long sys_open(char *path, long flags, long mode);
long sys_write(long fd, char *buf, long n);
long sys_close(long fd);

#include "kct_argc.c"
#include "kct_arg.c"

char out_root[4096];
char fpath[8192];
char xml[65536];
long xlen;
char rbuf[4096];
long rlen;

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
    if (v == 0) { if (at < cap - 1) { dst[at] = 48; at++; } dst[at] = 0; return at; }
    n = 0;
    while (v > 0 && n < 30) { tmp[n] = 48 + (v % 10); v = v / 10; n++; }
    while (n > 0 && at < cap - 1) { n--; dst[at] = tmp[n]; at++; }
    dst[at] = 0;
    return at;
}

long save_in(char *sub, char *name, char *buf, long n)
{
    long fd;
    long off;
    long w;
    long at;
    at = 0;
    at = app(fpath, at, 8192, out_root);
    if (at > 0 && fpath[at - 1] != 47) at = app(fpath, at, 8192, "/");
    at = app(fpath, at, 8192, sub);
    at = app(fpath, at, 8192, "/");
    app(fpath, at, 8192, name);
    fd = sys_open(fpath, 577, 420);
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

void xadd(char *s) { xlen = app(xml, xlen, 65536, s); }
void xaddn(long v) { xlen = appn(xml, xlen, 65536, v); }

void add_item(char *cls, char *nm, char *snd, char *sgt, char *ctx, char *dsc)
{
    xadd("<item>\n<class>");
    xadd(cls);
    xadd("</class>\n<name>");
    xadd(nm);
    xadd("</name>\n<sound>");
    xadd(snd);
    xadd("</sound>\n<sight>");
    xadd(sgt);
    xadd("</sight>\n<context>");
    xadd(ctx);
    xadd("</context>\n<description>");
    xadd(dsc);
    xadd("</description>\n</item>\n");
}

char *level_name(long k)
{
    if (k == 1) return "unit";
    if (k == 2) return "rod";
    if (k == 3) return "flat";
    if (k == 4) return "cube";
    if (k == 5) return "ten thousand";
    if (k == 6) return "hundred thousand";
    if (k == 7) return "million";
    if (k == 8) return "ten million";
    if (k == 9) return "hundred million";
    return "billion";
}

char *level_file(long k)
{
    if (k == 1) return "1.4.1.level";
    if (k == 2) return "1.4.2.level";
    if (k == 3) return "1.4.3.level";
    if (k == 4) return "1.4.4.level";
    if (k == 5) return "1.4.5.level";
    if (k == 6) return "1.4.6.level";
    if (k == 7) return "1.4.7.level";
    if (k == 8) return "1.4.8.level";
    if (k == 9) return "1.4.9.level";
    return "1.4.10.level";
}

char *level_snd(long k)
{
    if (k == 1) return "unit.wav";
    if (k == 2) return "rod.wav";
    if (k == 3) return "flat.wav";
    if (k == 4) return "cube.wav";
    if (k == 5) return "ten_thousand.wav";
    if (k == 6) return "hundred_thousand.wav";
    if (k == 7) return "million.wav";
    if (k == 8) return "ten_million.wav";
    if (k == 9) return "hundred_million.wav";
    return "billion.wav";
}

char *num_word(long k)
{
    if (k == 0) return "zero";
    if (k == 1) return "one";
    if (k == 2) return "two";
    if (k == 3) return "three";
    if (k == 4) return "four";
    if (k == 5) return "five";
    if (k == 6) return "six";
    if (k == 7) return "seven";
    if (k == 8) return "eight";
    if (k == 9) return "nine";
    return "ten";
}

char *color_name(long k)
{
    if (k == 1) return "red";
    if (k == 2) return "green";
    if (k == 3) return "blue";
    if (k == 4) return "yellow";
    if (k == 5) return "cyan";
    if (k == 6) return "magenta";
    if (k == 7) return "white";
    return "black";
}

char *color_wav(long k)
{
    if (k == 1) return "red.wav";
    if (k == 2) return "green.wav";
    if (k == 3) return "blue.wav";
    if (k == 4) return "yellow.wav";
    if (k == 5) return "cyan.wav";
    if (k == 6) return "magenta.wav";
    if (k == 7) return "white.wav";
    return "black.wav";
}

long make_lesson0(void)
{
    long k;
    char nm[32];
    char snd[32];
    char sgt[32];

    xlen = 0; xml[0] = 0;
    xadd("<items>\n");

    /* 0.1.1..0.1.10 zero..nine (S101..S110) */
    k = 0;
    while (k < 10) {
        app(snd, appn(snd, app(snd, 0, 32, "S"), 32, 101 + k), 32, ".wav");
        add_item("0 prenatal / 1 hearing", num_word(k), snd, "none",
                 "lesson 0 prenatal, layer 1 hearing",
                 "number voice recording stored once in lesson 0");
        k++;
    }

    /* 0.1.11 ten (S137) */
    add_item("0 prenatal / 1 hearing", "ten", "S137.wav", "none",
             "lesson 0 prenatal, layer 1 hearing",
             "ten voice recording stored once in lesson 0");

    /* 0.1.12..0.1.37 A..Z (S111..S136) */
    k = 0;
    while (k < 26) {
        nm[0] = 65 + k; nm[1] = 0;
        app(snd, appn(snd, app(snd, 0, 32, "S"), 32, 111 + k), 32, ".wav");
        add_item("0 prenatal / 1 hearing", nm, snd, "none",
                 "lesson 0 prenatal, layer 1 hearing",
                 "letter voice recording stored once in lesson 0");
        k++;
    }

    /* 0.1.38..0.1.45 color words (not yet recorded) */
    k = 1;
    while (k <= 8) {
        add_item("0 prenatal / 1 hearing", color_name(k), color_wav(k), "none",
                 "lesson 0 prenatal, layer 1 hearing",
                 "color word voice key awaiting recording");
        k++;
    }

    /* 0.2.1..0.2.8 color flashes */
    rlen = app(rbuf, 0, 4096, "COLOR 1\nlight 255 0 0\n");
    if (save_in("lesson0", "0.2.1.color", rbuf, rlen) < 0) return -1;
    add_item("0 prenatal / 2 colors", "red", "none", "0.2.1.color",
             "lesson 0 prenatal, layer 2 colors", "base color red light 255 0 0");

    rlen = app(rbuf, 0, 4096, "COLOR 1\nlight 0 255 0\n");
    if (save_in("lesson0", "0.2.2.color", rbuf, rlen) < 0) return -1;
    add_item("0 prenatal / 2 colors", "green", "none", "0.2.2.color",
             "lesson 0 prenatal, layer 2 colors", "base color green light 0 255 0");

    rlen = app(rbuf, 0, 4096, "COLOR 1\nlight 0 0 255\n");
    if (save_in("lesson0", "0.2.3.color", rbuf, rlen) < 0) return -1;
    add_item("0 prenatal / 2 colors", "blue", "none", "0.2.3.color",
             "lesson 0 prenatal, layer 2 colors", "base color blue light 0 0 255");

    rlen = app(rbuf, 0, 4096, "COLOR 1\nmix @0.2.1 @0.2.2\n");
    if (save_in("lesson0", "0.2.4.color", rbuf, rlen) < 0) return -1;
    add_item("0 prenatal / 2 colors", "yellow", "none", "0.2.4.color",
             "lesson 0 prenatal, layer 2 colors", "mixed color yellow from red and green");

    rlen = app(rbuf, 0, 4096, "COLOR 1\nmix @0.2.2 @0.2.3\n");
    if (save_in("lesson0", "0.2.5.color", rbuf, rlen) < 0) return -1;
    add_item("0 prenatal / 2 colors", "cyan", "none", "0.2.5.color",
             "lesson 0 prenatal, layer 2 colors", "mixed color cyan from green and blue");

    rlen = app(rbuf, 0, 4096, "COLOR 1\nmix @0.2.1 @0.2.3\n");
    if (save_in("lesson0", "0.2.6.color", rbuf, rlen) < 0) return -1;
    add_item("0 prenatal / 2 colors", "magenta", "none", "0.2.6.color",
             "lesson 0 prenatal, layer 2 colors", "mixed color magenta from red and blue");

    rlen = app(rbuf, 0, 4096, "COLOR 1\nmix @0.2.1 @0.2.2 @0.2.3\n");
    if (save_in("lesson0", "0.2.7.color", rbuf, rlen) < 0) return -1;
    add_item("0 prenatal / 2 colors", "white", "none", "0.2.7.color",
             "lesson 0 prenatal, layer 2 colors", "mixed color white from all three base lights");

    rlen = app(rbuf, 0, 4096, "COLOR 1\nlight 0 0 0\n");
    if (save_in("lesson0", "0.2.8.color", rbuf, rlen) < 0) return -1;
    add_item("0 prenatal / 2 colors", "black", "none", "0.2.8.color",
             "lesson 0 prenatal, layer 2 colors", "color black with no light 0 0 0");

    /* 0.3.1..0.3.8 mix: voice + flash pointers only */
    k = 1;
    while (k <= 8) {
        appn(snd, app(snd, 0, 32, "@0.1."), 32, 37 + k);
        appn(sgt, app(sgt, 0, 32, "@0.2."), 32, k);
        add_item("0 prenatal / 3 mix", color_name(k), snd, sgt,
                 "lesson 0 prenatal, layer 3 mix",
                 "color word voice paired with color flash");
        k++;
    }

    xadd("</items>\n");
    return save_in("lesson0", "ITEMS.xml", xml, xlen);
}

long make_lesson1(void)
{
    long k;
    char nm[32];
    char snd[32];
    char sgt[32];
    char *ax;

    xlen = 0; xml[0] = 0;
    xadd("<items>\n");

    /* 1.1.1 dot */
    rlen = app(rbuf, 0, 4096, "DOT 1\nradius 8\n");
    if (save_in("lesson1", "1.1.1.dot", rbuf, rlen) < 0) return -1;
    add_item("1 counting / 1 dots", "dot", "none", "1.1.1.dot",
             "lesson 1 counting, layer 1 dots",
             "a dot of radius 8, drawn off on on");

    /* 1.2.1..1.2.10 digits 0..9 */
    k = 0;
    while (k < 10) {
        nm[0] = 48 + k; nm[1] = 0;
        appn(snd, app(snd, 0, 32, "@0.1."), 32, k + 1);
        app(sgt, appn(sgt, app(sgt, 0, 32, "1.2."), 32, k + 1), 32, ".ppm");
        add_item("1 counting / 2 digits", nm, snd, sgt,
                 "lesson 1 counting, layer 2 digits",
                 "digit glyph from DejaVu Sans with voice recording");
        k++;
    }

    /* 1.3.1 ten */
    rlen = app(rbuf, 0, 4096, "WORD 1\nchar @1.2.2\nchar @1.2.1\n");
    if (save_in("lesson1", "1.3.1.word", rbuf, rlen) < 0) return -1;
    add_item("1 counting / 3 ten", "ten", "@0.1.11", "1.3.1.word",
             "lesson 1 counting, layer 3 ten",
             "ten written by pointers to digits 1 and 0");

    /* 1.4.1..1.4.10 levels */
    k = 1;
    while (k <= 10) {
        rlen = 0; rbuf[0] = 0;
        if (k == 1) {
            rlen = app(rbuf, 0, 4096, "LEVEL 1\nunit\n");
        } else {
            if ((k - 2) % 3 == 0) ax = "x";
            else if ((k - 2) % 3 == 1) ax = "y";
            else ax = "z";
            rlen = app(rbuf, rlen, 4096, "LEVEL 1\nrepeat 10 @1.4.");
            rlen = appn(rbuf, rlen, 4096, k - 1);
            rlen = app(rbuf, rlen, 4096, " along ");
            rlen = app(rbuf, rlen, 4096, ax);
            rlen = app(rbuf, rlen, 4096, "\n");
        }
        if (save_in("lesson1", level_file(k), rbuf, rlen) < 0) return -1;
        add_item("1 counting / 4 levels", level_name(k), level_snd(k), level_file(k),
                 "lesson 1 counting, layer 4 levels",
                 "counting level per EDEN_COUNT_AND_MEASURE_1");
        k++;
    }

    xadd("</items>\n");
    return save_in("lesson1", "ITEMS.xml", xml, xlen);
}

long make_lesson2(void)
{
    long k;
    long j;
    char nm[32];
    char snd[32];
    char sgt[32];
    char *w;
    long ch;

    xlen = 0; xml[0] = 0;
    xadd("<items>\n");

    /* 2.1.1..2.1.26 capitals A..Z */
    k = 0;
    while (k < 26) {
        nm[0] = 65 + k; nm[1] = 0;
        appn(snd, app(snd, 0, 32, "@0.1."), 32, 12 + k);
        app(sgt, appn(sgt, app(sgt, 0, 32, "2.1."), 32, k + 1), 32, ".ppm");
        add_item("2 abc / 1 capitals", nm, snd, sgt,
                 "lesson 2 abc, layer 1 capitals",
                 "capital letter glyph with voice recording");
        k++;
    }

    /* 2.2.1..2.2.26 small a..z */
    k = 0;
    while (k < 26) {
        nm[0] = 97 + k; nm[1] = 0;
        appn(snd, app(snd, 0, 32, "@0.1."), 32, 12 + k);
        app(sgt, appn(sgt, app(sgt, 0, 32, "2.2."), 32, k + 1), 32, ".ppm");
        add_item("2 abc / 2 small", nm, snd, sgt,
                 "lesson 2 abc, layer 2 small",
                 "small letter glyph pointing to capital voice");
        k++;
    }

    /* 2.3.1..2.3.11 number words zero..ten */
    k = 0;
    while (k <= 10) {
        w = num_word(k);
        rlen = app(rbuf, 0, 4096, "WORD 1\n");
        j = 0;
        while (w[j]) {
            ch = (w[j] & 255) - 96;
            rlen = app(rbuf, rlen, 4096, "char @2.2.");
            rlen = appn(rbuf, rlen, 4096, ch);
            rlen = app(rbuf, rlen, 4096, "\n");
            j++;
        }
        app(sgt, appn(sgt, app(sgt, 0, 32, "2.3."), 32, k + 1), 32, ".word");
        if (save_in("lesson2", sgt, rbuf, rlen) < 0) return -1;
        appn(snd, app(snd, 0, 32, "@0.1."), 32, k + 1);
        add_item("2 abc / 3 number words", w, snd, sgt,
                 "lesson 2 abc, layer 3 number words",
                 "number word pointing back to small letters and lesson 1 voice");
        k++;
    }

    xadd("</items>\n");
    return save_in("lesson2", "ITEMS.xml", xml, xlen);
}

long make_lesson3(void)
{
    long k;
    char snd[32];
    char sgt[32];

    xlen = 0; xml[0] = 0;
    xadd("<items>\n");

    k = 1;
    while (k <= 8) {
        rlen = app(rbuf, 0, 4096, "COLOR 1\nmix @0.2.");
        rlen = appn(rbuf, rlen, 4096, k);
        rlen = app(rbuf, rlen, 4096, "\n");
        if (k <= 3) {
            app(sgt, appn(sgt, app(sgt, 0, 32, "3.1."), 32, k), 32, ".color");
        } else {
            app(sgt, appn(sgt, app(sgt, 0, 32, "3.2."), 32, k - 3), 32, ".color");
        }
        if (save_in("lesson3", sgt, rbuf, rlen) < 0) return -1;
        appn(snd, app(snd, 0, 32, "@0.1."), 32, 37 + k);
        if (k <= 3) {
            add_item("3 colors / 1 base", color_name(k), snd, sgt,
                     "lesson 3 colors, layer 1 base",
                     "color pointing back to lesson 0 key");
        } else {
            add_item("3 colors / 2 mixed", color_name(k), snd, sgt,
                     "lesson 3 colors, layer 2 mixed",
                     "color pointing back to lesson 0 key");
        }
        k++;
    }

    xadd("</items>\n");
    return save_in("lesson3", "ITEMS.xml", xml, xlen);
}

long make_lesson4(void)
{
    xlen = 0; xml[0] = 0;
    xadd("<items>\n");

    rlen = app(rbuf, 0, 4096, "SHAPE 1\nsides 3\n");
    if (save_in("lesson4", "4.1.1.shape", rbuf, rlen) < 0) return -1;
    add_item("4 shapes / 1 flat", "triangle", "triangle.wav", "4.1.1.shape",
             "lesson 4 shapes, layer 1 flat", "regular 3-sided polygon, no color stored");

    rlen = app(rbuf, 0, 4096, "SHAPE 1\nsides 4\n");
    if (save_in("lesson4", "4.1.2.shape", rbuf, rlen) < 0) return -1;
    add_item("4 shapes / 1 flat", "square", "square.wav", "4.1.2.shape",
             "lesson 4 shapes, layer 1 flat", "regular 4-sided polygon, no color stored");

    rlen = app(rbuf, 0, 4096, "SHAPE 1\nsides 5\n");
    if (save_in("lesson4", "4.1.3.shape", rbuf, rlen) < 0) return -1;
    add_item("4 shapes / 1 flat", "pentagon", "pentagon.wav", "4.1.3.shape",
             "lesson 4 shapes, layer 1 flat", "regular 5-sided polygon, no color stored");

    rlen = app(rbuf, 0, 4096, "SHAPE 1\nsides 6\n");
    if (save_in("lesson4", "4.1.4.shape", rbuf, rlen) < 0) return -1;
    add_item("4 shapes / 1 flat", "hexagon", "hexagon.wav", "4.1.4.shape",
             "lesson 4 shapes, layer 1 flat", "regular 6-sided polygon, no color stored");

    xadd("</items>\n");
    return save_in("lesson4", "ITEMS.xml", xml, xlen);
}

long main(void)
{
    struct kct_obj o;
    if (kct_argc() != 2) return 2;
    o.base = out_root; o.cap = 4096;
    if (kct_arg(1, &o) <= 0 || out_root[0] != 47) return 2;
    if (make_lesson0() < 0) return 1;
    if (make_lesson1() < 0) return 1;
    if (make_lesson2() < 0) return 1;
    if (make_lesson3() < 0) return 1;
    if (make_lesson4() < 0) return 1;
    return 0;
}
