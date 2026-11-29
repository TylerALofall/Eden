/* O017 digit_val - Opus. A decimal digit's value 0-9, else -1. */
long fn_digit_val(long x)
{
    long b;
    b = x & 255;
    if (b >= 48 && b <= 57) return b - 48;
    return -1;
}
