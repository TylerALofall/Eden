/* O028 lowbit - Opus. The byte's lowest set bit as a value (48 gives 16; 0 gives 0). */
long fn_lowbit(long x)
{
    long b;
    long m;
    b = x & 255;
    if (b == 0) return 0;
    m = 1;
    while ((b & m) == 0) m = m * 2;
    return m;
}
