long fn_pcm8_peak(long x)
{
    long d;
    d = (x & 255) - 128;
    if (d < 0) return 0 - d;
    return d;
}
