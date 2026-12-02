/* kct_b12_fix.c - pure KCT fixture & tamper generator for Brick 1 and Brick 2 proofs.
 * Usage:
 *   kct_b12_fix write_b1 <dir>         (writes all Brick 1 draft & invalid fixtures)
 *   kct_b12_fix write_b2 <dir>         (writes all Brick 2 words fixtures & F8a long-value draft)
 *   kct_b12_fix flip1 <in> <out> <off> (copies <in> to <out> with byte at <off> XOR 1)
 */
struct kct_obj { char *base; long cap; };
long sys_open(char *path, long flags, long mode);
long sys_read(long fd, char *buf, long n);
long sys_write(long fd, char *buf, long n);
long sys_close(long fd);
#include "kct_argc.c"
#include "kct_arg.c"

char cmd[32];
char arg1[4096];
char arg2[4096];
char arg3[64];
char pbuf[4096];
char big[131072];

long slen(char *s) { long n; n = 0; while (s[n]) n++; return n; }
long streq(char *a, char *b) { long i; i = 0; while (a[i] && a[i] == b[i]) i++; return a[i] == b[i]; }
void cpb(char *d, char *s, long n) { long i; i = 0; while (i < n) { d[i] = s[i]; i++; } }
long parse_l(char *s) {
    long i; long v; v = 0; i = 0;
    if (s[0] == 0) return -1;
    while (s[i]) { if (s[i] < 48 || s[i] > 57) return -1; v = v * 10 + (s[i] - 48); i++; }
    return v;
}
void wall(long fd, char *p, long n) {
    long k; while (n > 0) { k = sys_write(fd, p, n); if (k <= 0) return; p += k; n -= k; }
}
void wfile(char *dir, char *name, char *txt, long n) {
    long a; long b; long fd;
    a = slen(dir); b = slen(name);
    cpb(pbuf, dir, a); pbuf[a] = 47; cpb(pbuf + a + 1, name, b); pbuf[a + 1 + b] = 0;
    fd = sys_open(pbuf, 193, 420);
    if (fd >= 0) { wall(fd, txt, n); sys_close(fd); }
}
void wtext(char *dir, char *name, char *txt) { wfile(dir, name, txt, slen(txt)); }

int main(void) {
    struct kct_obj o; long argc; long fd; long off; long n; long k; long i;
    argc = kct_argc();
    if (argc < 3) return 2;
    o.base = cmd; o.cap = 32; if (kct_arg(1, &o) <= 0) return 2;
    o.base = arg1; o.cap = 4096; if (kct_arg(2, &o) <= 0) return 2;

    if (streq(cmd, "write_b1")) {
        wtext(arg1, "draft1.cml.xml", "<item name=\"capsule\">\n<item name=\"beat\" value=\"41\"/>\n<item name=\"in\" value=\"1 + 1 = ?\"/>\n<item name=\"note\" value=\"red &amp; blue &lt;ok&gt;\"/>\n</item>\n");
        wtext(arg1, "draft2.cml.xml", "<item name=\"capsule\">\n<item name=\"beat\" value=\"42\"/>\n<item name=\"in\" value=\"2 + 3 = 5\"/>\n<item name=\"ref_node\" ref=\"/school/lesson5\"/>\n</item>\n");
        wtext(arg1, "draft3.cml.xml", "<item name=\"capsule\">\n<item name=\"beat\" value=\"43\"/>\n<item name=\"nest\">\n<item name=\"a\" value=\"cat sat\"/>\n<item name=\"b\" value=\"dog ran\"/>\n</item>\n</item>\n");
        wtext(arg1, "draft_empty.cml.xml", "<item name=\"capsule\"/>\n");
        wtext(arg1, "bad_root.cml.xml", "<item name=\"notcapsule\">\n<item name=\"a\" value=\"1\"/>\n</item>\n");
        wtext(arg1, "bad_both.cml.xml", "<item name=\"capsule\">\n<item name=\"a\" value=\"1\" ref=\"/x\"/>\n</item>\n");
        wtext(arg1, "bad_dup.cml.xml", "<item name=\"capsule\">\n<item name=\"a\" value=\"1\"/>\n<item name=\"a\" value=\"2\"/>\n</item>\n");
        wtext(arg1, "bad_prev.cml.xml", "<item name=\"capsule\">\n<item name=\"prev\" value=\"none\"/>\n</item>\n");
        wtext(arg1, "bad_escape.cml.xml", "<item name=\"capsule\">\n<item name=\"a\" value=\"1 & 2\"/>\n</item>\n");
        wtext(arg1, "bad_unclosed.cml.xml", "<item name=\"capsule\">\n<item name=\"a\" value=\"1\"/>\n");
        return 0;
    }
    if (streq(cmd, "write_b2")) {
        wtext(arg1, "c1.cml.xml", "<item name=\"capsule\">\n<item name=\"beat\" value=\"1\"/>\n<item name=\"text\" value=\"red red red\"/>\n</item>\n");
        wtext(arg1, "c2.cml.xml", "<item name=\"capsule\">\n<item name=\"beat\" value=\"2\"/>\n<item name=\"a\" value=\"blue square\"/>\n<item name=\"b\" value=\"triangle\"/>\n</item>\n");
        wtext(arg1, "c3.cml.xml", "<item name=\"capsule\">\n<item name=\"beat\" value=\"3\"/>\n<item name=\"a\" value=\"green circle\"/>\n<item name=\"b\" value=\"reddish bluer\"/>\n</item>\n");
        wtext(arg1, "c4.cml.xml", "<item name=\"capsule\">\n<item name=\"beat\" value=\"4\"/>\n<item name=\"a\" value=\"plus &amp; red\"/>\n</item>\n");
        wtext(arg1, "c5.cml.xml", "<item name=\"capsule\">\n<item name=\"beat\" value=\"5\"/>\n<item name=\"a\" value=\"blue triangle\"/>\n</item>\n");
        wtext(arg1, "words_main.txt", "red\nblue\ntriangle\nsquare\nplus\nred\n");
        wtext(arg1, "words_empty.txt", "");
        wtext(arg1, "words_unseen.txt", "zebra\n");
        wtext(arg1, "words_amp.txt", "&\n");
        wtext(arg1, "words_bad_space.txt", "red blue\n");
        /* F8a: > 65535 byte value ("a... zebrafish more") */
        cpb(big, "<item name=\"capsule\">\n<item name=\"note\" value=\"", 47);
        i = 0; while (i < 65529) { big[47 + i] = 97; i++; }
        cpb(big + 47 + 65529, " zebrafish more\"/>\n</item>\n", 27);
        wfile(arg1, "f8a.cml.xml", big, 47 + 65529 + 27);
        return 0;
    }
    if (streq(cmd, "flip1")) {
        if (argc != 5) return 2;
        o.base = arg2; o.cap = 4096; if (kct_arg(3, &o) <= 0) return 2;
        o.base = arg3; o.cap = 64; if (kct_arg(4, &o) <= 0) return 2;
        off = parse_l(arg3); if (off < 0) return 2;
        fd = sys_open(arg1, 0, 0); if (fd < 0) return 1;
        n = 0;
        while (n < 131072) {
            k = sys_read(fd, big + n, 131072 - n);
            if (k <= 0) break;
            n += k;
        }
        sys_close(fd);
        if (off >= n) return 1;
        big[off] = big[off] ^ 1;
        fd = sys_open(arg2, 193, 420); if (fd < 0) return 1;
        wall(fd, big, n);
        sys_close(fd);
        return 0;
    }
    return 2;
}
