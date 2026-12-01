/* kct_gunzip.c - unpacks one gzip file (Claude, 2026-12-01; log 990: the big dictionary sits zipped, a copy is
 * unpacked when a run needs it).
 * Usage: kct_gunzip <absolute in.gz> <absolute out file>
 * The inflate is the zip library's own streaming one (kct/lib/kct_zip.c, kzs_inflate_stream) - nothing new decodes.
 * Format (RFC 1952): 10-byte header (1f 8b 08 FLG MTIME XFL OS), the optional parts FLG names, one raw deflate
 * stream, then CRC-32 and the unpacked size, little-endian.
 * Refuses (exit 1): not gzip, not deflate, reserved flag bits, more than one member, a stream that does not end
 * exactly before the trailer, a size or CRC-32 that differs from the trailer, an out file that already exists (it
 * never overwrites). exit 2: usage. Zero heap, zero float, no standard header.
 * ON EXIT 1 THE OUT FILE, IF IT WAS CREATED, IS INCOMPLETE AND MUST NOT BE USED: our system calls have no delete, so
 * a refused run can leave part of its output behind (measured: a stream with one byte changed left 89,194,496 bytes). */

struct kct_obj {
    char *base;
    long cap;
};

long sys_read(long fd, char *buf, long n);
long sys_write(long fd, char *buf, long n);
long sys_open(char *path, long flags, long mode);
long sys_close(long fd);

#include "kct_argc.c"
#include "kct_arg.c"
#include "kct_zip.c"

char in_path[4096];
char out_path[4096];
char gbuf[65536];
char tail8[8];

long rd_byte(long fd)
{
    char b[1];
    if (sys_read(fd, b, 1) != 1) return -1;
    return b[0] & 255;
}

long main(void)
{
    struct kct_obj o;
    long fd;
    long ofd;
    long r;
    long i;
    long fsize;
    long flg;
    long hlen;
    long b;
    long xlen;
    long csize;
    long isize;
    long tcrc;
    long final_crc;

    if (kct_argc() != 3) return 2;
    o.base = in_path; o.cap = 4096;
    if (kct_arg(1, &o) <= 0 || in_path[0] != 47) return 2;
    o.base = out_path; o.cap = 4096;
    if (kct_arg(2, &o) <= 0 || out_path[0] != 47) return 2;

    /* pass 1: the file's size and its last 8 bytes (there is no seek) */
    fd = sys_open(in_path, 0, 0);
    if (fd < 0) return 1;
    fsize = 0;
    while (1) {
        r = sys_read(fd, gbuf, 65536);
        if (r < 0) { sys_close(fd); return 1; }
        if (r == 0) break;
        i = 0;
        while (i < r) {
            tail8[(fsize + i) % 8] = gbuf[i];
            i++;
        }
        fsize = fsize + r;
    }
    sys_close(fd);
    if (fsize < 18) return 1;
    /* the trailer, oldest byte first: tail8[(fsize - 8 + k) % 8] */
    tcrc = 0;
    isize = 0;
    i = 3;
    while (i >= 0) {
        tcrc = tcrc * 256 + (tail8[(fsize - 8 + i) % 8] & 255);
        isize = isize * 256 + (tail8[(fsize - 4 + i) % 8] & 255);
        i--;
    }

    /* pass 2: the header */
    fd = sys_open(in_path, 0, 0);
    if (fd < 0) return 1;
    if (rd_byte(fd) != 31 || rd_byte(fd) != 139 || rd_byte(fd) != 8) { sys_close(fd); return 1; }
    flg = rd_byte(fd);
    if (flg < 0 || flg >= 32) { sys_close(fd); return 1; }
    i = 0;
    while (i < 6) { if (rd_byte(fd) < 0) { sys_close(fd); return 1; } i++; }
    hlen = 10;
    if (flg & 4) {
        b = rd_byte(fd);
        xlen = rd_byte(fd);
        if (b < 0 || xlen < 0) { sys_close(fd); return 1; }
        xlen = b + xlen * 256;
        hlen = hlen + 2 + xlen;
        while (xlen > 0) { if (rd_byte(fd) < 0) { sys_close(fd); return 1; } xlen--; }
    }
    if (flg & 8) {
        while (1) { b = rd_byte(fd); hlen++; if (b < 0) { sys_close(fd); return 1; } if (b == 0) break; }
    }
    if (flg & 16) {
        while (1) { b = rd_byte(fd); hlen++; if (b < 0) { sys_close(fd); return 1; } if (b == 0) break; }
    }
    if (flg & 2) {
        if (rd_byte(fd) < 0 || rd_byte(fd) < 0) { sys_close(fd); return 1; }
        hlen = hlen + 2;
    }
    csize = fsize - hlen - 8;
    if (csize <= 0) { sys_close(fd); return 1; }

    /* the out file: created new, never over an existing one (O_WRONLY | O_CREAT | O_EXCL) */
    ofd = sys_open(out_path, 193, 420);
    if (ofd < 0) { sys_close(fd); return 1; }

    kz_tables_init();
    kzs_omode = 2;
    kzs_ofd = ofd;
    kzs_omem = gbuf;
    kzs_ocap = 0;
    kzs_oexp = isize;
    kzs_otot = 0;
    kzs_ocrc = kzs_u32max();
    kzs_obuf_len = 0;
    if (kzs_inflate_stream(fd, csize, isize) < 0) { sys_close(fd); sys_close(ofd); return 1; }
    if (kzs_out_flush() < 0) { sys_close(fd); sys_close(ofd); return 1; }
    sys_close(fd);
    sys_close(ofd);
    final_crc = (kzs_ocrc ^ kzs_u32max()) & kzs_u32max();
    if (final_crc != tcrc) return 1;
    if (kzs_otot != isize) return 1;
    return 0;
}
