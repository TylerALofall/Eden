/* KCT ATOM VAULT | kct_bputc | 7-bit clean, no include, no call, no syscall, m2 + C99 dual-safe */

/*
 * Zero-heap bare-metal replacement for fputc into a bounded byte buffer.
 * meta[0] = capacity, meta[1] = read cursor (pos), meta[2] = valid length (len).
 * Writes (ch & 255) at buf[meta[2]] and increments meta[2]; returns byte or -1 if full.
 */

long kct_bputc(char *buf, unsigned long *meta, unsigned long ch)
{
    unsigned long cap;
    unsigned long len;
    unsigned long b;
    if (buf == 0) {
        return -1;
    }
    if (meta == 0) {
        return -1;
    }
    cap = meta[0];
    len = meta[2];
    if (len >= cap) {
        return -1;
    }
    b = ch & 255;
    buf[len] = b;
    meta[2] = len + 1;
    return b;
}
