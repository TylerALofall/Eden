/* O024 is_prime - Opus. 1 when the byte's value is a prime number, else 0. */
long fn_is_prime(long x)
{
    long b;
    long d;
    b = x & 255;
    if (b < 2) return 0;
    d = 2;
    while (d * d <= b) {
        if (b % d == 0) return 0;
        d = d + 1;
    }
    return 1;
}
