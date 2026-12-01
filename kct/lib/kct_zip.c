/* kct_zip.c - Pure KCT C99 zip reader library (Piece B of WO_SCHOOL_COLLECTOR_1).
 * Cut from kct/team/tools/kct_cshell_17.c (read_file, inflate_mem, zip).
 * ZERO heap, ZERO float, ZERO cast, 100% 7-bit ASCII.
 * Every internal symbol is prefixed with kz_ to avoid collisions.
 */
#include "kct_zip.h"

long kz_inited;
long kz_crct[256];
long kz_lbase[29];
long kz_lext[29];
long kz_dbase[30];
long kz_dext[30];
long kz_clord[19];

char *kz_isrc;
long kz_ipos;
long kz_iend;
long kz_bitbuf;
long kz_bitcnt;
char *kz_odst;
long kz_olen;
long kz_ocap;
long kz_ierr;
long kz_tcnt[48];
long kz_tsym[960];
long kz_lens[320];
long kz_offs[16];

long kz_tables_init(void)
{
    long n;
    long c;
    long k;
    if (kz_inited) return 0;
    n = 0;
    while (n < 256) {
        c = n;
        k = 0;
        while (k < 8) {
            if (c & 1) c = 0xedb88320 ^ (c >> 1);
            else c = c >> 1;
            k++;
        }
        kz_crct[n] = c;
        n++;
    }
    kz_lbase[0] = 3; kz_lbase[1] = 4; kz_lbase[2] = 5; kz_lbase[3] = 6; kz_lbase[4] = 7;
    kz_lbase[5] = 8; kz_lbase[6] = 9; kz_lbase[7] = 10; kz_lbase[8] = 11; kz_lbase[9] = 13;
    kz_lbase[10] = 15; kz_lbase[11] = 17; kz_lbase[12] = 19; kz_lbase[13] = 23; kz_lbase[14] = 27;
    kz_lbase[15] = 31; kz_lbase[16] = 35; kz_lbase[17] = 43; kz_lbase[18] = 51; kz_lbase[19] = 59;
    kz_lbase[20] = 67; kz_lbase[21] = 83; kz_lbase[22] = 99; kz_lbase[23] = 115; kz_lbase[24] = 131;
    kz_lbase[25] = 163; kz_lbase[26] = 195; kz_lbase[27] = 227; kz_lbase[28] = 258;
    kz_lext[0] = 0; kz_lext[1] = 0; kz_lext[2] = 0; kz_lext[3] = 0; kz_lext[4] = 0;
    kz_lext[5] = 0; kz_lext[6] = 0; kz_lext[7] = 0; kz_lext[8] = 1; kz_lext[9] = 1;
    kz_lext[10] = 1; kz_lext[11] = 1; kz_lext[12] = 2; kz_lext[13] = 2; kz_lext[14] = 2;
    kz_lext[15] = 2; kz_lext[16] = 3; kz_lext[17] = 3; kz_lext[18] = 3; kz_lext[19] = 3;
    kz_lext[20] = 4; kz_lext[21] = 4; kz_lext[22] = 4; kz_lext[23] = 4; kz_lext[24] = 5;
    kz_lext[25] = 5; kz_lext[26] = 5; kz_lext[27] = 5; kz_lext[28] = 0;
    kz_dbase[0] = 1; kz_dbase[1] = 2; kz_dbase[2] = 3; kz_dbase[3] = 4; kz_dbase[4] = 5;
    kz_dbase[5] = 7; kz_dbase[6] = 9; kz_dbase[7] = 13; kz_dbase[8] = 17; kz_dbase[9] = 25;
    kz_dbase[10] = 33; kz_dbase[11] = 49; kz_dbase[12] = 65; kz_dbase[13] = 97; kz_dbase[14] = 129;
    kz_dbase[15] = 193; kz_dbase[16] = 257; kz_dbase[17] = 385; kz_dbase[18] = 513; kz_dbase[19] = 769;
    kz_dbase[20] = 1025; kz_dbase[21] = 1537; kz_dbase[22] = 2049; kz_dbase[23] = 3073; kz_dbase[24] = 4097;
    kz_dbase[25] = 6145; kz_dbase[26] = 8193; kz_dbase[27] = 12289; kz_dbase[28] = 16385; kz_dbase[29] = 24577;
    kz_dext[0] = 0; kz_dext[1] = 0; kz_dext[2] = 0; kz_dext[3] = 0; kz_dext[4] = 1;
    kz_dext[5] = 1; kz_dext[6] = 2; kz_dext[7] = 2; kz_dext[8] = 3; kz_dext[9] = 3;
    kz_dext[10] = 4; kz_dext[11] = 4; kz_dext[12] = 5; kz_dext[13] = 5; kz_dext[14] = 6;
    kz_dext[15] = 6; kz_dext[16] = 7; kz_dext[17] = 7; kz_dext[18] = 8; kz_dext[19] = 8;
    kz_dext[20] = 9; kz_dext[21] = 9; kz_dext[22] = 10; kz_dext[23] = 10; kz_dext[24] = 11;
    kz_dext[25] = 11; kz_dext[26] = 12; kz_dext[27] = 12; kz_dext[28] = 13; kz_dext[29] = 13;
    kz_clord[0] = 16; kz_clord[1] = 17; kz_clord[2] = 18; kz_clord[3] = 0; kz_clord[4] = 8;
    kz_clord[5] = 7; kz_clord[6] = 9; kz_clord[7] = 6; kz_clord[8] = 10; kz_clord[9] = 5;
    kz_clord[10] = 11; kz_clord[11] = 4; kz_clord[12] = 12; kz_clord[13] = 3; kz_clord[14] = 13;
    kz_clord[15] = 2; kz_clord[16] = 14; kz_clord[17] = 1; kz_clord[18] = 15;
    kz_inited = 1;
    return 0;
}

long kz_crc32(char *b, long n)
{
    long c;
    long i;
    kz_tables_init();
    c = 0xffffffff;
    i = 0;
    while (i < n) {
        c = kz_crct[(c ^ b[i]) & 255] ^ (c >> 8);
        i++;
    }
    return c ^ 0xffffffff;
}

long kz_rd16(char *b, long p)
{
    return (b[p] & 255) | ((b[p + 1] & 255) << 8);
}

long kz_rd32(char *b, long p)
{
    return kz_rd16(b, p) | (kz_rd16(b, p + 2) << 16);
}

long kz_load(char *path, char *buf, long cap)
{
    long fd;
    long n;
    long r;
    if (path == 0 || buf == 0 || cap <= 0) return -1;
    fd = sys_open(path, 0, 0);
    if (fd < 0) return -1;
    n = 0;
    r = sys_read(fd, buf, cap);
    while (r > 0) {
        n += r;
        if (n >= cap) {
            sys_close(fd);
            return -1;
        }
        r = sys_read(fd, buf + n, cap - n);
    }
    sys_close(fd);
    if (r < 0) return -1;
    return n;
}

long kz_bits(long need)
{
    long v;
    while (kz_bitcnt < need) {
        if (kz_ipos >= kz_iend) {
            kz_ierr = 1;
            return 0;
        }
        kz_bitbuf = kz_bitbuf | ((kz_isrc[kz_ipos] & 255) << kz_bitcnt);
        kz_ipos++;
        kz_bitcnt += 8;
    }
    v = kz_bitbuf & ((1 << need) - 1);
    kz_bitbuf = kz_bitbuf >> need;
    kz_bitcnt -= need;
    return v;
}

long kz_construct(long t, long base, long n)
{
    long len;
    long sym;
    long left;
    long x;
    len = 0;
    while (len < 16) {
        kz_tcnt[t * 16 + len] = 0;
        len++;
    }
    sym = 0;
    while (sym < n) {
        x = t * 16 + kz_lens[base + sym];
        kz_tcnt[x] = kz_tcnt[x] + 1;
        sym++;
    }
    if (kz_tcnt[t * 16] == n) return 0;
    left = 1;
    len = 1;
    while (len < 16) {
        left = left << 1;
        left = left - kz_tcnt[t * 16 + len];
        if (left < 0) return left;
        len++;
    }
    kz_offs[1] = 0;
    len = 1;
    while (len < 15) {
        kz_offs[len + 1] = kz_offs[len] + kz_tcnt[t * 16 + len];
        len++;
    }
    sym = 0;
    while (sym < n) {
        x = kz_lens[base + sym];
        if (x != 0) {
            kz_tsym[t * 320 + kz_offs[x]] = sym;
            kz_offs[x] = kz_offs[x] + 1;
        }
        sym++;
    }
    return left;
}

long kz_decode(long t)
{
    long code;
    long first;
    long index;
    long len;
    long count;
    code = 0;
    first = 0;
    index = 0;
    len = 1;
    while (len <= 15) {
        code = code | kz_bits(1);
        if (kz_ierr) return -1;
        count = kz_tcnt[t * 16 + len];
        if (code - count < first) return kz_tsym[t * 320 + index + (code - first)];
        index = index + count;
        first = first + count;
        first = first << 1;
        code = code << 1;
        len++;
    }
    kz_ierr = 1;
    return -1;
}

long kz_codes(void)
{
    long sym;
    long len;
    long dist;
    long k;
    while (1) {
        sym = kz_decode(0);
        if (kz_ierr) return -1;
        if (sym < 256) {
            if (kz_olen >= kz_ocap) {
                kz_ierr = 1;
                return -1;
            }
            kz_odst[kz_olen] = sym;
            kz_olen++;
        } else if (sym == 256) {
            return 0;
        } else {
            sym = sym - 257;
            if (sym >= 29) {
                kz_ierr = 1;
                return -1;
            }
            len = kz_lbase[sym] + kz_bits(kz_lext[sym]);
            sym = kz_decode(1);
            if (kz_ierr || sym < 0 || sym >= 30) {
                kz_ierr = 1;
                return -1;
            }
            dist = kz_dbase[sym] + kz_bits(kz_dext[sym]);
            if (kz_ierr || dist > kz_olen || kz_olen + len > kz_ocap) {
                kz_ierr = 1;
                return -1;
            }
            k = 0;
            while (k < len) {
                kz_odst[kz_olen] = kz_odst[kz_olen - dist];
                kz_olen++;
                k++;
            }
        }
    }
    return 0;
}

long kz_fixed_block(void)
{
    long s;
    s = 0;
    while (s < 144) {
        kz_lens[s] = 8;
        s++;
    }
    while (s < 256) {
        kz_lens[s] = 9;
        s++;
    }
    while (s < 280) {
        kz_lens[s] = 7;
        s++;
    }
    while (s < 288) {
        kz_lens[s] = 8;
        s++;
    }
    kz_construct(0, 0, 288);
    s = 0;
    while (s < 30) {
        kz_lens[s] = 5;
        s++;
    }
    kz_construct(1, 0, 30);
    return kz_codes();
}

long kz_dynamic_block(void)
{
    long nlen;
    long ndist;
    long ncode;
    long idx;
    long sym;
    long len;
    long rep;
    long err;
    nlen = kz_bits(5) + 257;
    ndist = kz_bits(5) + 1;
    ncode = kz_bits(4) + 4;
    if (kz_ierr || nlen > 286 || ndist > 30) {
        kz_ierr = 1;
        return -1;
    }
    idx = 0;
    while (idx < ncode) {
        kz_lens[kz_clord[idx]] = kz_bits(3);
        idx++;
    }
    while (idx < 19) {
        kz_lens[kz_clord[idx]] = 0;
        idx++;
    }
    if (kz_ierr || kz_construct(2, 0, 19) != 0) {
        kz_ierr = 1;
        return -1;
    }
    idx = 0;
    while (idx < nlen + ndist) {
        sym = kz_decode(2);
        if (kz_ierr || sym < 0) {
            kz_ierr = 1;
            return -1;
        }
        if (sym < 16) {
            kz_lens[idx] = sym;
            idx++;
        } else {
            len = 0;
            if (sym == 16) {
                if (idx == 0) {
                    kz_ierr = 1;
                    return -1;
                }
                len = kz_lens[idx - 1];
                rep = 3 + kz_bits(2);
            } else if (sym == 17) {
                rep = 3 + kz_bits(3);
            } else {
                rep = 11 + kz_bits(7);
            }
            if (kz_ierr || idx + rep > nlen + ndist) {
                kz_ierr = 1;
                return -1;
            }
            while (rep > 0) {
                kz_lens[idx] = len;
                idx++;
                rep--;
            }
        }
    }
    if (kz_lens[256] == 0) {
        kz_ierr = 1;
        return -1;
    }
    err = kz_construct(0, 0, nlen);
    if (err < 0 || (err > 0 && nlen - kz_tcnt[0] != 1)) {
        kz_ierr = 1;
        return -1;
    }
    err = kz_construct(1, nlen, ndist);
    if (err < 0 || (err > 0 && ndist - kz_tcnt[16] != 1)) {
        kz_ierr = 1;
        return -1;
    }
    return kz_codes();
}

long kz_inflate_mem(char *src, long start, long end, char *dst, long cap)
{
    long last;
    long type;
    long n;
    long nn;
    long k;
    kz_tables_init();
    kz_isrc = src;
    kz_ipos = start;
    kz_iend = end;
    kz_bitbuf = 0;
    kz_bitcnt = 0;
    kz_odst = dst;
    kz_olen = 0;
    kz_ocap = cap;
    kz_ierr = 0;
    last = 0;
    while (last == 0) {
        last = kz_bits(1);
        type = kz_bits(2);
        if (kz_ierr) return -1;
        if (type == 0) {
            kz_bitbuf = 0;
            kz_bitcnt = 0;
            if (kz_ipos + 4 > kz_iend) return -1;
            n = kz_rd16(kz_isrc, kz_ipos);
            nn = kz_rd16(kz_isrc, kz_ipos + 2);
            kz_ipos += 4;
            if (n != (nn ^ 0xffff)) return -1;
            if (kz_ipos + n > kz_iend || kz_olen + n > kz_ocap) return -1;
            k = 0;
            while (k < n) {
                kz_odst[kz_olen] = kz_isrc[kz_ipos];
                kz_olen++;
                kz_ipos++;
                k++;
            }
        } else if (type == 1) {
            if (kz_fixed_block() < 0) return -1;
        } else if (type == 2) {
            if (kz_dynamic_block() < 0) return -1;
        } else {
            return -1;
        }
        if (kz_ierr) return -1;
    }
    return kz_olen;
}

long kz_zeocd(char *z, long zl)
{
    long p;
    long low;
    if (z == 0 || zl < 22) return -1;
    p = zl - 22;
    low = zl - 22 - 65535;
    if (low < 0) low = 0;
    while (p >= low) {
        if (kz_rd32(z, p) == 0x06054b50) return p;
        p--;
    }
    return -1;
}

long kz_find_cd(char *z, long n, long target_i, long *out_count)
{
    long e;
    long count;
    long cd;
    long i;
    long nlen;
    long ex;
    long cm;
    long ret_cd;
    e = kz_zeocd(z, n);
    if (e < 0) return -1;
    count = kz_rd16(z, e + 10);
    cd = kz_rd32(z, e + 16);
    if (cd < 0 || cd > e) return -1;
    ret_cd = -1;
    i = 0;
    while (i < count) {
        if (cd + 46 > n || kz_rd32(z, cd) != 0x02014b50) return -1;
        nlen = kz_rd16(z, cd + 28);
        ex = kz_rd16(z, cd + 30);
        cm = kz_rd16(z, cd + 32);
        if (cd + 46 + nlen + ex + cm > n) return -1;
        if (i == target_i) ret_cd = cd;
        cd = cd + 46 + nlen + ex + cm;
        i++;
    }
    if (out_count != 0) *out_count = count;
    if (target_i >= 0) return ret_cd;
    return 0;
}

long kz_count(char *z, long n)
{
    long count;
    if (kz_find_cd(z, n, -1, &count) < 0) return -1;
    return count;
}

long kz_name(char *z, long n, long i, char *dst, long cap)
{
    long cd;
    long count;
    long nlen;
    long k;
    if (dst == 0 || cap <= 0 || i < 0) return -1;
    cd = kz_find_cd(z, n, i, &count);
    if (cd < 0 || i >= count) return -1;
    nlen = kz_rd16(z, cd + 28);
    if (nlen + 1 > cap) return -1;
    k = 0;
    while (k < nlen) {
        dst[k] = z[cd + 46 + k];
        k++;
    }
    dst[nlen] = 0;
    return nlen;
}

long kz_get(char *z, long n, long i, char *dst, long cap)
{
    long cd;
    long count;
    long nlen;
    long method;
    long crc;
    long csize;
    long usize;
    long lho;
    long data;
    long out;
    long k;
    if (dst == 0 || cap < 0 || i < 0) return -1;
    cd = kz_find_cd(z, n, i, &count);
    if (cd < 0 || i >= count) return -1;
    nlen = kz_rd16(z, cd + 28);
    if (nlen > 0 && z[cd + 46 + nlen - 1] == 47) return 0;
    method = kz_rd16(z, cd + 10);
    crc = kz_rd32(z, cd + 16);
    csize = kz_rd32(z, cd + 20);
    usize = kz_rd32(z, cd + 24);
    lho = kz_rd32(z, cd + 42);
    if (usize > cap) return -2;
    if (csize > n || lho < 0 || lho + 30 > n) return -1;
    if (kz_rd32(z, lho) != 0x04034b50) return -1;
    data = lho + 30 + kz_rd16(z, lho + 26) + kz_rd16(z, lho + 28);
    if (data + csize > n) return -1;
    if (method == 0) {
        if (csize != usize) return -1;
        k = 0;
        while (k < csize) {
            dst[k] = z[data + k];
            k++;
        }
        out = csize;
    } else if (method == 8) {
        out = kz_inflate_mem(z, data, data + csize, dst, cap);
    } else {
        return -1;
    }
    if (out != usize) return -1;
    if (kz_crc32(dst, out) != crc) return -1;
    return out;
}

/* ============================================================================
 * STREAMING TWO-PASS ZIP READER (kzs_*)
 * Ported from junzip_nomalloc.c (P1-P3) + Addendum 1 checks A-G.
 * Pure KCT C99: sys_open/sys_read/sys_write/sys_close only, no lseek,
 * no heap, no casts, no standard headers, max array <= 1,048,576 elements.
 * ============================================================================ */

long kzs_u32max(void) { long u; u = 2147483647; return u + u + 1; }
char kzs_io[65536];
char kzs_win[131072];
char kzs_swin[32768];
char kzs_out[65536];
char kzs_scan[4096];

/* Central directory metadata for up to 32,768 entries */
long kzs_nent;
long kzs_cd_off;
long kzs_cd_size;
long kzs_fsize;

long kzs_ver[32768];
long kzs_flg[32768];
long kzs_mth[32768];
long kzs_ecrc[32768];
long kzs_ecsz[32768];
long kzs_eusz[32768];
long kzs_eoff[32768];
long kzs_nlen[32768];
long kzs_nblk[32768];
long kzs_noff[32768];
long kzs_ord[32768];

/* 4 MB entry-name store across four 1 MB arrays */
char kzs_np0[1048576];
char kzs_np1[1048576];
char kzs_np2[1048576];
char kzs_np3[1048576];
long kzs_np_blk;
long kzs_np_off;

/* Pass-2 streaming walk state */
long kzs_wfd;
long kzs_wpos;

/* Streaming inflate state */
long kzs_ifd;
long kzs_irem;
long kzs_ibuf_pos;
long kzs_ibuf_len;
long kzs_ibitbuf;
long kzs_ibitcnt;
long kzs_ierr;
long kzs_otot;
long kzs_ocrc;
long kzs_obuf_len;
long kzs_omode;    /* 0 = null, 1 = mem, 2 = fd */
char *kzs_omem;
long kzs_ocap;
long kzs_ofd;
long kzs_oexp;

char *kzs_np_arr(long b)
{
    if (b == 0) return kzs_np0;
    if (b == 1) return kzs_np1;
    if (b == 2) return kzs_np2;
    return kzs_np3;
}

char *kzs_name_ptr(long i)
{
    return kzs_np_arr(kzs_nblk[i]) + kzs_noff[i];
}

long kzs_read_exact(long fd, char *dst, long n)
{
    long got;
    long r;
    got = 0;
    while (got < n) {
        r = sys_read(fd, dst + got, n - got);
        if (r <= 0) return -1;
        got += r;
    }
    return 0;
}

long kzs_skip(long fd, long n)
{
    long chunk;
    while (n > 0) {
        chunk = 65536;
        if (n < chunk) chunk = n;
        if (kzs_read_exact(fd, kzs_io, chunk) < 0) return -1;
        n -= chunk;
    }
    return 0;
}

/* Check G: ported verbatim from jzFilenameIsSafe */
long kzs_filename_safe(char *fn, long len)
{
    long i;
    long comp_start;
    long comp_len;
    long c;
    if (len <= 0) return 0;
    c = fn[0] & 255;
    if (c == 0 || c == 47 || c == 92) return 0;
    if (len >= 2 && ((c >= 97 && c <= 122) || (c >= 65 && c <= 90)) && (fn[1] & 255) == 58) return 0;
    comp_start = 0;
    comp_len = 0;
    i = 0;
    while (i < len) {
        c = fn[i] & 255;
        if (c < 32 || c == 127 || c == 58) return 0;
        if (c == 47 || c == 92) {
            if (comp_len == 0) return 0;
            if (comp_len == 1 && (fn[comp_start] & 255) == 46) return 0;
            if (comp_len == 2 && (fn[comp_start] & 255) == 46 && (fn[comp_start + 1] & 255) == 46) return 0;
            comp_start = i + 1;
            comp_len = 0;
        } else {
            comp_len++;
        }
        i++;
    }
    if (comp_len == 0) {
        c = fn[len - 1] & 255;
        return c == 47 || c == 92;
    }
    if (comp_len == 1 && (fn[comp_start] & 255) == 46) return 0;
    if (comp_len == 2 && (fn[comp_start] & 255) == 46 && (fn[comp_start + 1] & 255) == 46) return 0;
    return 1;
}

/* Check F: ported verbatim from jzValidateEntryFlags */
long kzs_validate_flags(long flags, long method)
{
    long allowed;
    allowed = 2056; /* 0x0808: UTF-8 + data descriptor */
    if ((flags & 1) != 0) return -1; /* encrypted */
    if (method == 8) allowed = allowed | 6; /* 0x0006: deflate options */
    else if (method != 0) return -1;
    if ((flags & (~allowed)) != 0) return -1;
    return 0;
}

long kzs_store_name(long idx, char *src, long len)
{
    char *dst;
    long i;
    if (len < 0 || len >= 4095) return -1;
    if (kzs_np_off + len + 1 > 1048576) {
        kzs_np_blk++;
        kzs_np_off = 0;
    }
    if (kzs_np_blk >= 4) return -1;
    kzs_nblk[idx] = kzs_np_blk;
    kzs_noff[idx] = kzs_np_off;
    kzs_nlen[idx] = len;
    dst = kzs_np_arr(kzs_np_blk) + kzs_np_off;
    i = 0;
    while (i < len) {
        dst[i] = src[i];
        i++;
    }
    dst[len] = 0;
    kzs_np_off += len + 1;
    return 0;
}

void kzs_sift(long start, long end)
{
    long root;
    long child;
    long swap;
    long tmp;
    root = start;
    while (root * 2 + 1 <= end) {
        child = root * 2 + 1;
        swap = root;
        if (kzs_eoff[kzs_ord[swap]] < kzs_eoff[kzs_ord[child]]) swap = child;
        if (child + 1 <= end && kzs_eoff[kzs_ord[swap]] < kzs_eoff[kzs_ord[child + 1]]) swap = child + 1;
        if (swap == root) return;
        tmp = kzs_ord[root];
        kzs_ord[root] = kzs_ord[swap];
        kzs_ord[swap] = tmp;
        root = swap;
    }
}

void kzs_sort_by_offset(void)
{
    long i;
    long end;
    long tmp;
    i = 0;
    while (i < kzs_nent) { kzs_ord[i] = i; i++; }
    if (kzs_nent < 2) return;
    i = (kzs_nent - 2) / 2;
    while (i >= 0) { kzs_sift(i, kzs_nent - 1); i--; }
    end = kzs_nent - 1;
    while (end > 0) {
        tmp = kzs_ord[end];
        kzs_ord[end] = kzs_ord[0];
        kzs_ord[0] = tmp;
        end--;
        kzs_sift(0, end);
    }
}

/* PASS 1: Forward rolling window of 22 + 65,535 = 65,557 bytes to locate EOCD (Checks A,B,C,F),
 * then re-open and read Central Directory (Checks C,F,G). Returns entry count >= 0 or -1 on refusal. */
long kzs_open(char *path)
{
    long fd;
    long r;
    long wlen;
    long keep;
    long i;
    long k;
    long found;
    long found_pos;
    long cand_pos;
    long comment;
    long disk_no;
    long cd_disk;
    long ent_disk;
    long ent_tot;
    long rem;
    long ver;
    long flg;
    long mth;
    long crc;
    long csz;
    long usz;
    long nlen;
    long elen;
    long clen;
    long dstart;
    long loff;

    kz_tables_init();
    kzs_nent = 0;
    kzs_np_blk = 0;
    kzs_np_off = 0;
    kzs_wfd = -1;

    fd = sys_open(path, 0, 0);
    if (fd < 0) return -1;

    kzs_fsize = 0;
    wlen = 0;
    r = sys_read(fd, kzs_io, 65536);
    while (r > 0) {
        kzs_fsize += r;
        if (wlen + r > 131072) {
            /* Keep last 65,557 bytes at front of kzs_win */
            keep = 65557;
            if (wlen < keep) keep = wlen;
            i = 0;
            while (i < keep) {
                kzs_win[i] = kzs_win[wlen - keep + i];
                i++;
            }
            wlen = keep;
        }
        i = 0;
        while (i < r) {
            kzs_win[wlen + i] = kzs_io[i];
            i++;
        }
        wlen += r;
        r = sys_read(fd, kzs_io, 65536);
    }
    sys_close(fd);
    if (r < 0 || kzs_fsize < 22) return -1;

    /* Trim kzs_win to exact last min(kzs_fsize, 65557) bytes (Check A) */
    if (wlen > 65557) {
        i = 0;
        while (i < 65557) {
            kzs_win[i] = kzs_win[wlen - 65557 + i];
            i++;
        }
        wlen = 65557;
    }

    found = 0;
    found_pos = 0;
    i = wlen - 22;
    while (i >= 0) {
        if ((kzs_win[i] & 255) == 80 && (kzs_win[i + 1] & 255) == 75 &&
            (kzs_win[i + 2] & 255) == 5 && (kzs_win[i + 3] & 255) == 6) {
            comment = kz_rd16(kzs_win, i + 20);
            cand_pos = kzs_fsize - wlen + i;
            if (cand_pos + 22 + comment == kzs_fsize) {
                found = 1;
                found_pos = cand_pos;
                break;
            }
        }
        i--;
    }
    if (!found) return -1;

    /* Decode 22-byte EOCD at kzs_win[i..i+22) */
    if (kz_rd32(kzs_win, i) != 101010256) return -1;
    disk_no = kz_rd16(kzs_win, i + 4);
    cd_disk = kz_rd16(kzs_win, i + 6);
    ent_disk = kz_rd16(kzs_win, i + 8);
    ent_tot = kz_rd16(kzs_win, i + 10);
    kzs_cd_size = kz_rd32(kzs_win, i + 12);
    kzs_cd_off = kz_rd32(kzs_win, i + 16);

    /* Check F: multi-disk and ZIP64 markers */
    if (disk_no != 0 || cd_disk != 0 || ent_tot != ent_disk) return -1;
    if (ent_tot == 65535 || kzs_cd_off == kzs_u32max() || kzs_cd_size == kzs_u32max()) return -1;
    if (ent_tot > 32768) return -1;

    /* Check B: 64-bit non-wrapping cd_off + cd_size <= found_pos */
    if (kzs_cd_off < 0 || kzs_cd_size < 0 || kzs_cd_off + kzs_cd_size > found_pos) return -1;

    /* Check C: entries * 46 <= cd_size */
    if (ent_tot * 46 > kzs_cd_size) return -1;

    /* Re-open and walk forward to kzs_cd_off, then parse Central Directory */
    fd = sys_open(path, 0, 0);
    if (fd < 0) return -1;
    if (kzs_skip(fd, kzs_cd_off) < 0) { sys_close(fd); return -1; }

    rem = kzs_cd_size;
    i = 0;
    while (i < ent_tot) {
        if (rem < 46) { sys_close(fd); return -1; }
        if (kzs_read_exact(fd, kzs_scan, 46) < 0) { sys_close(fd); return -1; }
        rem -= 46;
        if (kz_rd32(kzs_scan, 0) != 33639248) { sys_close(fd); return -1; }

        ver = kz_rd16(kzs_scan, 6);
        flg = kz_rd16(kzs_scan, 8);
        mth = kz_rd16(kzs_scan, 10);
        crc = kz_rd32(kzs_scan, 16);
        csz = kz_rd32(kzs_scan, 20);
        usz = kz_rd32(kzs_scan, 24);
        nlen = kz_rd16(kzs_scan, 28);
        elen = kz_rd16(kzs_scan, 30);
        clen = kz_rd16(kzs_scan, 32);
        dstart = kz_rd16(kzs_scan, 34);
        loff = kz_rd32(kzs_scan, 42);

        if (ver > 20) { sys_close(fd); return -1; }
        if (csz == kzs_u32max() || usz == kzs_u32max() || loff == kzs_u32max()) { sys_close(fd); return -1; }
        if (dstart != 0) { sys_close(fd); return -1; }
        if (loff >= kzs_cd_off) { sys_close(fd); return -1; }
        if (kzs_validate_flags(flg, mth) < 0) { sys_close(fd); return -1; }
        if (mth == 0 && csz != usz) { sys_close(fd); return -1; }
        if (nlen + elen + clen > rem) { sys_close(fd); return -1; }
        if (nlen >= 4095) { sys_close(fd); return -1; }

        if (nlen > 0 && kzs_read_exact(fd, kzs_scan, nlen) < 0) { sys_close(fd); return -1; }
        rem -= nlen;
        k = 0;
        while (k < nlen) {
            if (kzs_scan[k] == 0) { sys_close(fd); return -1; }
            k++;
        }
        kzs_scan[nlen] = 0;
        if (!kzs_filename_safe(kzs_scan, nlen)) { sys_close(fd); return -1; }

        if (kzs_skip(fd, elen + clen) < 0) { sys_close(fd); return -1; }
        rem -= elen + clen;

        kzs_ver[i] = ver;
        kzs_flg[i] = flg;
        kzs_mth[i] = mth;
        kzs_ecrc[i] = crc;
        kzs_ecsz[i] = csz;
        kzs_eusz[i] = usz;
        kzs_eoff[i] = loff;
        if (kzs_store_name(i, kzs_scan, nlen) < 0) { sys_close(fd); return -1; }
        i++;
    }
    sys_close(fd);
    if (rem != 0) return -1;
    kzs_nent = ent_tot;
    kzs_sort_by_offset();
    return kzs_nent;
}

long kzs_count(void) { return kzs_nent; }
long kzs_usize(long i) { if (i < 0 || i >= kzs_nent) return -1; return kzs_eusz[i]; }
long kzs_csize(long i) { if (i < 0 || i >= kzs_nent) return -1; return kzs_ecsz[i]; }
long kzs_crc(long i) { if (i < 0 || i >= kzs_nent) return -1; return kzs_ecrc[i]; }
long kzs_walk_order(long pos) { if (pos < 0 || pos >= kzs_nent) return -1; return kzs_ord[pos]; }

long kzs_name(long i, char *dst, long cap)
{
    char *s;
    long n;
    long k;
    if (i < 0 || i >= kzs_nent || cap <= 0) return -1;
    n = kzs_nlen[i];
    if (n >= cap) return -1;
    s = kzs_name_ptr(i);
    k = 0;
    while (k < n) { dst[k] = s[k]; k++; }
    dst[n] = 0;
    return n;
}

/* ---- Streaming output & CRC-32 sink ---- */
long kzs_out_flush(void)
{
    long off;
    long w;
    if (kzs_obuf_len <= 0) return 0;
    if (kzs_omode == 2) {
        off = 0;
        while (off < kzs_obuf_len) {
            w = sys_write(kzs_ofd, kzs_out + off, kzs_obuf_len - off);
            if (w <= 0) { kzs_ierr = 1; return -1; }
            off += w;
        }
    }
    kzs_obuf_len = 0;
    return 0;
}

long kzs_emit_byte(long b)
{
    b = b & 255;
    if (kzs_otot >= kzs_oexp) { kzs_ierr = 1; return -1; }
    kzs_swin[kzs_otot & 32767] = b;
    kzs_ocrc = kz_crct[(kzs_ocrc ^ b) & 255] ^ ((kzs_ocrc >> 8) & 16777215);
    if (kzs_omode == 1) {
        if (kzs_otot >= kzs_ocap) { kzs_ierr = 1; return -1; }
        kzs_omem[kzs_otot] = b;
    } else if (kzs_omode == 2) {
        kzs_out[kzs_obuf_len] = b;
        kzs_obuf_len++;
        if (kzs_obuf_len >= 65536) {
            if (kzs_out_flush() < 0) return -1;
        }
    }
    kzs_otot++;
    return 0;
}

/* ---- Streaming bit reader over exact csize bytes ---- */
long kzs_in_byte(void)
{
    long chunk;
    if (kzs_ibuf_pos >= kzs_ibuf_len) {
        if (kzs_irem <= 0) { kzs_ierr = 1; return -1; }
        chunk = 65536;
        if (kzs_irem < chunk) chunk = kzs_irem;
        if (kzs_read_exact(kzs_ifd, kzs_io, chunk) < 0) { kzs_ierr = 1; return -1; }
        kzs_irem -= chunk;
        kzs_wpos += chunk;
        kzs_ibuf_pos = 0;
        kzs_ibuf_len = chunk;
    }
    kzs_ibuf_pos++;
    return kzs_io[kzs_ibuf_pos - 1] & 255;
}

long kzs_bits(long need)
{
    long b;
    long v;
    while (kzs_ibitcnt < need) {
        b = kzs_in_byte();
        if (b < 0) return 0;
        kzs_ibitbuf = kzs_ibitbuf | (b << kzs_ibitcnt);
        kzs_ibitcnt += 8;
    }
    v = kzs_ibitbuf & ((1 << need) - 1);
    kzs_ibitbuf = kzs_ibitbuf >> need;
    kzs_ibitcnt -= need;
    return v;
}

long kzs_decode(long t)
{
    long len;
    long code;
    long first;
    long count;
    long idx;
    long b;
    code = 0;
    first = 0;
    idx = 0;
    len = 1;
    while (len <= 15) {
        b = kzs_bits(1);
        if (kzs_ierr) return -1;
        code = code | b;
        count = kz_tcnt[t * 16 + len];
        if (code - count < first) return kz_tsym[t * 320 + idx + (code - first)];
        idx += count;
        first = (first + count) << 1;
        code = code << 1;
        len++;
    }
    kzs_ierr = 1;
    return -1;
}

long kzs_codes(void)
{
    long sym;
    long len;
    long dist;
    long b;
    while (1) {
        sym = kzs_decode(0);
        if (sym < 0 || kzs_ierr) return -1;
        if (sym < 256) {
            if (kzs_emit_byte(sym) < 0) return -1;
        } else if (sym == 256) {
            return 0;
        } else {
            sym -= 257;
            if (sym >= 29) { kzs_ierr = 1; return -1; }
            len = kz_lbase[sym] + kzs_bits(kz_lext[sym]);
            sym = kzs_decode(1);
            if (sym < 0 || sym >= 30 || kzs_ierr) { kzs_ierr = 1; return -1; }
            dist = kz_dbase[sym] + kzs_bits(kz_dext[sym]);
            if (dist <= 0 || dist > 32768 || dist > kzs_otot) { kzs_ierr = 1; return -1; }
            while (len > 0) {
                b = kzs_swin[(kzs_otot - dist) & 32767] & 255;
                if (kzs_emit_byte(b) < 0) return -1;
                len--;
            }
        }
    }
    return 0;
}

long kzs_fixed_block(void)
{
    long i;
    i = 0;
    while (i < 144) { kz_lens[i] = 8; i++; }
    while (i < 256) { kz_lens[i] = 9; i++; }
    while (i < 280) { kz_lens[i] = 7; i++; }
    while (i < 288) { kz_lens[i] = 8; i++; }
    kz_construct(0, 0, 288);
    i = 0;
    while (i < 30) { kz_lens[i] = 5; i++; }
    kz_construct(1, 0, 30);
    return kzs_codes();
}

long kzs_dynamic_block(void)
{
    long nlen;
    long ndist;
    long ncode;
    long i;
    long sym;
    long rep;
    long val;
    nlen = kzs_bits(5) + 257;
    ndist = kzs_bits(5) + 1;
    ncode = kzs_bits(4) + 4;
    if (nlen > 286 || ndist > 30 || kzs_ierr) return -1;
    i = 0;
    while (i < 19) { kz_lens[i] = 0; i++; }
    i = 0;
    while (i < ncode) {
        kz_lens[kz_clord[i]] = kzs_bits(3);
        i++;
    }
    if (kzs_ierr) return -1;
    if (kz_construct(2, 0, 19) != 0) return -1;
    i = 0;
    while (i < nlen + ndist) {
        sym = kzs_decode(2);
        if (sym < 0 || kzs_ierr) return -1;
        if (sym < 16) {
            kz_lens[i] = sym;
            i++;
        } else {
            val = 0;
            if (sym == 16) {
                if (i == 0) return -1;
                val = kz_lens[i - 1];
                rep = 3 + kzs_bits(2);
            } else if (sym == 17) {
                rep = 3 + kzs_bits(3);
            } else {
                rep = 11 + kzs_bits(7);
            }
            if (i + rep > nlen + ndist || kzs_ierr) return -1;
            while (rep > 0) { kz_lens[i] = val; i++; rep--; }
        }
    }
    if (kz_lens[256] == 0) return -1;
    if (kz_construct(0, 0, nlen) < 0) return -1;
    if (kz_construct(1, nlen, ndist) < 0) return -1;
    return kzs_codes();
}

long kzs_inflate_stream(long fd, long csize, long usize)
{
    long last;
    long btype;
    long len;
    long nlen;
    long b;
    long b1;
    long b2;
    long b3;
    long b4;

    if (csize <= 0) return -1;
    kzs_ifd = fd;
    kzs_irem = csize;
    kzs_ibuf_pos = 0;
    kzs_ibuf_len = 0;
    kzs_ibitbuf = 0;
    kzs_ibitcnt = 0;
    kzs_ierr = 0;

    last = 0;
    while (!last) {
        last = kzs_bits(1);
        btype = kzs_bits(2);
        if (kzs_ierr) return -1;
        if (btype == 0) {
            kzs_ibitbuf = 0;
            kzs_ibitcnt = 0;
            b1 = kzs_in_byte(); b2 = kzs_in_byte();
            b3 = kzs_in_byte(); b4 = kzs_in_byte();
            if (kzs_ierr) return -1;
            len = b1 | (b2 << 8);
            nlen = b3 | (b4 << 8);
            if (((len ^ nlen) & 65535) != 65535) return -1;
            while (len > 0) {
                b = kzs_in_byte();
                if (kzs_ierr) return -1;
                if (kzs_emit_byte(b) < 0) return -1;
                len--;
            }
        } else if (btype == 1) {
            if (kzs_fixed_block() < 0) return -1;
        } else if (btype == 2) {
            if (kzs_dynamic_block() < 0) return -1;
        } else {
            return -1;
        }
    }
    /* Check E: exact compressed & uncompressed sizes (no unread trailing bytes, no short stream!) */
    if (kzs_ibitcnt >= 8) return -1;
    if (kzs_irem != 0 || kzs_ibuf_pos != kzs_ibuf_len) return -1;
    if (kzs_otot != usize) return -1;
    return 0;
}

/* Check D: verify local header against central header (P1-P3 fix: compare name via kzs_scan) */
long kzs_check_local(long fd, long idx)
{
    long ver;
    long flg;
    long mth;
    long crc;
    long csz;
    long usz;
    long nlen;
    long elen;
    long done;
    long chunk;
    long k;
    char *cname;

    if (kzs_read_exact(fd, kzs_scan, 30) < 0) return -1;
    kzs_wpos += 30;
    if (kz_rd32(kzs_scan, 0) != 67324752) return -1;
    ver = kz_rd16(kzs_scan, 4);
    flg = kz_rd16(kzs_scan, 6);
    mth = kz_rd16(kzs_scan, 8);
    crc = kz_rd32(kzs_scan, 14);
    csz = kz_rd32(kzs_scan, 18);
    usz = kz_rd32(kzs_scan, 22);
    nlen = kz_rd16(kzs_scan, 26);
    elen = kz_rd16(kzs_scan, 28);

    if (ver > 20) return -1;
    if (kzs_validate_flags(flg, mth) < 0) return -1;
    if (csz == kzs_u32max() || usz == kzs_u32max()) return -1;
    if (mth == 0 && csz != usz) return -1;
    if (nlen != kzs_nlen[idx]) return -1;

    cname = kzs_name_ptr(idx);
    done = 0;
    while (done < nlen) {
        chunk = nlen - done;
        if (chunk > 4096) chunk = 4096;
        if (kzs_read_exact(fd, kzs_scan, chunk) < 0) return -1;
        kzs_wpos += chunk;
        k = 0;
        while (k < chunk) {
            if (kzs_scan[k] == 0 || kzs_scan[k] != cname[done + k]) return -1;
            k++;
        }
        done += chunk;
    }
    if (elen > 0) {
        if (kzs_skip(fd, elen) < 0) return -1;
        kzs_wpos += elen;
    }
    if (ver != kzs_ver[idx] || flg != kzs_flg[idx] || mth != kzs_mth[idx]) return -1;
    if ((flg & 8) != 0) {
        if ((crc != 0 && crc != kzs_ecrc[idx]) ||
            (csz != 0 && csz != kzs_ecsz[idx]) ||
            (usz != 0 && usz != kzs_eusz[idx])) return -1;
    } else {
        if (crc != kzs_ecrc[idx] || csz != kzs_ecsz[idx] || usz != kzs_eusz[idx]) return -1;
    }
    return 0;
}

/* Check D (bit 3): verify trailing data descriptor */
long kzs_check_ddesc(long fd, long idx)
{
    long w0;
    long crc;
    long csz;
    long usz;
    if (kzs_read_exact(fd, kzs_scan, 4) < 0) return -1;
    kzs_wpos += 4;
    w0 = kz_rd32(kzs_scan, 0);
    if (w0 == 134695760) { /* 0x08074B50 */
        if (kzs_read_exact(fd, kzs_scan, 4) < 0) return -1;
        kzs_wpos += 4;
        crc = kz_rd32(kzs_scan, 0);
    } else {
        crc = w0;
    }
    if (kzs_read_exact(fd, kzs_scan, 8) < 0) return -1;
    kzs_wpos += 8;
    csz = kz_rd32(kzs_scan, 0);
    usz = kz_rd32(kzs_scan, 4);
    if (crc != kzs_ecrc[idx] || csz != kzs_ecsz[idx] || usz != kzs_eusz[idx]) return -1;
    return 0;
}

long kzs_walk_begin(char *path)
{
    if (kzs_wfd >= 0) sys_close(kzs_wfd);
    kzs_wfd = sys_open(path, 0, 0);
    if (kzs_wfd < 0) return -1;
    kzs_wpos = 0;
    return 0;
}

long kzs_walk_end(void)
{
    if (kzs_wfd >= 0) { sys_close(kzs_wfd); kzs_wfd = -1; }
    return 0;
}

long kzs_walk_extract(long idx, long mode, char *dst, long cap, long out_fd)
{
    long gap;
    long rem;
    long chunk;
    long i;
    long final_crc;

    if (kzs_wfd < 0 || idx < 0 || idx >= kzs_nent) return -1;
    gap = kzs_eoff[idx] - kzs_wpos;
    if (gap < 0) return -1;
    if (gap > 0) {
        if (kzs_skip(kzs_wfd, gap) < 0) return -1;
        kzs_wpos += gap;
    }
    if (kzs_check_local(kzs_wfd, idx) < 0) return -1;

    if (mode == 1 && kzs_eusz[idx] > cap) return -1;
    kzs_omode = mode;
    kzs_omem = dst;
    kzs_ocap = cap;
    kzs_ofd = out_fd;
    kzs_oexp = kzs_eusz[idx];
    kzs_otot = 0;
    kzs_ocrc = kzs_u32max();
    kzs_obuf_len = 0;

    if (kzs_mth[idx] == 0) {
        rem = kzs_eusz[idx];
        while (rem > 0) {
            chunk = 65536;
            if (rem < chunk) chunk = rem;
            if (kzs_read_exact(kzs_wfd, kzs_io, chunk) < 0) return -1;
            kzs_wpos += chunk;
            i = 0;
            while (i < chunk) {
                if (kzs_emit_byte(kzs_io[i] & 255) < 0) return -1;
                i++;
            }
            rem -= chunk;
        }
    } else if (kzs_mth[idx] == 8) {
        if (kzs_inflate_stream(kzs_wfd, kzs_ecsz[idx], kzs_eusz[idx]) < 0) return -1;
    } else {
        return -1;
    }
    if (kzs_out_flush() < 0) return -1;
    if ((kzs_flg[idx] & 8) != 0) {
        if (kzs_check_ddesc(kzs_wfd, idx) < 0) return -1;
    }
    final_crc = (kzs_ocrc ^ kzs_u32max()) & kzs_u32max();
    if (final_crc != kzs_ecrc[idx]) return -1;
    return kzs_otot;
}

long kzs_walk_read_mem(long idx, char *dst, long cap)
{
    return kzs_walk_extract(idx, 1, dst, cap, -1);
}

long kzs_walk_read_fd(long idx, long out_fd)
{
    return kzs_walk_extract(idx, 2, kzs_out, 0, out_fd);
}

long kzs_walk_read_null(long idx)
{
    return kzs_walk_extract(idx, 0, kzs_out, 0, -1);
}

long kzs_get_mem(char *path, long idx, char *dst, long cap)
{
    long n;
    if (kzs_walk_begin(path) < 0) return -1;
    n = kzs_walk_read_mem(idx, dst, cap);
    kzs_walk_end();
    return n;
}
