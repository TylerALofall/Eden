/* O027 ctz8 - Opus. Trailing zero bits of the byte (0 gives 8). */
long fn_ctz8(long x)
{
    long b;
    long n;
    b = x & 255;
    if (b == 0) return 8;
    n = 0;
    while ((b & 1) == 0) {
        n = n + 1;
        b = b >> 1;
    }
    return n;
}
