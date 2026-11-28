/* hopper - 1 iff the low byte is printable ASCII. BY: K3. */
long fn_hopper(long x)
{
    long b;
    b = x & 255;
    if (b >= 32) { if (b <= 126) { return 1; } }
    return 0;
}
