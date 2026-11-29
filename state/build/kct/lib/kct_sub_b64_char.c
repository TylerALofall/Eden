/* O021 b64_char - Opus. A value 0-63 as its base64 character (RFC 4648); 64 and up -1. */
long fn_b64_char(long x)
{
    long v;
    v = x & 255;
    if (v < 26) return 65 + v;
    if (v < 52) return 71 + v;
    if (v < 62) return v - 4;
    if (v == 62) return 43;
    if (v == 63) return 47;
    return -1;
}
