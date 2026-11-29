long fn_pcm8_to_s16(long x)
{
    return ((x & 255) - 128) * 256;
}
