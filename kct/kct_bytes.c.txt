/* NOTE 101 - THE TUNNEL MAP v1.2 | KCT LIB | cartridge kct_bytes: the byte classifier (spec: kct/CARTRIDGE_kct_bytes.txt). A-21 subset, built by m2. Syscalls: read 0, write 1, exit 60. */

/*
 * Reads one file on stdin (streaming, 64 KiB fixed buffer), decodes UTF-8,
 * and prints HIT lines, then COUNT lines for every category, then SCANNED.
 * Categories: 0 CONTROL, 1 C1CONTROL, 2 BIDI, 3 ZERO_WIDTH, 4 TAG,
 * 5 VARSEL, 6 INVISIBLE, 7 BADUTF8, 8 TRAILWS, 9 NONASCII (count only).
 * Exit 0 scan complete; 3 read failed; 4 write failed.
 */

long sys_read(long fd, char *buf, long n);
long sys_write(long fd, char *buf, long n);
long sys_exit(long code);

long get_byte(void);
void out_flush(void);
void out_c(long c);
void out_s(char *s);
void out_dec(long v);
void out_hex(long v, long minw);
char *cat_name(long k);
void hit(long k, long ln, long off, long val, long iscp);
long cp_cat(long c);
void end_seq(void);
long main();

char inb[65536];
long inn;
long inp;
char outb[8192];
long outn;
char dig[32];
long counts[10];
long need;
long cp;
long minv;
long sline;
long soff;
long slead;

long get_byte(void) {
    long r;
    if (inp >= inn) {
        r = sys_read(0, inb, 65536);
        if (r < 0) { out_flush(); sys_exit(3); }
        if (r == 0) { return -1; }
        inn = r;
        inp = 0;
    }
    inp++;
    return inb[inp - 1];
}

void out_flush(void) {
    long p;
    long r;
    p = 0;
    while (p < outn) {
        r = sys_write(1, outb + p, outn - p);
        if (r <= 0) { sys_exit(4); }
        p = p + r;
    }
    outn = 0;
}

void out_c(long c) {
    if (outn >= 8192) { out_flush(); }
    outb[outn] = c;
    outn++;
}

void out_s(char *s) {
    long i;
    i = 0;
    while (s[i] != 0) { out_c(s[i]); i++; }
}

void out_dec(long v) {
    long n;
    n = 0;
    if (v == 0) { out_c('0'); return; }
    while (v > 0) { dig[n] = '0' + v % 10; v = v / 10; n++; }
    while (n > 0) { n--; out_c(dig[n]); }
}

void out_hex(long v, long minw) {
    long n;
    long d;
    n = 0;
    while (v > 0 || n < minw) {
        d = v % 16;
        if (d < 10) { dig[n] = '0' + d; } else { dig[n] = 'A' + d - 10; }
        v = v / 16;
        n++;
    }
    while (n > 0) { n--; out_c(dig[n]); }
}

char *cat_name(long k) {
    if (k == 0) { return "CONTROL"; }
    if (k == 1) { return "C1CONTROL"; }
    if (k == 2) { return "BIDI"; }
    if (k == 3) { return "ZERO_WIDTH"; }
    if (k == 4) { return "TAG"; }
    if (k == 5) { return "VARSEL"; }
    if (k == 6) { return "INVISIBLE"; }
    if (k == 7) { return "BADUTF8"; }
    if (k == 8) { return "TRAILWS"; }
    return "NONASCII";
}

void hit(long k, long ln, long off, long val, long iscp) {
    counts[k]++;
    out_s("HIT ");
    out_s(cat_name(k));
    out_c(' ');
    out_dec(ln);
    out_c(' ');
    out_dec(off);
    out_c(' ');
    if (iscp == 1) { out_s("U+"); out_hex(val, 4); } else { out_s("0x"); out_hex(val, 2); }
    out_c(10);
}

long cp_cat(long c) {
    if (c >= 0x80 && c <= 0x9F) { return 1; }
    if (c == 0x061C || c == 0x200E || c == 0x200F) { return 2; }
    if (c >= 0x202A && c <= 0x202E) { return 2; }
    if (c >= 0x2066 && c <= 0x2069) { return 2; }
    if (c >= 0x200B && c <= 0x200D) { return 3; }
    if (c == 0x2060 || c == 0xFEFF) { return 3; }
    if (c >= 0xE0000 && c <= 0xE007F) { return 4; }
    if (c >= 0xFE00 && c <= 0xFE0F) { return 5; }
    if (c >= 0xE0100 && c <= 0xE01EF) { return 5; }
    if (c == 0xAD || c == 0x034F || c == 0x115F || c == 0x1160) { return 6; }
    if (c == 0x17B4 || c == 0x17B5 || c == 0x180E || c == 0x3164 || c == 0xFFA0) { return 6; }
    if (c >= 0x2061 && c <= 0x2064) { return 6; }
    if (c >= 0x206A && c <= 0x206F) { return 6; }
    if (c >= 0xFFF9 && c <= 0xFFFB) { return 6; }
    return -1;
}

void end_seq(void) {
    long k;
    if (cp < minv || (cp >= 0xD800 && cp <= 0xDFFF) || cp > 0x10FFFF) { hit(7, sline, soff, slead, 0); return; }
    k = cp_cat(cp);
    if (k >= 0) { hit(k, sline, soff, cp, 1); }
}

long main() {
    long c;
    long off;
    long cur;
    long lines;
    long lastc;
    long k;
    off = 0;
    lines = 0;
    lastc = -1;
    need = 0;
    while (1 == 1) {
        c = get_byte();
        if (c < 0) { break; }
        cur = off;
        off++;
        if (c >= 128) { counts[9]++; }
        if (need > 0) {
            if (c >= 128 && c < 192) {
                cp = cp * 64 + (c - 128);
                need--;
                if (need == 0) { end_seq(); }
                continue;
            }
            hit(7, sline, soff, slead, 0);
            need = 0;
        }
        if (c == 10) {
            if (lastc == 32 || lastc == 9) { hit(8, lines + 1, cur - 1, lastc, 0); }
            lines++;
            lastc = 10;
            continue;
        }
        lastc = c;
        if (c < 32 || c == 127) {
            if (c != 9 && c != 11 && c != 12 && c != 13) { hit(0, lines + 1, cur, c, 0); }
            continue;
        }
        if (c < 128) { continue; }
        if (c >= 0xC2 && c <= 0xDF) { need = 1; cp = c & 0x1F; minv = 0x80; }
        else if (c >= 0xE0 && c <= 0xEF) { need = 2; cp = c & 0x0F; minv = 0x800; }
        else if (c >= 0xF0 && c <= 0xF4) { need = 3; cp = c & 0x07; minv = 0x10000; }
        else { hit(7, lines + 1, cur, c, 0); continue; }
        sline = lines + 1;
        soff = cur;
        slead = c;
    }
    if (need > 0) { hit(7, sline, soff, slead, 0); }
    if (lastc == 32 || lastc == 9) { hit(8, lines + 1, off - 1, lastc, 0); }
    k = 0;
    while (k < 10) {
        out_s("COUNT ");
        out_s(cat_name(k));
        out_c(' ');
        out_dec(counts[k]);
        out_c(10);
        k++;
    }
    out_s("SCANNED ");
    out_dec(off);
    out_c(' ');
    out_dec(lines);
    out_c(10);
    out_flush();
    return 0;
}
