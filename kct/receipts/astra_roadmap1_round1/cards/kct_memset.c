/*
ATOM        kct_memset
WORD        memset
MEANING     WG14 N1256 7.21.6.1. Compare pointer and destination bytes.
INPUTS      void *kct_memset(void *dst, int c, unsigned long n). dst writable for n bytes; c is converted to the low byte; n is the write count.
OUTPUT      dst after filling n bytes. No separate capacity check.
ERRORS      No error status. Caller supplies valid objects as described.
SYSCALLS    none
DETERMINISM Writes dst; initial contents outside the interval survive.
ORACLE      Compare pointer and destination bytes. Reference domain as above.
*/
/* NOTE 101 - THE TUNNEL MAP v1.2 | KCT LIB | block kct_memset, library batch 1 (spec: kct/lib/LIB_BATCH_1_memory.txt). Written by us in the A-21 subset, built by m2; no include, no call, no syscall. */

/*
 * Stores the low 8 bits of c into dst[0] .. dst[n-1], in increasing
 * order, and returns dst. n == 0 touches nothing.
 */

void *kct_memset(void *dst, int c, unsigned long n)
{
    char *d;
    unsigned long i;
    d = dst;
    i = 0;
    while (i < n) {
        d[i] = c;
        i = i + 1;
    }
    return dst;
}
