/* O011 b64_val - Opus. A base64 character's value (RFC 4648): A-Z 0-25, a-z 26-51, 0-9 52-61, + 62, / 63; else -1. */
long fn_b64_val(long x)
{
    long b;
    b = x & 255;
    if (b >= 65 && b <= 90) return b - 65;
    if (b >= 97 && b <= 122) return b - 71;
    if (b >= 48 && b <= 57) return b + 4;
    if (b == 43) return 62;
    if (b == 47) return 63;
    return -1;
}
