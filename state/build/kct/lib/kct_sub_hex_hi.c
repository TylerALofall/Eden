/* O012 hex_hi - Opus. The byte's high four bits as a lower-case hex character (0-9, a-f). */
long fn_hex_hi(long x)
{
    long n;
    n = (x & 255) >> 4;
    if (n < 10) return 48 + n;
    return 87 + n;
}
