/* lovelace - odd parity of the low byte. BY: K3. */
long fn_lovelace(long x)
{
    long b;
    long p;
    b = x & 255;
    p = 0;
    while (b != 0) { p = p ^ (b & 1); b = b >> 1; }
    return p;
}
