/* kct_jpg.c - Pure KCT C99 JPEG-to-P6-PPM decoder.
 * Tool 2 of the Pixel Converter Work Order (2026-12-01).
 * Supports: SOF0 (baseline), SOF1 (extended 8-bit Huffman), SOF2 (progressive);
 * Grayscale (1 comp) and YCbCr (3 comp); 4:4:4, 4:2:2, 4:2:0 sampling;
 * restart markers (DRI/RST0..7); skips APP/EXIF/COM.
 * Refuses: arithmetic coding, 12-bit, lossless, CMYK, > 4096x4096.
 *
 * INTEGER IDCT CONSTANTS:
 *   Standard separable 1D 8-point IDCT using 12-bit fixed-point cosine table:
 *   C[u][x] = round(alpha(u) * cos((2*x + 1) * u * pi / 16) * 4096),
 *   where alpha(0) = 1/sqrt(2) (~0.70710678 -> 2896) and alpha(u>0) = 1:
 *     cos(1*pi/16)*4096 = 4017, cos(2*pi/16)*4096 = 3784,
 *     cos(3*pi/16)*4096 = 3406, cos(4*pi/16)*4096 = 2896,
 *     cos(5*pi/16)*4096 = 2276, cos(6*pi/16)*4096 = 1567,
 *     cos(7*pi/16)*4096 = 799.
 *   Each 1D pass divides by 2 * 4096 = 8192 (round half away / +4096 >> 13),
 *   so 2D separable pass equals (1/4) * sum(alpha(u)*alpha(v)*cos*cos),
 *   followed by +128 level shift and clamp to [0, 255].
 *
 * INTEGER YCbCr -> RGB (ITU-R BT.601 full-range JPEG, 16-bit fixed-point):
 *   R = Y + ((91881 * (Cr - 128) + 32768) >> 16)
 *   G = Y - ((22554 * (Cb - 128) + 46802 * (Cr - 128) + 32768) >> 16)
 *   B = Y + ((116130 * (Cb - 128) + 32768) >> 16)
 *
 * CHROMA UPSAMPLING:
 *   Box / nearest-neighbor replication: sample at (x * h_c / h_max, y * v_c / v_max).
 *
 * ZERO standard headers, ZERO heap, ZERO float, ZERO cast, 100% 7-bit ASCII.
 * Exit codes: 0 ok, 1 refused, 2 usage.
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

char inpath[4096];
char outpath[4096];
char jbuf[1048576];
char strip[196608]; /* up to 4096 * 16 * 3 bytes per MCU row */
char hdr_buf[64];

/* Quantization tables: 4 tables x 64 entries */
long qtab[256];
long qhas[4];

/* Huffman tables: 8 tables (0..3 DC, 4..7 AC) */
long h_cnt[136];    /* 8 * 17 */
long h_sym[2048];   /* 8 * 256 */
long h_has[8];

/* Zigzag order */
long zz[64];

/* Fixed-point 1D IDCT matrix 8x8 (scaled by 4096) */
long idct_c[64];

/* Frame info */
long j_w;
long j_h;
long j_ncomp;
long j_prog;
long j_hmax;
long j_vmax;
long j_dri;
long c_id[4];
long c_hs[4];
long c_vs[4];
long c_qt[4];
long c_dc[4];
long c_ac[4];
long c_pred[4];

/* Progressive coefficient storage: up to 16,384 blocks of 64 shorts */
short pcoef[1048576];
long c_blk_off[4];
long c_bw[4];
long c_bh[4];
long mcu_w;
long mcu_h;

/* Scan bit reader state */
long jlen;
long jpos;
long bbuf;
long bcnt;
long berr;
long eobrun;

/* Working 8x8 blocks for one MCU (up to 4 Y + 1 Cb + 1 Cr = 6 blocks) */
long mcu_blk[384]; /* 6 * 64 */
long tmp_blk[64];
long idct_tmp[64];

long init_tables(void)
{
    long i;
    /* Zigzag table */
    zz[0]=0;  zz[1]=1;  zz[2]=8;  zz[3]=16; zz[4]=9;  zz[5]=2;  zz[6]=3;  zz[7]=10;
    zz[8]=17; zz[9]=24; zz[10]=32;zz[11]=25;zz[12]=18;zz[13]=11;zz[14]=4; zz[15]=5;
    zz[16]=12;zz[17]=19;zz[18]=26;zz[19]=33;zz[20]=40;zz[21]=48;zz[22]=41;zz[23]=34;
    zz[24]=27;zz[25]=20;zz[26]=13;zz[27]=6; zz[28]=7; zz[29]=14;zz[30]=21;zz[31]=28;
    zz[32]=35;zz[33]=42;zz[34]=49;zz[35]=56;zz[36]=57;zz[37]=50;zz[38]=43;zz[39]=36;
    zz[40]=29;zz[41]=22;zz[42]=15;zz[43]=23;zz[44]=30;zz[45]=37;zz[46]=44;zz[47]=51;
    zz[48]=58;zz[49]=59;zz[50]=52;zz[51]=45;zz[52]=38;zz[53]=31;zz[54]=39;zz[55]=46;
    zz[56]=53;zz[57]=60;zz[58]=61;zz[59]=54;zz[60]=47;zz[61]=55;zz[62]=62;zz[63]=63;

    /* 1D IDCT basis: row u, col x -> round(alpha(u)*cos((2x+1)*u*pi/16)*4096) */
    /* u=0: 2896 everywhere */
    i = 0; while (i < 8) { idct_c[i] = 2896; i++; }
    /* u=1 */
    idct_c[8]=4017;  idct_c[9]=3406;  idct_c[10]=2276; idct_c[11]=799;
    idct_c[12]=-799; idct_c[13]=-2276;idct_c[14]=-3406;idct_c[15]=-4017;
    /* u=2 */
    idct_c[16]=3784; idct_c[17]=1567; idct_c[18]=-1567;idct_c[19]=-3784;
    idct_c[20]=-3784;idct_c[21]=-1567;idct_c[22]=1567; idct_c[23]=3784;
    /* u=3 */
    idct_c[24]=3406; idct_c[25]=-799; idct_c[26]=-4017;idct_c[27]=-2276;
    idct_c[28]=2276; idct_c[29]=4017; idct_c[30]=799;  idct_c[31]=-3406;
    /* u=4 */
    idct_c[32]=2896; idct_c[33]=-2896;idct_c[34]=-2896;idct_c[35]=2896;
    idct_c[36]=2896; idct_c[37]=-2896;idct_c[38]=-2896;idct_c[39]=2896;
    /* u=5 */
    idct_c[40]=2276; idct_c[41]=-4017;idct_c[42]=799;  idct_c[43]=3406;
    idct_c[44]=-3406;idct_c[45]=-799; idct_c[46]=4017; idct_c[47]=-2276;
    /* u=6 */
    idct_c[48]=1567; idct_c[49]=-3784;idct_c[50]=3784; idct_c[51]=-1567;
    idct_c[52]=-1567;idct_c[53]=3784; idct_c[54]=-3784;idct_c[55]=1567;
    /* u=7 */
    idct_c[56]=799;  idct_c[57]=-2276;idct_c[58]=3406; idct_c[59]=-4017;
    idct_c[60]=4017; idct_c[61]=-3406;idct_c[62]=2276; idct_c[63]=-799;
    return 0;
}

long rd16be(long p)
{
    return ((jbuf[p] & 255) << 8) | (jbuf[p + 1] & 255);
}

long load_file(char *path, char *dst, long cap)
{
    long fd;
    long tot;
    long r;
    fd = sys_open(path, 0, 0);
    if (fd < 0) return -1;
    tot = 0;
    r = sys_read(fd, dst, cap);
    while (r > 0) {
        tot += r;
        if (tot >= cap) {
            sys_close(fd);
            return -1;
        }
        r = sys_read(fd, dst + tot, cap - tot);
    }
    sys_close(fd);
    if (r < 0) return -1;
    return tot;
}

long write_loop(long fd, char *buf, long len)
{
    long off;
    long w;
    off = 0;
    while (off < len) {
        w = sys_write(fd, buf + off, len - off);
        if (w <= 0) return -1;
        off += w;
    }
    return 0;
}

long put_s(char *d, long o, char *s)
{
    long i;
    i = 0;
    while (s[i] != 0) { d[o] = s[i]; o++; i++; }
    return o;
}

long put_n(char *d, long o, long v)
{
    char t[24];
    long n;
    if (v == 0) { d[o] = 48; return o + 1; }
    n = 0;
    while (v > 0) { t[n] = 48 + (v % 10); v = v / 10; n++; }
    while (n > 0) { n--; d[o] = t[n]; o++; }
    return o;
}

long clamp255(long v)
{
    if (v < 0) return 0;
    if (v > 255) return 255;
    return v;
}

/* Entropy bit reader with 0xFF 0x00 byte-stuffing handling */
long next_bit(void)
{
    long b;
    long b2;
    if (bcnt == 0) {
        if (jpos >= jlen) {
            berr = 1;
            return 0;
        }
        b = jbuf[jpos] & 255;
        jpos++;
        if (b == 255) {
            if (jpos >= jlen) {
                berr = 1;
                return 0;
            }
            b2 = jbuf[jpos] & 255;
            if (b2 == 0) {
                jpos++;
            } else {
                /* Hit a marker inside entropy stream: step back so caller sees it */
                jpos--;
                berr = 1;
                return 0;
            }
        }
        bbuf = b;
        bcnt = 8;
    }
    bcnt--;
    return (bbuf >> bcnt) & 1;
}

long get_bits(long n)
{
    long v;
    long i;
    v = 0;
    i = 0;
    while (i < n) {
        v = (v << 1) | next_bit();
        if (berr) return 0;
        i++;
    }
    return v;
}

long extend_val(long v, long t)
{
    long vt;
    if (t == 0) return 0;
    vt = 1 << (t - 1);
    if (v < vt) return v - ((1 << t) - 1);
    return v;
}

long huff_dec(long tid)
{
    long code;
    long first;
    long idx;
    long len;
    long cnt;
    if (!h_has[tid]) {
        berr = 1;
        return -1;
    }
    code = 0;
    first = 0;
    idx = 0;
    len = 1;
    while (len <= 16) {
        code = (code << 1) | next_bit();
        if (berr) return -1;
        cnt = h_cnt[tid * 17 + len];
        if (code - cnt < first) {
            return h_sym[tid * 256 + idx + (code - first)];
        }
        idx += cnt;
        first = (first + cnt) << 1;
        len++;
    }
    berr = 1;
    return -1;
}

/* Decode one baseline/extended 8x8 block (dequantized into dst[0..63]) */
long decode_block_seq(long ci, long *dst)
{
    long i;
    long s;
    long diff;
    long r;
    long k;
    long qt;
    long dct;
    long act;

    i = 0;
    while (i < 64) { dst[i] = 0; i++; }
    dct = c_dc[ci];
    act = 4 + c_ac[ci];
    qt = c_qt[ci] * 64;

    s = huff_dec(dct);
    if (berr || s < 0 || s > 11) { berr = 1; return -1; }
    diff = extend_val(get_bits(s), s);
    if (berr) return -1;
    c_pred[ci] += diff;
    dst[0] = c_pred[ci] * qtab[qt];

    k = 1;
    while (k < 64) {
        s = huff_dec(act);
        if (berr || s < 0) { berr = 1; return -1; }
        r = (s >> 4) & 15;
        s = s & 15;
        if (s == 0) {
            if (r == 15) {
                k += 16;
            } else {
                break;
            }
        } else {
            k += r;
            if (k >= 64) { berr = 1; return -1; }
            diff = extend_val(get_bits(s), s);
            if (berr) return -1;
            dst[zz[k]] = diff * qtab[qt + k];
            k++;
        }
    }
    return 0;
}

/* Progressive scan decoders into pcoef[boff..boff+63] (quantized) */
long prog_dc_first(long ci, long boff, long al)
{
    long s;
    long diff;
    s = huff_dec(c_dc[ci]);
    if (berr || s < 0 || s > 11) { berr = 1; return -1; }
    diff = extend_val(get_bits(s), s);
    if (berr) return -1;
    c_pred[ci] += diff;
    pcoef[boff] = c_pred[ci] << al;
    return 0;
}

long prog_dc_refine(long boff, long al)
{
    long bit;
    bit = next_bit();
    if (berr) return -1;
    if (bit) pcoef[boff] = pcoef[boff] | (1 << al);
    return 0;
}

long prog_ac_first(long ci, long boff, long ss, long se, long al)
{
    long k;
    long s;
    long r;
    long v;
    long act;
    if (eobrun > 0) {
        eobrun--;
        return 0;
    }
    act = 4 + c_ac[ci];
    k = ss;
    while (k <= se) {
        s = huff_dec(act);
        if (berr || s < 0) { berr = 1; return -1; }
        r = (s >> 4) & 15;
        s = s & 15;
        if (s == 0) {
            if (r == 15) {
                k += 16;
            } else {
                eobrun = (1 << r) + get_bits(r) - 1;
                if (berr) return -1;
                break;
            }
        } else {
            k += r;
            if (k > se) { berr = 1; return -1; }
            v = extend_val(get_bits(s), s);
            if (berr) return -1;
            pcoef[boff + k] = v << al;
            k++;
        }
    }
    return 0;
}

long prog_ac_refine_nz(long idx, long p1, long m1)
{
    long bit;
    long v;
    v = pcoef[idx];
    if (v == 0) return 0;
    bit = next_bit();
    if (berr) return -1;
    if (bit) {
        if (v > 0) pcoef[idx] = v + p1;
        else pcoef[idx] = v + m1;
    }
    return 1;
}

long prog_ac_refine(long ci, long boff, long ss, long se, long al)
{
    long p1;
    long m1;
    long k;
    long s;
    long r;
    long v;
    long act;
    long nz;

    p1 = 1 << al;
    m1 = 0 - p1;
    act = 4 + c_ac[ci];
    k = ss;
    if (eobrun == 0) {
        while (k <= se) {
            s = huff_dec(act);
            if (berr || s < 0) { berr = 1; return -1; }
            r = (s >> 4) & 15;
            s = s & 15;
            v = 0;
            if (s != 0) {
                if (s != 1) { berr = 1; return -1; }
                if (next_bit()) v = p1; else v = m1;
                if (berr) return -1;
            } else if (r != 15) {
                eobrun = (1 << r) + get_bits(r);
                if (berr) return -1;
                break;
            }
            while (k <= se) {
                nz = prog_ac_refine_nz(boff + k, p1, m1);
                if (nz < 0) return -1;
                if (nz == 0) {
                    if (r == 0) break;
                    r--;
                }
                k++;
            }
            if (s != 0) {
                if (k > se) { berr = 1; return -1; }
                pcoef[boff + k] = v;
            }
            k++;
        }
    }
    if (eobrun > 0) {
        while (k <= se) {
            if (prog_ac_refine_nz(boff + k, p1, m1) < 0) return -1;
            k++;
        }
        eobrun--;
    }
    return 0;
}

/* 2D separable integer IDCT (8x8) -> spatial pixels [0..255] in dst[0..63] */
long idct_8x8(long *src, long *dst)
{
    long y;
    long x;
    long u;
    long sum;

    /* Pass 1: rows */
    y = 0;
    while (y < 8) {
        x = 0;
        while (x < 8) {
            sum = 0;
            u = 0;
            while (u < 8) {
                sum += src[y * 8 + u] * idct_c[u * 8 + x];
                u++;
            }
            if (sum >= 0) idct_tmp[y * 8 + x] = (sum + 2048) >> 12;
            else idct_tmp[y * 8 + x] = 0 - ((0 - sum + 2048) >> 12);
            x++;
        }
        y++;
    }
    /* Pass 2: columns (scale factor 1/4 from 2D DCT: / 16384 -> +8192 >> 14) */
    x = 0;
    while (x < 8) {
        y = 0;
        while (y < 8) {
            sum = 0;
            u = 0;
            while (u < 8) {
                sum += idct_tmp[u * 8 + x] * idct_c[u * 8 + y];
                u++;
            }
            if (sum >= 0) sum = (sum + 8192) >> 14;
            else sum = 0 - ((0 - sum + 8192) >> 14);
            dst[y * 8 + x] = clamp255(sum + 128);
            y++;
        }
        x++;
    }
    return 0;
}

/* Write one MCU into strip buffer at MCU column mx */
long render_mcu_to_strip(long mx, long mw, long mh)
{
    long py;
    long px;
    long gx;
    long gy;
    long yv;
    long cb;
    long cr;
    long r;
    long g;
    long b;
    long off;
    long bx;
    long by;
    long bidx;
    long sx;
    long sy;
    long n_y;

    n_y = c_hs[0] * c_vs[0];
    py = 0;
    while (py < mh) {
        gy = py;
        px = 0;
        while (px < mw) {
            gx = mx * mw + px;
            if (gx < j_w) {
                bx = (px * c_hs[0]) / mw;
                by = (py * c_vs[0]) / mh;
                sx = (px * c_hs[0] * 8 / mw) - bx * 8;
                sy = (py * c_vs[0] * 8 / mh) - by * 8;
                bidx = by * c_hs[0] + bx;
                yv = mcu_blk[bidx * 64 + sy * 8 + sx];
                if (j_ncomp == 1) {
                    r = yv; g = yv; b = yv;
                } else {
                    sx = (px * c_hs[1] * 8) / mw;
                    sy = (py * c_vs[1] * 8) / mh;
                    cb = mcu_blk[n_y * 64 + sy * 8 + sx] - 128;
                    sx = (px * c_hs[2] * 8) / mw;
                    sy = (py * c_vs[2] * 8) / mh;
                    cr = mcu_blk[(n_y + 1) * 64 + sy * 8 + sx] - 128;
                    r = clamp255(yv + ((91881 * cr + 32768) >> 16));
                    g = clamp255(yv - ((22554 * cb + 46802 * cr + 32768) >> 16));
                    b = clamp255(yv + ((116130 * cb + 32768) >> 16));
                }
                off = (gy * j_w + gx) * 3;
                strip[off] = r;
                strip[off + 1] = g;
                strip[off + 2] = b;
            }
            px++;
        }
        py++;
    }
    return 0;
}

long skip_rst_marker(void)
{
    long m;
    bbuf = 0;
    bcnt = 0;
    while (jpos < jlen && (jbuf[jpos] & 255) == 255) {
        if (jpos + 1 >= jlen) return -1;
        m = jbuf[jpos + 1] & 255;
        if (m == 255) {
            jpos++;
        } else if (m >= 208 && m <= 215) {
            jpos += 2;
            c_pred[0] = 0; c_pred[1] = 0; c_pred[2] = 0;
            eobrun = 0;
            return 0;
        } else {
            return -1;
        }
    }
    return -1;
}

long main(void)
{
    struct kct_obj o1;
    struct kct_obj o2;
    long m;
    long mlen;
    long endp;
    long p;
    long pq;
    long tq;
    long tc;
    long th;
    long tid;
    long tot;
    long i;
    long k;
    long got_sof;
    long got_sos;
    long ns;
    long sc[4];
    long ss;
    long se;
    long ah;
    long al;
    long mw;
    long mh;
    long mx;
    long my;
    long bx;
    long by;
    long bidx;
    long ci;
    long rst_cnt;
    long ofd;
    long hlen;
    long rows;
    long total_blks;
    long scan_cols;
    long scan_rows;
    long boff;
    long qt;
    long n_y;

    if (kct_argc() != 3) return 2;
    o1.base = inpath; o1.cap = 4096;
    if (kct_arg(1, &o1) <= 0) return 2;
    o2.base = outpath; o2.cap = 4096;
    if (kct_arg(2, &o2) <= 0) return 2;

    init_tables();
    jlen = load_file(inpath, jbuf, 1048576);
    if (jlen < 4) return 1;
    if ((jbuf[0] & 255) != 255 || (jbuf[1] & 255) != 216) return 1; /* SOI */

    i = 0; while (i < 4) { qhas[i] = 0; i++; }
    i = 0; while (i < 8) { h_has[i] = 0; i++; }
    got_sof = 0;
    got_sos = 0;
    j_dri = 0;
    ofd = -1;
    jpos = 2;

    while (jpos < jlen) {
        if ((jbuf[jpos] & 255) != 255) return 1;
        while (jpos < jlen && (jbuf[jpos] & 255) == 255) jpos++;
        if (jpos >= jlen) return 1;
        m = jbuf[jpos] & 255;
        jpos++;
        if (m == 217) break; /* EOI */
        if (m == 0 || m == 1 || (m >= 208 && m <= 215)) continue;
        if (jpos + 2 > jlen) return 1;
        mlen = rd16be(jpos);
        if (mlen < 2 || jpos + mlen > jlen) return 1;
        endp = jpos + mlen;
        p = jpos + 2;

        if (m == 219) { /* DQT */
            while (p < endp) {
                pq = (jbuf[p] >> 4) & 15;
                tq = jbuf[p] & 15;
                p++;
                if (tq > 3 || (pq != 0 && pq != 1)) return 1;
                if (pq == 0) {
                    if (p + 64 > endp) return 1;
                    i = 0;
                    while (i < 64) { qtab[tq * 64 + i] = jbuf[p + i] & 255; i++; }
                    p += 64;
                } else {
                    if (p + 128 > endp) return 1;
                    i = 0;
                    while (i < 64) { qtab[tq * 64 + i] = rd16be(p + i * 2); i++; }
                    p += 128;
                }
                qhas[tq] = 1;
            }
            jpos = endp;
        } else if (m == 196) { /* DHT */
            while (p < endp) {
                tc = (jbuf[p] >> 4) & 15;
                th = jbuf[p] & 15;
                p++;
                if (tc > 1 || th > 3 || p + 16 > endp) return 1;
                tid = tc * 4 + th;
                tot = 0;
                i = 1;
                while (i <= 16) {
                    h_cnt[tid * 17 + i] = jbuf[p + i - 1] & 255;
                    tot += h_cnt[tid * 17 + i];
                    i++;
                }
                p += 16;
                if (tot > 256 || p + tot > endp) return 1;
                i = 0;
                while (i < tot) {
                    h_sym[tid * 256 + i] = jbuf[p + i] & 255;
                    i++;
                }
                p += tot;
                h_has[tid] = 1;
            }
            jpos = endp;
        } else if (m == 221) { /* DRI */
            if (mlen != 4) return 1;
            j_dri = rd16be(p);
            jpos = endp;
        } else if (m == 192 || m == 193 || m == 194) { /* SOF0, SOF1, SOF2 */
            if (got_sof || mlen < 11) return 1;
            if ((jbuf[p] & 255) != 8) return 1; /* 8-bit only */
            j_h = rd16be(p + 1);
            j_w = rd16be(p + 3);
            j_ncomp = jbuf[p + 5] & 255;
            if (j_w < 1 || j_w > 4096 || j_h < 1 || j_h > 4096) return 1;
            if (j_ncomp != 1 && j_ncomp != 3) return 1;
            if (mlen != 8 + j_ncomp * 3) return 1;
            j_prog = 0;
            if (m == 194) j_prog = 1;
            j_hmax = 1; j_vmax = 1;
            i = 0;
            while (i < j_ncomp) {
                c_id[i] = jbuf[p + 6 + i * 3] & 255;
                c_hs[i] = (jbuf[p + 7 + i * 3] >> 4) & 15;
                c_vs[i] = jbuf[p + 7 + i * 3] & 15;
                c_qt[i] = jbuf[p + 8 + i * 3] & 255;
                if (c_hs[i] < 1 || c_hs[i] > 2 || c_vs[i] < 1 || c_vs[i] > 2) return 1;
                if (c_qt[i] > 3) return 1;
                if (c_hs[i] > j_hmax) j_hmax = c_hs[i];
                if (c_vs[i] > j_vmax) j_vmax = c_vs[i];
                i++;
            }
            if (j_ncomp == 3 && (c_hs[1] != 1 || c_vs[1] != 1 || c_hs[2] != 1 || c_vs[2] != 1)) return 1;
            mw = j_hmax * 8;
            mh = j_vmax * 8;
            mcu_w = (j_w + mw - 1) / mw;
            mcu_h = (j_h + mh - 1) / mh;
            if (j_prog) {
                total_blks = 0;
                i = 0;
                while (i < j_ncomp) {
                    c_bw[i] = mcu_w * c_hs[i];
                    c_bh[i] = mcu_h * c_vs[i];
                    c_blk_off[i] = total_blks;
                    total_blks += c_bw[i] * c_bh[i];
                    i++;
                }
                if (total_blks > 16384) return 1;
                i = 0;
                while (i < total_blks * 64) { pcoef[i] = 0; i++; }
            }
            got_sof = 1;
            jpos = endp;
        } else if (m >= 195 && m <= 207) {
            /* Unsupported SOF (lossless, arithmetic, differential, etc.) */
            return 1;
        } else if (m == 218) { /* SOS */
            if (!got_sof) return 1;
            ns = jbuf[p] & 255;
            if (ns < 1 || ns > j_ncomp || mlen != 6 + ns * 2) return 1;
            p++;
            i = 0;
            while (i < ns) {
                k = jbuf[p] & 255;
                ci = -1;
                if (k == c_id[0]) ci = 0;
                else if (j_ncomp == 3 && k == c_id[1]) ci = 1;
                else if (j_ncomp == 3 && k == c_id[2]) ci = 2;
                if (ci < 0) return 1;
                sc[i] = ci;
                c_dc[ci] = (jbuf[p + 1] >> 4) & 15;
                c_ac[ci] = jbuf[p + 1] & 15;
                if (c_dc[ci] > 3 || c_ac[ci] > 3) return 1;
                if (!qhas[c_qt[ci]]) return 1;
                p += 2;
                i++;
            }
            ss = jbuf[p] & 255;
            se = jbuf[p + 1] & 255;
            ah = (jbuf[p + 2] >> 4) & 15;
            al = jbuf[p + 2] & 15;
            if (ss > se || se > 63) return 1;
            jpos = endp;

            bbuf = 0; bcnt = 0; berr = 0; eobrun = 0;
            c_pred[0] = 0; c_pred[1] = 0; c_pred[2] = 0;
            rst_cnt = j_dri;
            got_sos = 1;

            if (!j_prog) {
                /* Baseline / Extended sequential: decode MCU-row by MCU-row and stream PPM */
                if (ns != j_ncomp) return 1;
                hlen = put_s(hdr_buf, 0, "P6\n");
                hlen = put_n(hdr_buf, hlen, j_w);
                hdr_buf[hlen] = 32; hlen++;
                hlen = put_n(hdr_buf, hlen, j_h);
                hlen = put_s(hdr_buf, hlen, "\n255\n");
                ofd = sys_open(outpath, 577, 420);
                if (ofd < 0) return 1;
                if (write_loop(ofd, hdr_buf, hlen) < 0) { sys_close(ofd); return 1; }

                my = 0;
                while (my < mcu_h) {
                    mx = 0;
                    while (mx < mcu_w) {
                        bidx = 0;
                        i = 0;
                        while (i < j_ncomp) {
                            by = 0;
                            while (by < c_vs[i]) {
                                bx = 0;
                                while (bx < c_hs[i]) {
                                    if (decode_block_seq(i, tmp_blk) < 0) {
                                        sys_close(ofd);
                                        return 1;
                                    }
                                    idct_8x8(tmp_blk, mcu_blk + bidx * 64);
                                    bidx++;
                                    bx++;
                                }
                                by++;
                            }
                            i++;
                        }
                        render_mcu_to_strip(mx, mw, mh);
                        if (j_dri > 0) {
                            rst_cnt--;
                            if (rst_cnt == 0 && (mx + 1 < mcu_w || my + 1 < mcu_h)) {
                                if (skip_rst_marker() < 0) { sys_close(ofd); return 1; }
                                rst_cnt = j_dri;
                            }
                        }
                        mx++;
                    }
                    rows = mh;
                    if (my * mh + rows > j_h) rows = j_h - my * mh;
                    if (write_loop(ofd, strip, rows * j_w * 3) < 0) { sys_close(ofd); return 1; }
                    my++;
                }
                sys_close(ofd);
                return 0;
            } else {
                /* Progressive scan into pcoef */
                if (ns == 1) {
                    ci = sc[0];
                    /* Single-component scans omit the interleaved edge padding.
                     * c_bw remains the stride of the padded coefficient grid. */
                    scan_cols = (j_w * c_hs[ci] + mw - 1) / mw;
                    scan_rows = (j_h * c_vs[ci] + mh - 1) / mh;
                    by = 0;
                    while (by < scan_rows) {
                        bx = 0;
                        while (bx < scan_cols) {
                            boff = (c_blk_off[ci] + by * c_bw[ci] + bx) * 64;
                            if (ss == 0 && se == 0) {
                                if (ah == 0) { if (prog_dc_first(ci, boff, al) < 0) return 1; }
                                else { if (prog_dc_refine(boff, al) < 0) return 1; }
                            } else {
                                if (ah == 0) { if (prog_ac_first(ci, boff, ss, se, al) < 0) return 1; }
                                else { if (prog_ac_refine(ci, boff, ss, se, al) < 0) return 1; }
                            }
                            if (j_dri > 0) {
                                rst_cnt--;
                                if (rst_cnt == 0 && (bx + 1 < scan_cols || by + 1 < scan_rows)) {
                                    if (skip_rst_marker() < 0) return 1;
                                    rst_cnt = j_dri;
                                }
                            }
                            bx++;
                        }
                        by++;
                    }
                } else {
                    /* Interleaved progressive DC scan */
                    if (ss != 0 || se != 0) return 1;
                    my = 0;
                    while (my < mcu_h) {
                        mx = 0;
                        while (mx < mcu_w) {
                            i = 0;
                            while (i < ns) {
                                ci = sc[i];
                                by = 0;
                                while (by < c_vs[ci]) {
                                    bx = 0;
                                    while (bx < c_hs[ci]) {
                                        boff = (c_blk_off[ci] + (my * c_vs[ci] + by) * c_bw[ci] + (mx * c_hs[ci] + bx)) * 64;
                                        if (ah == 0) { if (prog_dc_first(ci, boff, al) < 0) return 1; }
                                        else { if (prog_dc_refine(boff, al) < 0) return 1; }
                                        bx++;
                                    }
                                    by++;
                                }
                                i++;
                            }
                            if (j_dri > 0) {
                                rst_cnt--;
                                if (rst_cnt == 0 && (mx + 1 < mcu_w || my + 1 < mcu_h)) {
                                    if (skip_rst_marker() < 0) return 1;
                                    rst_cnt = j_dri;
                                }
                            }
                            mx++;
                        }
                        my++;
                    }
                }
                /* Advance to next marker after progressive scan */
                while (jpos < jlen) {
                    if ((jbuf[jpos] & 255) == 255) {
                        if (jpos + 1 < jlen && (jbuf[jpos + 1] & 255) == 0) {
                            jpos += 2;
                        } else {
                            break;
                        }
                    } else {
                        jpos++;
                    }
                }
            }
        } else {
            /* Skip APP0..APP15, COM, etc. */
            jpos = endp;
        }
    }

    if (!got_sof || !got_sos || !j_prog) return 1;

    /* Progressive output: IDCT + YCbCr->RGB MCU-row by MCU-row */
    hlen = put_s(hdr_buf, 0, "P6\n");
    hlen = put_n(hdr_buf, hlen, j_w);
    hdr_buf[hlen] = 32; hlen++;
    hlen = put_n(hdr_buf, hlen, j_h);
    hlen = put_s(hdr_buf, hlen, "\n255\n");
    ofd = sys_open(outpath, 577, 420);
    if (ofd < 0) return 1;
    if (write_loop(ofd, hdr_buf, hlen) < 0) { sys_close(ofd); return 1; }

    n_y = c_hs[0] * c_vs[0];
    my = 0;
    while (my < mcu_h) {
        mx = 0;
        while (mx < mcu_w) {
            bidx = 0;
            i = 0;
            while (i < j_ncomp) {
                qt = c_qt[i] * 64;
                by = 0;
                while (by < c_vs[i]) {
                    bx = 0;
                    while (bx < c_hs[i]) {
                        boff = (c_blk_off[i] + (my * c_vs[i] + by) * c_bw[i] + (mx * c_hs[i] + bx)) * 64;
                        k = 0;
                        while (k < 64) {
                            tmp_blk[zz[k]] = pcoef[boff + k] * qtab[qt + k];
                            k++;
                        }
                        idct_8x8(tmp_blk, mcu_blk + bidx * 64);
                        bidx++;
                        bx++;
                    }
                    by++;
                }
                i++;
            }
            render_mcu_to_strip(mx, mw, mh);
            mx++;
        }
        rows = mh;
        if (my * mh + rows > j_h) rows = j_h - my * mh;
        if (write_loop(ofd, strip, rows * j_w * 3) < 0) { sys_close(ofd); return 1; }
        my++;
    }
    sys_close(ofd);
    return 0;
}
