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

char zbuf[524288];
char obuf[524288];
char zpath[1024];
char odir[1024];
char nbuf[1024];
char pbuf[1024];
char lbuf[2048];

long put_str(char *dst, long at, char *s)
{
    long i;
    i = 0;
    while (s[i] != 0) {
        dst[at] = s[i];
        at++;
        i++;
    }
    return at;
}

long put_num(char *dst, long at, long v)
{
    char tmp[32];
    long n;
    if (v == 0) {
        dst[at] = 48;
        return at + 1;
    }
    if (v < 0) {
        dst[at] = 45;
        at++;
        v = 0 - v;
    }
    n = 0;
    while (v > 0) {
        tmp[n] = 48 + (v % 10);
        v = v / 10;
        n++;
    }
    while (n > 0) {
        n--;
        dst[at] = tmp[n];
        at++;
    }
    return at;
}

long write_all(char *path, char *buf, long len)
{
    long fd;
    long w;
    fd = sys_open(path, 577, 420);
    if (fd < 0) return -1;
    if (len > 0) {
        w = sys_write(fd, buf, len);
        if (w != len) {
            sys_close(fd);
            return -1;
        }
    }
    sys_close(fd);
    return 0;
}

long main(void)
{
    struct kct_obj o1;
    struct kct_obj o2;
    long argc;
    long zl;
    long cnt;
    long i;
    long nl;
    long gl;
    long o;
    long mfd;
    long corrupted_ok;
    long toobig_ok;
    long badzip_ok;
    long cd;
    long method;
    long csize;
    long lho;
    long data;
    long saved;

    argc = kct_argc();
    if (argc < 3) return 2;
    o1.base = zpath;
    o1.cap = 1024;
    if (kct_arg(1, &o1) < 0) return 2;
    o2.base = odir;
    o2.cap = 1024;
    if (kct_arg(2, &o2) < 0) return 2;

    zl = kz_load(zpath, zbuf, 524288);
    if (zl < 0) return 3;
    cnt = kz_count(zbuf, zl);
    if (cnt < 0) return 4;

    o = put_str(pbuf, 0, odir);
    o = put_str(pbuf, o, "/INDEX.txt");
    pbuf[o] = 0;
    mfd = sys_open(pbuf, 577, 420);
    if (mfd < 0) return 5;

    corrupted_ok = 0;
    toobig_ok = 0;
    i = 0;
    while (i < cnt) {
        nl = kz_name(zbuf, zl, i, nbuf, 1024);
        if (nl < 0) {
            sys_close(mfd);
            return 6;
        }
        gl = kz_get(zbuf, zl, i, obuf, 524288);
        if (gl < 0) {
            sys_close(mfd);
            return 7;
        }
        o = put_num(lbuf, 0, i);
        lbuf[o] = 32; o++;
        o = put_num(lbuf, o, gl);
        lbuf[o] = 32; o++;
        o = put_str(lbuf, o, nbuf);
        lbuf[o] = 10; o++;
        sys_write(mfd, lbuf, o);

        if (nl > 0 && nbuf[nl - 1] != 47) {
            o = put_str(pbuf, 0, odir);
            o = put_str(pbuf, o, "/entry_");
            o = put_num(pbuf, o, i);
            o = put_str(pbuf, o, ".bin");
            pbuf[o] = 0;
            if (write_all(pbuf, obuf, gl) < 0) {
                sys_close(mfd);
                return 8;
            }
            if (gl > 1 && toobig_ok == 0) {
                if (kz_get(zbuf, zl, i, obuf, 1) == -2) toobig_ok = 1;
            }
            if (gl > 4 && corrupted_ok == 0) {
                cd = kz_find_cd(zbuf, zl, i, 0);
                method = kz_rd16(zbuf, cd + 10);
                csize = kz_rd32(zbuf, cd + 20);
                lho = kz_rd32(zbuf, cd + 42);
                data = lho + 30 + kz_rd16(zbuf, lho + 26) + kz_rd16(zbuf, lho + 28);
                if (method == 0 && csize > 0) {
                    saved = zbuf[data];
                    zbuf[data] = saved ^ 1;
                    if (kz_get(zbuf, zl, i, obuf, 524288) == -1) corrupted_ok = 1;
                    zbuf[data] = saved;
                }
                if (method == 8 && csize > 4) {
                    saved = zbuf[data + csize - 2];
                    zbuf[data + csize - 2] = saved ^ 1;
                    if (kz_get(zbuf, zl, i, obuf, 524288) == -1) corrupted_ok = 1;
                    zbuf[data + csize - 2] = saved;
                }
            }
        }
        i++;
    }
    sys_close(mfd);

    badzip_ok = 0;
    lbuf[0] = 65; lbuf[1] = 66; lbuf[2] = 67;
    if (kz_count(lbuf, 3) == -1) badzip_ok = 1;

    if (badzip_ok == 0) return 9;
    if (toobig_ok == 0) return 10;
    if (corrupted_ok == 0) return 11;
    return 0;
}
