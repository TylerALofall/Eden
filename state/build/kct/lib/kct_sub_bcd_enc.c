/* O014 bcd_enc - Opus. 0-99 as packed binary-coded decimal (tens in the high four bits); 100 and up -1. */
long fn_bcd_enc(long x)
{
    long b;
    b = x & 255;
    if (b > 99) return -1;
    return (b / 10) * 16 + b % 10;
}
