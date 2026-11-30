/* kct_png.c - Pure KCT C99 PNG-to-P6-PPM decoder.
 * Tool 1 of the Pixel Converter Work Order (2026-12-01).
 * Reuses kct/lib/kct_zip.c (kz_inflate_mem and kz_crc32).
 * Supports color types 0, 2, 3 (PLTE + tRNS), 4, 6; bit depths 1, 2, 4, 8, 16;
 * filters None/Sub/Up/Average/Paeth; interlace None and Adam7;
 * alpha compositing onto white: out = (c*a + 255*(255-a) + 127) / 255.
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
#include "kct_zip.c"

char inpath[4096];
char outpath[4096];
char png_buf[1048576];
char idat_buf[1048576];
char raw_buf[1048576];
char out_img[1048576];
char prev_row[32768];
char cur_row[32768];
char out_row[12288];
char hdr_buf[64];

long pal_r[256];
long pal_g[256];
long pal_b[256];
long pal_a[256];
long pal_n;
long trns_has;
long trns_r;
long trns_g;
long trns_b;

long p_w;
long p_h;
long p_depth;
long p_ctype;
long p_inter;

long a7_x0[7];
long a7_y0[7];
long a7_dx[7];
long a7_dy[7];

long be32(char *b, long p)
{
    long v;
    v = ((b[p] & 255) << 24) | ((b[p + 1] & 255) << 16) | ((b[p + 2] & 255) << 8) | (b[p + 3] & 255);
    return v;
}

long be16(char *b, long p)
{
    return ((b[p] & 255) << 8) | (b[p + 1] & 255);
}

long adler32(char *b, long n)
{
    long s1;
    long s2;
    long i;
    s1 = 1;
    s2 = 0;
    i = 0;
    while (i < n) {
        s1 = s1 + (b[i] & 255);
        if (s1 >= 65521) s1 -= 65521;
        s2 = s2 + s1;
        if (s2 >= 65521) s2 -= 65521;
        i++;
    }
    return (s2 << 16) | s1;
}

long abs_val(long v)
{
    if (v < 0) return 0 - v;
    return v;
}

long paeth(long a, long b, long c)
{
    long p;
    long pa;
    long pb;
    long pc;
    p = a + b - c;
    pa = abs_val(p - a);
    pb = abs_val(p - b);
    pc = abs_val(p - c);
    if (pa <= pb && pa <= pc) return a;
    if (pb <= pc) return b;
    return c;
}

long blend_white(long c, long a)
{
    if (a >= 255) return c;
    if (a <= 0) return 255;
    return (c * a + 255 * (255 - a) + 127) / 255;
}

long put_s(char *d, long o, char *s)
{
    long i;
    i = 0;
    while (s[i] != 0) {
        d[o] = s[i];
        o++;
        i++;
    }
    return o;
}

long put_n(char *d, long o, long v)
{
    char t[24];
    long n;
    if (v == 0) {
        d[o] = 48;
        return o + 1;
    }
    n = 0;
    while (v > 0) {
        t[n] = 48 + (v % 10);
        v = v / 10;
        n++;
    }
    while (n > 0) {
        n--;
        d[o] = t[n];
        o++;
    }
    return o;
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

long chan_count(long ctype)
{
    if (ctype == 0) return 1;
    if (ctype == 2) return 3;
    if (ctype == 3) return 1;
    if (ctype == 4) return 2;
    if (ctype == 6) return 4;
    return 0;
}

long valid_depth(long ctype, long d)
{
    if (ctype == 0) {
        if (d == 1 || d == 2 || d == 4 || d == 8 || d == 16) return 1;
        return 0;
    }
    if (ctype == 2 || ctype == 4 || ctype == 6) {
        if (d == 8 || d == 16) return 1;
        return 0;
    }
    if (ctype == 3) {
        if (d == 1 || d == 2 || d == 4 || d == 8) return 1;
        return 0;
    }
    return 0;
}

long unfilter_row(long ftype, long rbytes, long bpp, long has_prev)
{
    long i;
    long a;
    long b;
    long c;
    long x;
    if (ftype == 0) return 0;
    if (ftype < 0 || ftype > 4) return -1;
    i = 0;
    while (i < rbytes) {
        x = cur_row[i] & 255;
        if (i >= bpp) a = cur_row[i - bpp] & 255;
        else a = 0;
        if (has_prev) b = prev_row[i] & 255;
        else b = 0;
        if (has_prev && i >= bpp) c = prev_row[i - bpp] & 255;
        else c = 0;
        if (ftype == 1) x = (x + a) & 255;
        else if (ftype == 2) x = (x + b) & 255;
        else if (ftype == 3) x = (x + ((a + b) >> 1)) & 255;
        else x = (x + paeth(a, b, c)) & 255;
        cur_row[i] = x;
        i++;
    }
    return 0;
}

long get_subbyte(char *row, long px, long depth)
{
    long b;
    long sh;
    if (depth == 8) return row[px] & 255;
    if (depth == 4) {
        b = row[px >> 1] & 255;
        if ((px & 1) == 0) return (b >> 4) & 15;
        return b & 15;
    }
    if (depth == 2) {
        b = row[px >> 2] & 255;
        sh = (3 - (px & 3)) * 2;
        return (b >> sh) & 3;
    }
    b = row[px >> 3] & 255;
    sh = 7 - (px & 7);
    return (b >> sh) & 1;
}

long scale_gray(long v, long depth)
{
    if (depth == 1) return v * 255;
    if (depth == 2) return v * 85;
    if (depth == 4) return v * 17;
    return v;
}

long decode_pixel(char *row, long px, long *rr, long *gg, long *bb)
{
    long v;
    long r;
    long g;
    long b;
    long a;
    long off;
    long s0;
    long s1;
    long s2;

    a = 255;
    if (p_ctype == 0) {
        if (p_depth == 16) {
            off = px * 2;
            s0 = be16(row, off);
            v = row[off] & 255;
            if (trns_has && s0 == trns_r) a = 0;
        } else {
            s0 = get_subbyte(row, px, p_depth);
            v = scale_gray(s0, p_depth);
            if (trns_has && s0 == trns_r) a = 0;
        }
        r = v; g = v; b = v;
    } else if (p_ctype == 2) {
        if (p_depth == 16) {
            off = px * 6;
            s0 = be16(row, off);
            s1 = be16(row, off + 2);
            s2 = be16(row, off + 4);
            r = row[off] & 255;
            g = row[off + 2] & 255;
            b = row[off + 4] & 255;
            if (trns_has && s0 == trns_r && s1 == trns_g && s2 == trns_b) a = 0;
        } else {
            off = px * 3;
            r = row[off] & 255;
            g = row[off + 1] & 255;
            b = row[off + 2] & 255;
            if (trns_has && r == trns_r && g == trns_g && b == trns_b) a = 0;
        }
    } else if (p_ctype == 3) {
        v = get_subbyte(row, px, p_depth);
        if (v < 0 || v >= pal_n) return -1;
        r = pal_r[v];
        g = pal_g[v];
        b = pal_b[v];
        a = pal_a[v];
    } else if (p_ctype == 4) {
        if (p_depth == 16) {
            off = px * 4;
            v = row[off] & 255;
            a = row[off + 2] & 255;
        } else {
            off = px * 2;
            v = row[off] & 255;
            a = row[off + 1] & 255;
        }
        r = v; g = v; b = v;
    } else {
        if (p_depth == 16) {
            off = px * 8;
            r = row[off] & 255;
            g = row[off + 2] & 255;
            b = row[off + 4] & 255;
            a = row[off + 6] & 255;
        } else {
            off = px * 4;
            r = row[off] & 255;
            g = row[off + 1] & 255;
            b = row[off + 2] & 255;
            a = row[off + 3] & 255;
        }
    }
    *rr = blend_white(r, a);
    *gg = blend_white(g, a);
    *bb = blend_white(b, a);
    return 0;
}

long main(void)
{
    struct kct_obj o1;
    struct kct_obj o2;
    long flen;
    long pos;
    long clen;
    long ctype_tag;
    long crc_exp;
    long crc_got;
    long got_ihdr;
    long got_plte;
    long got_iend;
    long idat_len;
    long cmf;
    long flg;
    long raw_len;
    long adl_exp;
    long adl_got;
    long ch;
    long bpp;
    long rbytes;
    long rpos;
    long y;
    long x;
    long ftype;
    long rr;
    long gg;
    long bb;
    long k;
    long p;
    long pw;
    long ph;
    long dx;
    long dy;
    long x0;
    long y0;
    long dst_off;
    long hlen;
    long ofd;

    if (kct_argc() != 3) return 2;
    o1.base = inpath; o1.cap = 4096;
    if (kct_arg(1, &o1) <= 0) return 2;
    o2.base = outpath; o2.cap = 4096;
    if (kct_arg(2, &o2) <= 0) return 2;

    flen = kz_load(inpath, png_buf, 1048576);
    if (flen < 33) return 1;

    /* Check 8-byte PNG signature */
    if ((png_buf[0] & 255) != 137 || (png_buf[1] & 255) != 80 ||
        (png_buf[2] & 255) != 78 || (png_buf[3] & 255) != 71 ||
        (png_buf[4] & 255) != 13 || (png_buf[5] & 255) != 10 ||
        (png_buf[6] & 255) != 26 || (png_buf[7] & 255) != 10) {
        return 1;
    }

    got_ihdr = 0;
    got_plte = 0;
    got_iend = 0;
    pal_n = 0;
    trns_has = 0;
    idat_len = 0;
    k = 0;
    while (k < 256) {
        pal_a[k] = 255;
        k++;
    }

    pos = 8;
    while (pos < flen) {
        if (pos + 12 > flen) return 1;
        clen = be32(png_buf, pos);
        if (clen < 0 || pos + 12 + clen > flen) return 1;
        ctype_tag = be32(png_buf, pos + 4);
        crc_exp = be32(png_buf, pos + 8 + clen);
        crc_got = kz_crc32(png_buf + pos + 4, 4 + clen);
        if (crc_got != crc_exp) return 1;

        if (ctype_tag == 0x49484452) { /* IHDR */
            if (got_ihdr || clen != 13) return 1;
            p_w = be32(png_buf, pos + 8);
            p_h = be32(png_buf, pos + 12);
            p_depth = png_buf[pos + 16] & 255;
            p_ctype = png_buf[pos + 17] & 255;
            if ((png_buf[pos + 18] & 255) != 0) return 1;
            if ((png_buf[pos + 19] & 255) != 0) return 1;
            p_inter = png_buf[pos + 20] & 255;
            if (p_w < 1 || p_w > 4096 || p_h < 1 || p_h > 4096) return 1;
            if (!valid_depth(p_ctype, p_depth)) return 1;
            if (p_inter != 0 && p_inter != 1) return 1;
            got_ihdr = 1;
        } else if (ctype_tag == 0x504c5445) { /* PLTE */
            if (!got_ihdr || got_plte || clen == 0 || (clen % 3) != 0 || clen > 768) return 1;
            pal_n = clen / 3;
            k = 0;
            while (k < pal_n) {
                pal_r[k] = png_buf[pos + 8 + k * 3] & 255;
                pal_g[k] = png_buf[pos + 8 + k * 3 + 1] & 255;
                pal_b[k] = png_buf[pos + 8 + k * 3 + 2] & 255;
                k++;
            }
            got_plte = 1;
        } else if (ctype_tag == 0x74524e53) { /* tRNS */
            if (!got_ihdr) return 1;
            if (p_ctype == 3) {
                if (!got_plte || clen > pal_n) return 1;
                k = 0;
                while (k < clen) {
                    pal_a[k] = png_buf[pos + 8 + k] & 255;
                    k++;
                }
            } else if (p_ctype == 0) {
                if (clen != 2) return 1;
                trns_r = be16(png_buf, pos + 8);
                trns_has = 1;
            } else if (p_ctype == 2) {
                if (clen != 6) return 1;
                trns_r = be16(png_buf, pos + 8);
                trns_g = be16(png_buf, pos + 10);
                trns_b = be16(png_buf, pos + 12);
                trns_has = 1;
            } else {
                return 1;
            }
        } else if (ctype_tag == 0x49444154) { /* IDAT */
            if (!got_ihdr) return 1;
            if (idat_len + clen > 1048576) return 1;
            k = 0;
            while (k < clen) {
                idat_buf[idat_len + k] = png_buf[pos + 8 + k];
                k++;
            }
            idat_len += clen;
        } else if (ctype_tag == 0x49454e44) { /* IEND */
            if (!got_ihdr || clen != 0) return 1;
            got_iend = 1;
            pos += 12 + clen;
            break;
        } else {
            /* Ancillary chunks have bit 5 set in first byte; refuse unknown critical chunks */
            if (((png_buf[pos + 4] & 255) & 32) == 0) return 1;
        }
        pos += 12 + clen;
    }

    if (!got_ihdr || !got_iend || idat_len < 6) return 1;
    if (p_ctype == 3 && !got_plte) return 1;

    /* Zlib header + inflate + Adler-32 */
    cmf = idat_buf[0] & 255;
    flg = idat_buf[1] & 255;
    if ((cmf & 15) != 8 || ((cmf >> 4) & 15) > 7) return 1;
    if (((cmf * 256 + flg) % 31) != 0) return 1;
    if ((flg & 32) != 0) return 1;

    raw_len = kz_inflate_mem(idat_buf, 2, idat_len - 4, raw_buf, 1048576);
    if (raw_len < 0) return 1;
    adl_exp = be32(idat_buf, idat_len - 4);
    adl_got = adler32(raw_buf, raw_len);
    if (adl_got != adl_exp) return 1;

    ch = chan_count(p_ctype);
    bpp = (ch * p_depth + 7) / 8;

    hlen = put_s(hdr_buf, 0, "P6\n");
    hlen = put_n(hdr_buf, hlen, p_w);
    hdr_buf[hlen] = 32; hlen++;
    hlen = put_n(hdr_buf, hlen, p_h);
    hlen = put_s(hdr_buf, hlen, "\n255\n");

    if (p_inter == 0) {
        rbytes = (p_w * ch * p_depth + 7) / 8;
        if (rbytes > 32768) return 1;
        if (raw_len != p_h * (1 + rbytes)) return 1;

        ofd = sys_open(outpath, 577, 420);
        if (ofd < 0) return 1;
        if (write_loop(ofd, hdr_buf, hlen) < 0) {
            sys_close(ofd);
            return 1;
        }
        rpos = 0;
        y = 0;
        while (y < p_h) {
            ftype = raw_buf[rpos] & 255;
            rpos++;
            k = 0;
            while (k < rbytes) {
                cur_row[k] = raw_buf[rpos + k];
                k++;
            }
            rpos += rbytes;
            if (unfilter_row(ftype, rbytes, bpp, y > 0) < 0) {
                sys_close(ofd);
                return 1;
            }
            x = 0;
            while (x < p_w) {
                if (decode_pixel(cur_row, x, &rr, &gg, &bb) < 0) {
                    sys_close(ofd);
                    return 1;
                }
                out_row[x * 3] = rr;
                out_row[x * 3 + 1] = gg;
                out_row[x * 3 + 2] = bb;
                x++;
            }
            if (write_loop(ofd, out_row, p_w * 3) < 0) {
                sys_close(ofd);
                return 1;
            }
            k = 0;
            while (k < rbytes) {
                prev_row[k] = cur_row[k];
                k++;
            }
            y++;
        }
        sys_close(ofd);
        return 0;
    }

    /* Adam7 interlaced */
    if (p_w * p_h * 3 > 1048576) return 1;
    a7_x0[0] = 0; a7_x0[1] = 4; a7_x0[2] = 0; a7_x0[3] = 2; a7_x0[4] = 0; a7_x0[5] = 1; a7_x0[6] = 0;
    a7_y0[0] = 0; a7_y0[1] = 0; a7_y0[2] = 4; a7_y0[3] = 0; a7_y0[4] = 2; a7_y0[5] = 0; a7_y0[6] = 1;
    a7_dx[0] = 8; a7_dx[1] = 8; a7_dx[2] = 4; a7_dx[3] = 4; a7_dx[4] = 2; a7_dx[5] = 2; a7_dx[6] = 1;
    a7_dy[0] = 8; a7_dy[1] = 8; a7_dy[2] = 8; a7_dy[3] = 4; a7_dy[4] = 4; a7_dy[5] = 2; a7_dy[6] = 2;

    rpos = 0;
    p = 0;
    while (p < 7) {
        x0 = a7_x0[p]; y0 = a7_y0[p];
        dx = a7_dx[p]; dy = a7_dy[p];
        if (p_w > x0) pw = (p_w - x0 + dx - 1) / dx;
        else pw = 0;
        if (p_h > y0) ph = (p_h - y0 + dy - 1) / dy;
        else ph = 0;
        if (pw > 0 && ph > 0) {
            rbytes = (pw * ch * p_depth + 7) / 8;
            if (rbytes > 32768 || rpos + ph * (1 + rbytes) > raw_len) return 1;
            y = 0;
            while (y < ph) {
                ftype = raw_buf[rpos] & 255;
                rpos++;
                k = 0;
                while (k < rbytes) {
                    cur_row[k] = raw_buf[rpos + k];
                    k++;
                }
                rpos += rbytes;
                if (unfilter_row(ftype, rbytes, bpp, y > 0) < 0) return 1;
                x = 0;
                while (x < pw) {
                    if (decode_pixel(cur_row, x, &rr, &gg, &bb) < 0) return 1;
                    dst_off = ((y0 + y * dy) * p_w + (x0 + x * dx)) * 3;
                    out_img[dst_off] = rr;
                    out_img[dst_off + 1] = gg;
                    out_img[dst_off + 2] = bb;
                    x++;
                }
                k = 0;
                while (k < rbytes) {
                    prev_row[k] = cur_row[k];
                    k++;
                }
                y++;
            }
        }
        p++;
    }
    if (rpos != raw_len) return 1;

    ofd = sys_open(outpath, 577, 420);
    if (ofd < 0) return 1;
    if (write_loop(ofd, hdr_buf, hlen) < 0 || write_loop(ofd, out_img, p_w * p_h * 3) < 0) {
        sys_close(ofd);
        return 1;
    }
    sys_close(ofd);
    return 0;
}
