/* O023 inv_mod256 - Opus. The byte's multiplicative inverse modulo 256 (odd bytes only); an even byte gives -1. */
long fn_inv_mod256(long x)
{
    long b;
    long k;
    b = x & 255;
    if ((b & 1) == 0) return -1;
    k = 1;
    while (k < 256) {
        if (((b * k) & 255) == 1) return k;
        k = k + 1;
    }
    return -1;
}
