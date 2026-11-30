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
