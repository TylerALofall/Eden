/* KCT ATOM VAULT | kct_parse_u64 | 7-bit clean, no include, no call, no syscall, m2 + C99 dual-safe */

/*
 * Zero-heap bounded unsigned decimal parser (replaces strtoul/atoi without stdlib/errno).
 * Parses NUL-terminated ASCII decimal digits from s into *out.
 * Returns 0 on success, 22 (EINVAL) on empty/non-digit/null, 34 (ERANGE) on uint64 overflow.
 */

long kct_parse_u64(char *s, unsigned long *out)
{
    unsigned long i;
    unsigned long acc;
    unsigned long umax;
    unsigned long max_div10;
    unsigned long d;
    unsigned long b;
    if (s == 0) {
        return 22;
    }
    if (out == 0) {
        return 22;
    }
    if (s[0] == 0) {
        return 22;
    }
    umax = 0;
    umax = umax - 1;
    max_div10 = umax / 10;
    acc = 0;
    i = 0;
    while (s[i] != 0) {
        b = s[i];
        b = b & 255;
        if (b < 48) {
            return 22;
        }
        if (b > 57) {
            return 22;
        }
        d = b - 48;
        if (acc > max_div10) {
            return 34;
        }
        if (acc == max_div10) {
            if (d > 5) {
                return 34;
            }
        }
        acc = acc * 10 + d;
        i = i + 1;
    }
    out[0] = acc;
    return 0;
}
