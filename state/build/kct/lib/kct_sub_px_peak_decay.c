long fn_px_peak_decay(long x)
{
    long current;
    long carry;
    current = (x >> 8) & 255;
    carry = ((x & 255) * 3) >> 2;
    if (current > carry) return current;
    return carry;
}
