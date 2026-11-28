/* NOTE 101 - THE TUNNEL MAP v1.2 | KCT LIB | block kct_memcpy, library batch 1 (spec: kct/lib/LIB_BATCH_1_memory.txt). Written by us in the A-21 subset, built by m2; no include, no call, no syscall. */

/*
 * dst[i] = src[i] for i = 0, 1, .., n-1, in that order; returns dst.
 * Overlap is the caller's error in standard C; here the result is still
 * defined: exactly this forward byte loop. For overlap use kct_memmove.
 */

void *kct_memcpy(void *dst, void *src, unsigned long n)
{
    char *d;
    char *s;
    unsigned long i;
    d = dst;
    s = src;
    i = 0;
    while (i < n) {
        d[i] = s[i];
        i = i + 1;
    }
    return dst;
}
