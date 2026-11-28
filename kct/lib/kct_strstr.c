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
