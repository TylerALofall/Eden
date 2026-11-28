/* ritchie - rotate left by one. BY: K3. */
long fn_ritchie(long x)
{
    long t;
    t = x >> 63;
    x = x << 1;
    x = x | t;
    return x;
}
