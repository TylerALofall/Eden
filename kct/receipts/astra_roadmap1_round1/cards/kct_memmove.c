/*
ATOM        kct_memmove
WORD        INTERNAL
MEANING     WG14 N1256 7.21.2.2. Compare memmove across both overlap directions. Source parameter lacks const.
INPUTS      void *kct_memmove(void *dst, void *src, unsigned long n). dst writable and src readable for n bytes. Overlap permitted.
OUTPUT      dst after overlap-safe copy. No capacity check.
ERRORS      No error status. Caller supplies valid objects as described.
SYSCALLS    none
DETERMINISM Writes dst. Direction uses unsigned address order on LP64.
ORACLE      Compare memmove across both overlap directions Reference domain as above.
*/
/* NOTE 101 - THE TUNNEL MAP v1.2 | KCT LIB | block kct_memmove, library batch 1 (spec: kct/lib/LIB_BATCH_1_memory.txt). Written by us in the A-21 subset, built by m2; no include, no call, no syscall. */

/*
 * Copies n bytes as if through a separate buffer, so any overlap is
 * correct; returns dst. Forward when dst <= src, otherwise backward.
 * The addresses are compared as unsigned long: m2 compares pointers
 * signed, which is wrong at or above 2^63 (finding in the spec).
 */

void *kct_memmove(void *dst, void *src, unsigned long n)
{
    char *d;
    char *s;
    unsigned long i;
    d = dst;
    s = src;
    if ((unsigned long) d <= (unsigned long) s) {
        i = 0;
        while (i < n) {
            d[i] = s[i];
            i = i + 1;
        }
    } else {
        i = n;
        while (i > 0) {
            i = i - 1;
            d[i] = s[i];
        }
    }
    return dst;
}
