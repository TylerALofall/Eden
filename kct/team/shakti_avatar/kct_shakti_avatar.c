/* NOTE 101 - THE TUNNEL MAP v1.2 | CLAYFIELD | kct_shakti_avatar.c - SHAKTI'S AVATAR, the Architect's own pixels
   ("GODDESS ON THE BLACK PYTHON v2 TANNED", 96 x 96). Her pixel data is kct/lib/kct_shakti_pixels.h, GENERATED from his
   picture by kct_ppm_to_c - no pixel typed by hand. Writes, whole, by itself:
     SHAKTI_AVATAR_96.ppm        his picture, byte for byte
     SHAKTI_AVATAR_480.ppm       each pixel drawn 5 x 5 (his large copy)
     SHAKTI_AVATAR.cml.xml       her entity line for her plot, west on the wheel (AM-19)
     SHAKTI_AVATAR_SPOKEN.txt    words for a screen reader
   and prints a one-line receipt. Exit 0 OK; 2 the pixel data does not add up; 4 a write failed.
   Raw pixels only (AM-14), no library (AM-13), built by the frozen KCT chain only. */

long sys_write(long fd, char *b, long n);
long sys_open(char *p, long f, long m);
long sys_close(long fd);
long shk_dim(long w, long h);
long shk_pal(char *s);
long shk_run(char *s);

#include "kct_shakti_pixels.h"

long ww;
long hh;
char pal[200];
long npal;
char px[262144];
long npx;
char ob[1000000];
long olen;
long bad;

long letter(long c)
{
    if (c >= 'A' && c <= 'Z') {
        return c - 'A';
    }
    if (c >= 'a' && c <= 'z') {
        return c - 'a' + 26;
    }
    if (c >= '0' && c <= '9') {
        return c - '0' + 52;
    }
    bad = 1;
    return 0;
}

long hexv(long c)
{
    if (c >= '0' && c <= '9') {
        return c - '0';
    }
    if (c >= 'a' && c <= 'f') {
        return c - 'a' + 10;
    }
    bad = 1;
    return 0;
}

long shk_dim(long w, long h)
{
    ww = w;
    hh = h;
    return 0;
}

long shk_pal(char *s)
{
    long i;
    i = 0;
    while (s[i] != 0) {
        if (npal >= 62 || s[i + 1] == 0 || s[i + 2] == 0 || s[i + 3] == 0 || s[i + 4] == 0 || s[i + 5] == 0) {
            bad = 1;
            return 0;
        }
        pal[npal * 3] = hexv(s[i]) * 16 + hexv(s[i + 1]);
        pal[npal * 3 + 1] = hexv(s[i + 2]) * 16 + hexv(s[i + 3]);
        pal[npal * 3 + 2] = hexv(s[i + 4]) * 16 + hexv(s[i + 5]);
        npal = npal + 1;
        i = i + 6;
    }
    return 0;
}

long shk_run(char *s)
{
    long i;
    long ci;
    long n;
    long k;
    i = 0;
    while (s[i] != 0) {
        if (s[i + 1] == 0) {
            bad = 1;
            return 0;
        }
        ci = letter(s[i]);
        n = letter(s[i + 1]) + 1;
        if (ci >= npal) {
            bad = 1;
        }
        k = 0;
        while (k < n) {
            if (npx < 262144) {
                px[npx] = ci;
            }
            npx = npx + 1;
            k = k + 1;
        }
        i = i + 2;
    }
    return 0;
}

long putc1(long c)
{
    ob[olen] = c;
    olen = olen + 1;
    return 0;
}

long put(char *s)
{
    long i;
    i = 0;
    while (s[i] != 0) {
        putc1(s[i]);
        i = i + 1;
    }
    return 0;
}

long putnum(long v)
{
    char t[24];
    long n;
    n = 0;
    if (v == 0) {
        putc1('0');
        return 0;
    }
    while (v > 0) {
        t[n] = '0' + v % 10;
        v = v / 10;
        n = n + 1;
    }
    while (n > 0) {
        n = n - 1;
        putc1(t[n]);
    }
    return 0;
}

/* name="value" with a space before it */
long attr(char *name, char *value)
{
    putc1(' ');
    put(name);
    putc1('=');
    putc1(34);
    put(value);
    putc1(34);
    return 0;
}

long writefile(char *name)
{
    long fd;
    long sent;
    long r;
    fd = sys_open(name, 577, 420);
    if (fd < 0) {
        return -1;
    }
    sent = 0;
    while (sent < olen) {
        r = sys_write(fd, ob + sent, olen - sent);
        if (r <= 0) {
            sys_close(fd);
            return -1;
        }
        sent = sent + r;
    }
    if (sys_close(fd) < 0) {
        return -1;
    }
    return 0;
}

long ppm(long scale)
{
    long x;
    long y;
    long p;
    olen = 0;
    put("P6\n");
    putnum(ww * scale);
    putc1(' ');
    putnum(hh * scale);
    put("\n255\n");
    y = 0;
    while (y < hh * scale) {
        x = 0;
        while (x < ww * scale) {
            p = px[(y / scale) * ww + x / scale];
            putc1(pal[p * 3]);
            putc1(pal[p * 3 + 1]);
            putc1(pal[p * 3 + 2]);
            x = x + 1;
        }
        y = y + 1;
    }
    return 0;
}

int main()
{
    shk_data();
    if (bad != 0 || ww <= 0 || hh <= 0 || npx != ww * hh || ww * hh > 262144) {
        return 2;
    }
    ppm(1);
    if (writefile("SHAKTI_AVATAR_96.ppm") < 0) {
        return 4;
    }
    ppm(5);
    if (writefile("SHAKTI_AVATAR_480.ppm") < 0) {
        return 4;
    }
    olen = 0;
    put("<entity");
    attr("name", "char_shakti");
    attr("maker", "Shakti");
    attr("territory", "Shakti");
    attr("kind", "character");
    attr("layer", "CLAY");
    attr("locomotion", "ride");
    attr("shape_kind", "sprite");
    attr("sprite", "SHAKTI_AVATAR_96.ppm");
    attr("x", "46");
    attr("y", "70");
    attr("z", "0");
    attr("w", "12");
    attr("h", "8");
    attr("zh", "10");
    attr("color", "#d4af37");
    attr("script", "none");
    put(" />\n");
    if (writefile("SHAKTI_AVATAR.cml.xml") < 0) {
        return 4;
    }
    olen = 0;
    put("SHAKTI'S AVATAR - the Architect's drawing, GODDESS ON THE BLACK PYTHON v2 TANNED, ");
    putnum(ww);
    put(" by ");
    putnum(hh);
    put(" pixels, ");
    putnum(npal);
    put(" colours, redrawn byte for byte from his picture.\n");
    put("She rides a long black winged python across a huge blue-violet moon at night: a gold crown, tan skin, a red top, ");
    put("skirt band and boots, one arm forward on the reins. The python has dark red wings, gold horns, a yellow eye, a red ");
    put("forked tongue and a gold-tipped tail. A yellow lightning bolt strikes at the top left; white stars around.\n");
    put("Her place: Shakti's plot, west on the wheel, x 46 y 70 (AM-19). She rides the python; she does not kill it ");
    put("(Shakti's Order 2: refuse, never destroy).\n");
    put("(These words are Claude's, from looking at the picture; the pixels are the Architect's.)\n");
    if (writefile("SHAKTI_AVATAR_SPOKEN.txt") < 0) {
        return 4;
    }
    olen = 0;
    put("OK: shakti avatar ");
    putnum(ww);
    put(" x ");
    putnum(hh);
    put(" colours ");
    putnum(npal);
    put(" -> SHAKTI_AVATAR_96.ppm SHAKTI_AVATAR_480.ppm SHAKTI_AVATAR.cml.xml SHAKTI_AVATAR_SPOKEN.txt\n");
    sys_write(1, ob, olen);
    return 0;
}
