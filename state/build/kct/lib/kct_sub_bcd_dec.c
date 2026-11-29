/* O022 bcd_dec - Opus. Packed binary-coded decimal to its value 0-99; a nibble over 9 gives -1. */
long fn_bcd_dec(long x)
{
    long hi;
    long lo;
    hi = (x & 255) >> 4;
    lo = x & 15;
    if (hi > 9 || lo > 9) return -1;
    return hi * 10 + lo;
}
