/* O018 caesar3 - Opus. Letters moved 3 places on (Caesar's shift), case kept; other bytes unchanged. */
long fn_caesar3(long x)
{
    long b;
    b = x & 255;
    if (b >= 65 && b <= 90) return (b - 65 + 3) % 26 + 65;
    if (b >= 97 && b <= 122) return (b - 97 + 3) % 26 + 97;
    return b;
}
