/* KCT ATOM VAULT | kct_bgetc | 7-bit clean, no include, no call, no syscall, m2 + C99 dual-safe */

/*
 * Zero-heap bare-metal replacement for fgetc over a bounded byte buffer.
 * meta[0] = capacity, meta[1] = read cursor (pos), meta[2] = valid length (len).
 * Returns next unsigned byte (0..255) and advances meta[1], or -1 on EOF/invalid.
 */

long kct_bgetc(char *buf, unsigned long *meta)
{
    unsigned long pos;
    unsigned long len;
    unsigned long b;
    if (buf == 0) {
        return -1;
    }
    if (meta == 0) {
        return -1;
    }
    pos = meta[1];
    len = meta[2];
    if (len > meta[0]) {
        return -1;
    }
    if (pos >= len) {
        return -1;
    }
    b = buf[pos];
    b = b & 255;
    meta[1] = pos + 1;
    return b;
}
