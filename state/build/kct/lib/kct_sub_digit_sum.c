/* O025 digit_sum - Opus. The sum of the byte's decimal digits (255 gives 12). */
long fn_digit_sum(long x)
{
    long b;
    b = x & 255;
    return b / 100 + (b / 10) % 10 + b % 10;
}
