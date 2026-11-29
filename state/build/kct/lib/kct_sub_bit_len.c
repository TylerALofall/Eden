/* O026 bit_len - Opus. How many bits the byte's value needs (0 gives 0, 255 gives 8). */
long fn_bit_len(long x)
{
    long b;
    long n;
    b = x & 255;
    n = 0;
    while (b != 0) {
        n = n + 1;
        b = b >> 1;
    }
    return n;
}
