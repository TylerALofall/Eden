/* shannon - swap the nibbles of the low byte. BY: K3. */
long fn_shannon(long x)
{
    long hi;
    long lo;
    hi = (x & 240) >> 4;
    lo = x & 15;
    return hi | (lo << 4);
}
