long fn_pcm8_energy(long x)
{
    long d;
    d = (x & 255) - 128;
    return d * d;
}
