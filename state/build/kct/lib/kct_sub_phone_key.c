/* O030 phone_key - Opus. The telephone keypad key: digits themselves, ABC 2, DEF 3, GHI 4, JKL 5, MNO 6, PQRS 7,
   TUV 8, WXYZ 9 (either case); anything else -1. */
long fn_phone_key(long x)
{
    long b;
    long i;
    b = x & 255;
    if (b >= 48 && b <= 57) return b - 48;
    i = -1;
    if (b >= 65 && b <= 90) i = b - 65;
    if (b >= 97 && b <= 122) i = b - 97;
    if (i < 0) return -1;
    if (i < 3) return 2;
    if (i < 6) return 3;
    if (i < 9) return 4;
    if (i < 12) return 5;
    if (i < 15) return 6;
    if (i < 19) return 7;
    if (i < 22) return 8;
    return 9;
}
