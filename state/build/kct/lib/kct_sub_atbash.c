/* O019 atbash - Opus. The alphabet mirrored (A<->Z, b<->y), case kept; other bytes unchanged. */
long fn_atbash(long x)
{
    long b;
    b = x & 255;
    if (b >= 65 && b <= 90) return 155 - b;
    if (b >= 97 && b <= 122) return 219 - b;
    return b;
}
