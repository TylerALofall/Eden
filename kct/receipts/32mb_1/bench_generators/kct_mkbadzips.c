/* kct_mkbadzips.c - Pure KCT C99 generator of planted/damaged ZIPs for Gate 2 (Addendum 1 A-G).
 *
 * Usage: kct_mkbadzips <abs out_dir>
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
#include "kct_zip.h"
#include "kct_zip.c"

char outdir[4096];
char fpath[8192];
char zbuf[131072];
long zlen;

long app(char *dst, long at, long cap, char *s)
{
    long i;
    i = 0;
    while (s[i] && at < cap - 1) { dst[at] = s[i]; at++; i++; }
    dst[at] = 0;
    return at;
}

void put16(long p, long v)
{
    zbuf[p] = v & 255;
    zbuf[p + 1] = (v >> 8) & 255;
}

void put32(long p, long v)
{
    zbuf[p] = v & 255;
    zbuf[p + 1] = (v >> 8) & 255;
    zbuf[p + 2] = (v >> 16) & 255;
    zbuf[p + 3] = (v >> 24) & 255;
}

long save_zip(char *name, long len)
{
    long fd;
    long off;
    long w;
    long at;
    at = app(fpath, 0, 8192, outdir);
    if (at > 0 && fpath[at - 1] != 47) at = app(fpath, at, 8192, "/");
    app(fpath, at, 8192, name);
    fd = sys_open(fpath, 577, 420);
    if (fd < 0) return -1;
    off = 0;
    while (off < len) {
        w = sys_write(fd, zbuf + off, len - off);
        if (w <= 0) { sys_close(fd); return -1; }
        off += w;
    }
    sys_close(fd);
    return 0;
}

/* Build a minimal 1-entry ZIP in zbuf; returns total length.
 * Sets local_off=0, cd_off, eocd_off via pointers so callers can plant defects cleanly. */
long build_zip1(char *lname, long lnlen, char *cname, long cnlen,
                char *data, long csz, long usz, long mth, long flg, long crc,
                long add_ddesc, long *out_cd, long *out_eocd)
{
    long p;
    long i;
    long cd;
    long cdsz;

    p = 0;
    /* Local header (30 bytes) */
    put32(p, 67324752); /* 0x04034B50 */
    put16(p + 4, 20);
    put16(p + 6, flg);
    put16(p + 8, mth);
    put16(p + 10, 0);
    put16(p + 12, 0);
    if (add_ddesc) { put32(p + 14, 0); put32(p + 18, 0); put32(p + 22, 0); }
    else { put32(p + 14, crc); put32(p + 18, csz); put32(p + 22, usz); }
    put16(p + 26, lnlen);
    put16(p + 28, 0);
    p += 30;
    i = 0;
    while (i < lnlen) { zbuf[p++] = lname[i++]; }
    i = 0;
    while (i < csz) { zbuf[p++] = data[i++]; }
    if (add_ddesc) {
        put32(p, 134695760); /* 0x08074B50 */
        put32(p + 4, crc);
        put32(p + 8, csz);
        put32(p + 12, usz);
        p += 16;
    }
    cd = p;
    /* Central header (46 bytes) */
    put32(p, 33639248); /* 0x02014B50 */
    put16(p + 4, 20);
    put16(p + 6, 20);
    put16(p + 8, flg);
    put16(p + 10, mth);
    put16(p + 12, 0);
    put16(p + 14, 0);
    put32(p + 16, crc);
    put32(p + 20, csz);
    put32(p + 24, usz);
    put16(p + 28, cnlen);
    put16(p + 30, 0);
    put16(p + 32, 0);
    put16(p + 34, 0);
    put16(p + 36, 0);
    put32(p + 38, 0);
    put32(p + 42, 0);
    p += 46;
    i = 0;
    while (i < cnlen) { zbuf[p++] = cname[i++]; }
    cdsz = p - cd;

    *out_cd = cd;
    *out_eocd = p;
    /* EOCD (22 bytes) */
    put32(p, 101010256); /* 0x06054B50 */
    put16(p + 4, 0);
    put16(p + 6, 0);
    put16(p + 8, 1);
    put16(p + 10, 1);
    put32(p + 12, cdsz);
    put32(p + 16, cd);
    put16(p + 20, 0);
    p += 22;
    return p;
}

long main(void)
{
    struct kct_obj o;
    long cd;
    long eo;
    long len;
    long crc;
    long i;
    char *pay;
    char defl[16];
    char badctrl[8];
    char baddel[8];

    if (kct_argc() != 2) return 2;
    o.base = outdir; o.cap = 4096;
    if (kct_arg(1, &o) <= 0 || outdir[0] != 47) return 2;

    kz_tables_init();
    pay = "hello";
    crc = kz_crc32(pay, 5);

    /* Good baseline with bit-3 data descriptor */
    len = build_zip1("a.txt", 5, "a.txt", 5, pay, 5, 5, 0, 8, crc, 1, &cd, &eo);
    save_zip("good_ddesc.zip", len);

    /* A: EOCD buried past 22 + 65,535 bytes (70,000 trailing zeros) */
    len = build_zip1("a.txt", 5, "a.txt", 5, pay, 5, 5, 0, 0, crc, 0, &cd, &eo);
    i = 0;
    while (i < 70000) { zbuf[len++] = 0; i++; }
    save_zip("bad_A_no_eocd.zip", len);

    /* B: cd_off + cd_size > eocd_pos */
    len = build_zip1("a.txt", 5, "a.txt", 5, pay, 5, 5, 0, 0, crc, 0, &cd, &eo);
    put32(eo + 12, 999);
    save_zip("bad_B_cd_past_eocd.zip", len);

    /* C: entries * 46 > cd_size */
    len = build_zip1("a.txt", 5, "a.txt", 5, pay, 5, 5, 0, 0, crc, 0, &cd, &eo);
    put16(eo + 8, 5); put16(eo + 10, 5);
    save_zip("bad_C_entries46.zip", len);

    /* D1: local name != central name */
    len = build_zip1("b.txt", 5, "a.txt", 5, pay, 5, 5, 0, 0, crc, 0, &cd, &eo);
    save_zip("bad_D_local_name.zip", len);

    /* D2: local CRC != central CRC */
    len = build_zip1("a.txt", 5, "a.txt", 5, pay, 5, 5, 0, 0, crc, 0, &cd, &eo);
    put32(14, crc ^ 1);
    save_zip("bad_D_local_crc.zip", len);

    /* D3: bit-3 data descriptor CRC mismatch */
    len = build_zip1("a.txt", 5, "a.txt", 5, pay, 5, 5, 0, 8, crc, 1, &cd, &eo);
    put32(cd - 12, crc ^ 1);
    save_zip("bad_D_ddesc.zip", len);

    /* E1: deflate truncated (stored block header says 5 bytes, only 2 bytes given) */
    defl[0] = 1; defl[1] = 5; defl[2] = 0; defl[3] = 250; defl[4] = 255; defl[5] = 'h'; defl[6] = 'e';
    len = build_zip1("a.txt", 5, "a.txt", 5, defl, 7, 5, 8, 0, crc, 0, &cd, &eo);
    save_zip("bad_E_short.zip", len);

    /* E2: deflate valid stored block of "hello" (10 bytes) + 2 extra trailing garbage bytes */
    defl[0] = 1; defl[1] = 5; defl[2] = 0; defl[3] = 250; defl[4] = 255;
    defl[5] = 'h'; defl[6] = 'e'; defl[7] = 'l'; defl[8] = 'l'; defl[9] = 'o';
    defl[10] = 0; defl[11] = 0;
    len = build_zip1("a.txt", 5, "a.txt", 5, defl, 12, 5, 8, 0, crc, 0, &cd, &eo);
    save_zip("bad_E_trailing.zip", len);

    /* F1: ZIP64 marker (numEntries = 0xFFFF) */
    len = build_zip1("a.txt", 5, "a.txt", 5, pay, 5, 5, 0, 0, crc, 0, &cd, &eo);
    put16(eo + 8, 65535); put16(eo + 10, 65535);
    save_zip("bad_F_zip64.zip", len);

    /* F2: multi-disk (diskNumber = 1) */
    len = build_zip1("a.txt", 5, "a.txt", 5, pay, 5, 5, 0, 0, crc, 0, &cd, &eo);
    put16(eo + 4, 1);
    save_zip("bad_F_multidisk.zip", len);

    /* F3: encrypted flag bit 0 */
    len = build_zip1("a.txt", 5, "a.txt", 5, pay, 5, 5, 0, 1, crc, 0, &cd, &eo);
    save_zip("bad_F_encrypt.zip", len);

    /* G: unsafe names */
    len = build_zip1("/etc/a", 6, "/etc/a", 6, pay, 5, 5, 0, 0, crc, 0, &cd, &eo);
    save_zip("bad_G_abs.zip", len);
    len = build_zip1("a/../b", 6, "a/../b", 6, pay, 5, 5, 0, 0, crc, 0, &cd, &eo);
    save_zip("bad_G_dotdot.zip", len);
    len = build_zip1("C:foo", 5, "C:foo", 5, pay, 5, 5, 0, 0, crc, 0, &cd, &eo);
    save_zip("bad_G_drive.zip", len);
    badctrl[0] = 'a'; badctrl[1] = 1; badctrl[2] = 'b'; badctrl[3] = 0;
    len = build_zip1(badctrl, 3, badctrl, 3, pay, 5, 5, 0, 0, crc, 0, &cd, &eo);
    save_zip("bad_G_ctrl.zip", len);
    baddel[0] = 'a'; baddel[1] = 127; baddel[2] = 'b'; baddel[3] = 0;
    len = build_zip1(baddel, 3, baddel, 3, pay, 5, 5, 0, 0, crc, 0, &cd, &eo);
    save_zip("bad_G_del.zip", len);

    /* Damage: truncated archive & bad CRC */
    len = build_zip1("a.txt", 5, "a.txt", 5, pay, 5, 5, 0, 0, crc, 0, &cd, &eo);
    save_zip("bad_trunc.zip", len - 10);
    len = build_zip1("a.txt", 5, "a.txt", 5, pay, 5, 5, 0, 0, crc, 0, &cd, &eo);
    zbuf[35] = 'X';
    save_zip("bad_crc.zip", len);

    return 0;
}
