/* O009 rot13 - Opus. Letters turned 13 places round the alphabet, case kept; every other byte unchanged. */
long fn_rot13(long x)
{
    long b;
    b = x & 255;
    if (b >= 65 && b <= 90) return (b - 65 + 13) % 26 + 65;
    if (b >= 97 && b <= 122) return (b - 97 + 13) % 26 + 97;
    return b;
}
