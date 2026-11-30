/* kct_fit100.c - Pure KCT C99 streaming P6 PPM area-weighted 100x100 card resizer.
 * Tool 3 of the Pixel Converter Work Order (2026-12-01).
 * Reads input row by row (never holds a 4096x4096 image whole).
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
char rbuf[65536];
long rfd;
long rpos;
long rlen;
long reof;

char rowbuf[12288];
long row_r[100];
long row_g[100];
long row_b[100];
long acc_r[10000];
long acc_g[10000];
long acc_b[10000];
char outcard[30015];

long str_eq(char *a, char *b)
{
    long i;
    i = 0;
    while (a[i] != 0 && b[i] != 0) {
        if (a[i] != b[i]) return 0;
        i++;
    }
    if (a[i] != b[i]) return 0;
    return 1;
}

long r_getc(void)
{
    long n;
    if (rpos >= rlen) {
        if (reof) return -1;
        n = sys_read(rfd, rbuf, 65536);
        if (n <= 0) {
            reof = 1;
            return -1;
        }
        rpos = 0;
        rlen = n;
    }
    n = rbuf[rpos] & 255;
    rpos++;
    return n;
}

long r_read_exact(char *dst, long need)
{
    long got;
    long avail;
    long take;
    long k;
    long n;
    got = 0;
    while (got < need) {
        if (rpos >= rlen) {
            if (reof) return -1;
            n = sys_read(rfd, rbuf, 65536);
            if (n <= 0) {
                reof = 1;
                return -1;
            }
            rpos = 0;
            rlen = n;
        }
        avail = rlen - rpos;
        take = need - got;
        if (avail < take) take = avail;
        k = 0;
        while (k < take) {
            dst[got + k] = rbuf[rpos + k];
            k++;
        }
        got += take;
        rpos += take;
    }
    return 0;
}

long is_ws(long c)
{
    if (c == 32 || c == 9 || c == 10 || c == 13) return 1;
    return 0;
}

/* Read one unsigned decimal token, skipping whitespace and # comments.
 * Leaves the single terminating whitespace byte consumed. */
long read_ppm_int(long *out_val)
{
    long c;
    long v;
    long digits;
    c = r_getc();
    while (1) {
        if (c < 0) return -1;
        if (is_ws(c)) {
            c = r_getc();
        } else if (c == 35) {
            c = r_getc();
            while (c >= 0 && c != 10) c = r_getc();
            if (c < 0) return -1;
            c = r_getc();
        } else {
            break;
        }
    }
    v = 0;
    digits = 0;
    while (c >= 48 && c <= 57) {
        v = v * 10 + (c - 48);
        if (v > 1000000) return -1;
        digits++;
        c = r_getc();
    }
    if (digits == 0) return -1;
    if (c < 0) return -1;
    if (c == 35) {
        c = r_getc();
        while (c >= 0 && c != 10) c = r_getc();
        if (c < 0) return -1;
    } else if (!is_ws(c)) {
        return -1;
    }
    *out_val = v;
    return 0;
}

long write_all(char *path, char *buf, long len)
{
    long fd;
    long off;
    long w;
    fd = sys_open(path, 577, 420);
    if (fd < 0) return -1;
    off = 0;
    while (off < len) {
        w = sys_write(fd, buf + off, len - off);
        if (w <= 0) {
            sys_close(fd);
            return -1;
        }
        off += w;
    }
    sys_close(fd);
    return 0;
}

long main(void)
{
    struct kct_obj o1;
    struct kct_obj o2;
    long argc;
    long c1;
    long c2;
    long w;
    long h;
    long maxv;
    long wp;
    long hp;
    long left;
    long top;
    long sy;
    long sx;
    long ox;
    long oy;
    long oy0;
    long oy1;
    long ox0;
    long ox1;
    long a;
    long b;
    long ovx;
    long ovy;
    long idx;
    long denom;
    long half;
    long r;
    long g;
    long bl;
    long i;
    char *hdr;

    argc = kct_argc();
    if (argc != 3) return 2;
    o1.base = inpath;
    o1.cap = 4096;
    if (kct_arg(1, &o1) <= 0) return 2;
    o2.base = outpath;
    o2.cap = 4096;
    if (kct_arg(2, &o2) <= 0) return 2;
    if (str_eq(inpath, outpath)) return 1;

    rfd = sys_open(inpath, 0, 0);
    if (rfd < 0) return 1;
    rpos = 0;
    rlen = 0;
    reof = 0;

    c1 = r_getc();
    c2 = r_getc();
    if (c1 != 80 || c2 != 54) {
        sys_close(rfd);
        return 1;
    }
    if (read_ppm_int(&w) < 0 || read_ppm_int(&h) < 0 || read_ppm_int(&maxv) < 0) {
        sys_close(rfd);
        return 1;
    }
    if (w < 1 || w > 4096 || h < 1 || h > 4096 || maxv != 255) {
        sys_close(rfd);
        return 1;
    }

    if (w >= h) {
        wp = 100;
        hp = (h * 100 + w / 2) / w;
        if (hp < 1) hp = 1;
    } else {
        hp = 100;
        wp = (w * 100 + h / 2) / h;
        if (wp < 1) wp = 1;
    }
    left = (100 - wp) / 2;
    top = (100 - hp) / 2;

    i = 0;
    while (i < 10000) {
        acc_r[i] = 0;
        acc_g[i] = 0;
        acc_b[i] = 0;
        i++;
    }

    sy = 0;
    while (sy < h) {
        if (r_read_exact(rowbuf, w * 3) < 0) {
            sys_close(rfd);
            return 1;
        }
        ox = 0;
        while (ox < wp) {
            row_r[ox] = 0;
            row_g[ox] = 0;
            row_b[ox] = 0;
            ox++;
        }
        sx = 0;
        while (sx < w) {
            r = rowbuf[sx * 3] & 255;
            g = rowbuf[sx * 3 + 1] & 255;
            bl = rowbuf[sx * 3 + 2] & 255;
            ox0 = (sx * wp) / w;
            ox1 = ((sx + 1) * wp - 1) / w;
            ox = ox0;
            while (ox <= ox1) {
                a = sx * wp;
                if (ox * w > a) a = ox * w;
                b = (sx + 1) * wp;
                if ((ox + 1) * w < b) b = (ox + 1) * w;
                ovx = b - a;
                if (ovx > 0) {
                    row_r[ox] += r * ovx;
                    row_g[ox] += g * ovx;
                    row_b[ox] += bl * ovx;
                }
                ox++;
            }
            sx++;
        }
        oy0 = (sy * hp) / h;
        oy1 = ((sy + 1) * hp - 1) / h;
        oy = oy0;
        while (oy <= oy1) {
            a = sy * hp;
            if (oy * h > a) a = oy * h;
            b = (sy + 1) * hp;
            if ((oy + 1) * h < b) b = (oy + 1) * h;
            ovy = b - a;
            if (ovy > 0) {
                ox = 0;
                while (ox < wp) {
                    idx = oy * 100 + ox;
                    acc_r[idx] += row_r[ox] * ovy;
                    acc_g[idx] += row_g[ox] * ovy;
                    acc_b[idx] += row_b[ox] * ovy;
                    ox++;
                }
            }
            oy++;
        }
        sy++;
    }
    sys_close(rfd);

    hdr = "P6\n100 100\n255\n";
    i = 0;
    while (i < 15) {
        outcard[i] = hdr[i];
        i++;
    }
    i = 15;
    while (i < 30015) {
        outcard[i] = 255;
        i++;
    }

    denom = w * h;
    half = denom / 2;
    oy = 0;
    while (oy < hp) {
        ox = 0;
        while (ox < wp) {
            idx = oy * 100 + ox;
            r = (acc_r[idx] + half) / denom;
            g = (acc_g[idx] + half) / denom;
            bl = (acc_b[idx] + half) / denom;
            if (r > 255) r = 255;
            if (g > 255) g = 255;
            if (bl > 255) bl = 255;
            i = 15 + ((top + oy) * 100 + (left + ox)) * 3;
            outcard[i] = r;
            outcard[i + 1] = g;
            outcard[i + 2] = bl;
            ox++;
        }
        oy++;
    }

    if (write_all(outpath, outcard, 30015) < 0) return 1;
    return 0;
}
