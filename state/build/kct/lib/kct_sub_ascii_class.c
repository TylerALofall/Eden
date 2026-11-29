/* O010 ascii_class - Opus. 0 control (below 32, 127 and up), 1 space, 2 digit, 3 upper, 4 lower, 5 other printable. */
long fn_ascii_class(long x)
{
    long b;
    b = x & 255;
    if (b < 32 || b >= 127) return 0;
    if (b == 32) return 1;
    if (b >= 48 && b <= 57) return 2;
    if (b >= 65 && b <= 90) return 3;
    if (b >= 97 && b <= 122) return 4;
    return 5;
}
