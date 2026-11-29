/* O031 is_vowel - Opus. 1 for a, e, i, o, u in either case, else 0. */
long fn_is_vowel(long x)
{
    long b;
    b = x & 255;
    if (b >= 65 && b <= 90) b = b + 32;
    if (b == 97 || b == 101 || b == 105 || b == 111 || b == 117) return 1;
    return 0;
}
