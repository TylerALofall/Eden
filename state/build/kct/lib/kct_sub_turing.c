/* turing - reverse the low byte. BY: K3. */
long fn_turing(long x)
{
    long r;
    long i;
    long v;
    v = x & 255;
    r = 0;
    i = 0;
    while (i < 8) { if ((v & (1 << i)) != 0) { r = r | (1 << (7 - i)); } i = i + 1; }
    return r;
}
