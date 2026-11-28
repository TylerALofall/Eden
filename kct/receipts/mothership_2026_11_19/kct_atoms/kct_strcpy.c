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
