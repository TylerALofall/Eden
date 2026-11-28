/*
ATOM        kct_memcmp
WORD        INTERNAL
MEANING     WG14 N1256 7.21.4.1. Compare sign with memcmp. Both source parameters lack const.
INPUTS      int kct_memcmp(void *a, void *b, unsigned long n). a and b readable for n bytes.
OUTPUT      int difference of first differing unsigned bytes, or zero.
ERRORS      No error status. Caller supplies valid objects as described.
SYSCALLS    none
DETERMINISM Read-only.
ORACLE      Compare sign with memcmp Reference domain as above.
*/
/* NOTE 101 - THE TUNNEL MAP v1.2 | KCT LIB | block kct_memcmp, library batch 1 (spec: kct/lib/LIB_BATCH_1_memory.txt). Written by us in the A-21 subset, built by m2; no include, no call, no syscall. */

/*
 * Compares a[0..n-1] with b[0..n-1] as unsigned bytes (char is unsigned,
 * A-21). Returns 0 if all n are equal; otherwise a[i] - b[i] at the
 * first index where they differ, a value from -255 to 255.
 */

int kct_memcmp(void *a, void *b, unsigned long n)
{
    char *p;
    char *q;
    unsigned long i;
    p = a;
    q = b;
    i = 0;
    while (i < n) {
        if (p[i] != q[i]) {
            return p[i] - q[i];
        }
        i = i + 1;
    }
    return 0;
}
