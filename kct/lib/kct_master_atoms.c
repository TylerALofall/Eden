/* KCT ATOM VAULT | kct_master_atoms.c | GENERATED - DO NOT HAND EDIT */
/* Amalgamated on-the-fly stream of 18 verified standalone atoms (0 # lines, 7-bit clean). */

/* KCT ATOM VAULT | kct_abs | 7-bit clean, no include, no call, no syscall, m2 + C99 dual-safe */

/*
 * Returns absolute value of x as unsigned long (handles INT64_MIN without UB).
 */

unsigned long kct_abs(long x)
{
    unsigned long u;
    if (x < 0) {
        u = 0;
        u = u - (unsigned long)x;
        return u;
    }
    return (unsigned long)x;
}

/* KCT ATOM VAULT | kct_bgetc | 7-bit clean, no include, no call, no syscall, m2 + C99 dual-safe */

/*
 * Zero-heap bare-metal replacement for fgetc over a bounded byte buffer.
 * meta[0] = capacity, meta[1] = read cursor (pos), meta[2] = valid length (len).
 * Returns next unsigned byte (0..255) and advances meta[1], or -1 on EOF/invalid.
 */

long kct_bgetc(char *buf, unsigned long *meta)
{
    unsigned long pos;
    unsigned long len;
    unsigned long b;
    if (buf == 0) {
        return -1;
    }
    if (meta == 0) {
        return -1;
    }
    pos = meta[1];
    len = meta[2];
    if (len > meta[0]) {
        return -1;
    }
    if (pos >= len) {
        return -1;
    }
    b = buf[pos];
    b = b & 255;
    meta[1] = pos + 1;
    return b;
}

/* KCT ATOM VAULT | kct_bool | 7-bit clean, no include, no call, no syscall, m2 + C99 dual-safe */

/*
 * Normalizes any unsigned long x to 0 (false) or 1 (true).
 */

unsigned long kct_bool(unsigned long x)
{
    if (x != 0) {
        return 1;
    }
    return 0;
}

/* KCT ATOM VAULT | kct_bpeek | 7-bit clean, no include, no call, no syscall, m2 + C99 dual-safe */

/*
 * Zero-heap bare-metal lookahead over a bounded byte buffer (replaces fgetc+ungetc).
 * meta[0] = capacity, meta[1] = read cursor (pos), meta[2] = valid length (len).
 * Returns next unsigned byte (0..255) without advancing meta[1], or -1 on EOF/invalid.
 */

long kct_bpeek(char *buf, unsigned long *meta)
{
    unsigned long pos;
    unsigned long len;
    unsigned long b;
    if (buf == 0) {
        return -1;
    }
    if (meta == 0) {
        return -1;
    }
    pos = meta[1];
    len = meta[2];
    if (len > meta[0]) {
        return -1;
    }
    if (pos >= len) {
        return -1;
    }
    b = buf[pos];
    b = b & 255;
    return b;
}

/* KCT ATOM VAULT | kct_bputc | 7-bit clean, no include, no call, no syscall, m2 + C99 dual-safe */

/*
 * Zero-heap bare-metal replacement for fputc into a bounded byte buffer.
 * meta[0] = capacity, meta[1] = read cursor (pos), meta[2] = valid length (len).
 * Writes (ch & 255) at buf[meta[2]] and increments meta[2]; returns byte or -1 if full.
 */

long kct_bputc(char *buf, unsigned long *meta, unsigned long ch)
{
    unsigned long cap;
    unsigned long len;
    unsigned long b;
    if (buf == 0) {
        return -1;
    }
    if (meta == 0) {
        return -1;
    }
    cap = meta[0];
    len = meta[2];
    if (len >= cap) {
        return -1;
    }
    b = ch & 255;
    buf[len] = b;
    meta[2] = len + 1;
    return b;
}

/* KCT ATOM VAULT | kct_clz_u64 | 7-bit clean, no include, no call, no syscall, m2 + C99 dual-safe */

/*
 * Counts leading zero bits in 64-bit unsigned integer x (returns 64 when x == 0).
 */

unsigned long kct_clz_u64(unsigned long x)
{
    unsigned long n;
    unsigned long bit;
    if (x == 0) {
        return 64;
    }
    n = 0;
    bit = 1;
    bit = bit << 63;
    while ((x & bit) == 0) {
        n = n + 1;
        bit = bit >> 1;
    }
    return n;
}

/* KCT ATOM VAULT | kct_errno_is_err | 7-bit clean, no include, no call, no syscall, m2 + C99 dual-safe */

/*
 * Returns 1 if status code is non-zero (error), else 0 (OK).
 */

long kct_errno_is_err(long code)
{
    if (code != 0) {
        return 1;
    }
    return 0;
}

/* KCT ATOM VAULT | kct_isdigit | 7-bit clean, no include, no call, no syscall, m2 + C99 dual-safe */

/*
 * Returns 1 if byte (c & 255) is ASCII decimal digit '0'..'9' (48..57), else 0.
 */

long kct_isdigit(unsigned long c)
{
    unsigned long b;
    b = c & 255;
    if (b >= 48) {
        if (b <= 57) {
            return 1;
        }
    }
    return 0;
}

/* KCT ATOM VAULT | kct_isspace | 7-bit clean, no include, no call, no syscall, m2 + C99 dual-safe */

/*
 * Returns 1 if byte (c & 255) is ASCII whitespace (space 32, tab 9,
 * newline 10, vertical tab 11, form feed 12, carriage return 13), else 0.
 */

long kct_isspace(unsigned long c)
{
    unsigned long b;
    b = c & 255;
    if (b == 32) {
        return 1;
    }
    if (b >= 9) {
        if (b <= 13) {
            return 1;
        }
    }
    return 0;
}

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

/* KCT ATOM VAULT | kct_popcount_u64 | 7-bit clean, no include, no call, no syscall, m2 + C99 dual-safe */

/*
 * Counts 1-bits in 64-bit unsigned integer x (Kernighan loop, zero libgcc calls).
 */

unsigned long kct_popcount_u64(unsigned long x)
{
    unsigned long n;
    n = 0;
    while (x != 0) {
        x = x & (x - 1);
        n = n + 1;
    }
    return n;
}

/* KCT ATOM VAULT | kct_ptrdiff | 7-bit clean, no include, no call, no syscall, m2 + C99 dual-safe */

/*
 * Returns unsigned byte distance (hi - lo) using unsigned long casts so m2
 * never emits signed pointer comparisons on high-half kernel addresses.
 * Returns 0 if hi <= lo.
 */

unsigned long kct_ptrdiff(char *hi, char *lo)
{
    unsigned long a;
    unsigned long b;
    a = (unsigned long)hi;
    b = (unsigned long)lo;
    if (a <= b) {
        return 0;
    }
    return a - b;
}

/* KCT ATOM VAULT | kct_strcpy | 7-bit clean, no include, no call, no syscall, m2 + C99 dual-safe */

/*
 * Copies NUL-terminated src into dst (including trailing NUL) and returns dst.
 */

char *kct_strcpy(char *dst, char *src)
{
    unsigned long i;
    if (dst == 0) {
        return 0;
    }
    if (src == 0) {
        return dst;
    }
    i = 0;
    while (src[i] != 0) {
        dst[i] = src[i];
        i = i + 1;
    }
    dst[i] = 0;
    return dst;
}

/* KCT ATOM VAULT | kct_strstr | 7-bit clean, no include, no call, no syscall, m2 + C99 dual-safe */

/*
 * Finds first occurrence of NUL-terminated needle in haystack; returns pointer or 0.
 */

char *kct_strstr(char *hay, char *ndl)
{
    unsigned long i;
    unsigned long j;
    if (hay == 0) {
        return 0;
    }
    if (ndl == 0) {
        return 0;
    }
    if (ndl[0] == 0) {
        return hay;
    }
    i = 0;
    while (hay[i] != 0) {
        j = 0;
        while (ndl[j] != 0) {
            if (hay[i + j] != ndl[j]) {
                break;
            }
            j = j + 1;
        }
        if (ndl[j] == 0) {
            return hay + i;
        }
        i = i + 1;
    }
    return 0;
}

/* KCT ATOM VAULT | kct_tolower | 7-bit clean, no include, no call, no syscall, m2 + C99 dual-safe */

/*
 * If byte (c & 255) is ASCII 'A'..'Z' (65..90), returns b + 32; else returns b.
 */

unsigned long kct_tolower(unsigned long c)
{
    unsigned long b;
    b = c & 255;
    if (b >= 65) {
        if (b <= 90) {
            return b + 32;
        }
    }
    return b;
}

/* KCT ATOM VAULT | kct_toupper | 7-bit clean, no include, no call, no syscall, m2 + C99 dual-safe */

/*
 * If byte (c & 255) is ASCII 'a'..'z' (97..122), returns b - 32; else returns b.
 */

unsigned long kct_toupper(unsigned long c)
{
    unsigned long b;
    b = c & 255;
    if (b >= 97) {
        if (b <= 122) {
            return b - 32;
        }
    }
    return b;
}

/* KCT ATOM VAULT | kct_u32_mask | 7-bit clean, no include, no call, no syscall, m2 + C99 dual-safe */

/*
 * Masks unsigned long x to its low 32 bits without using a 64-bit literal.
 */

unsigned long kct_u32_mask(unsigned long x)
{
    unsigned long m;
    m = 1;
    m = (m << 32) - 1;
    return x & m;
}

/* KCT ATOM VAULT | kct_u64_max | 7-bit clean, no include, no call, no syscall, m2 + C99 dual-safe */

/*
 * Returns UINT64_MAX (0xFFFFFFFFFFFFFFFF) via unsigned underflow (no 64-bit literal).
 */

unsigned long kct_u64_max(void)
{
    unsigned long m;
    m = 0;
    m = m - 1;
    return m;
}

