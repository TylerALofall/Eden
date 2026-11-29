/* O008 hex_val - Opus. A hex digit's value: 0-9, A-F and a-f give 0-15; anything else -1. */
long fn_hex_val(long x)
{
    long b;
    b = x & 255;
    if (b >= 48 && b <= 57) return b - 48;
    if (b >= 65 && b <= 70) return b - 55;
    if (b >= 97 && b <= 102) return b - 87;
    return -1;
}
