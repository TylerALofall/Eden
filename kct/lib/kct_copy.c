/*
ATOM        kct_copy
WORD        INTERNAL
MEANING     ROUND_2_ORDERS slice contract: bounded byte copy between struct kct_obj ranges with overlap safety and pre-write checks
INPUTS      dst: struct kct_obj * (base, cap); doff: unsigned long; src: struct kct_obj * (base, cap); soff: unsigned long; n: unsigned long
OUTPUT      long - 0 on success (including n == 0 after checks), or nonzero error 1..4
ERRORS      1: dst == 0 or dst->base == 0; 2: src == 0 or src->base == 0; 3: doff > dst->cap or n > dst->cap - doff; 4: soff > src->cap or n > src->cap - soff
SYSCALLS    none
DETERMINISM pure over (dst, doff, src, soff, n) - overlap direction uses doff vs soff, never pointer order
BOUND       at most n byte writes; steps a constant plus n
FAILS LEAVE dst unchanged (zero bytes of dst->base written on any nonzero return)
ORACLE      Astra Part B oracle (gcc memmove on checked ranges)
*/

long kct_copy(struct kct_obj *dst, unsigned long doff,
              struct kct_obj *src, unsigned long soff, unsigned long n)
{
    char *d;
    char *s;
    unsigned long i;

    if (dst == 0) {
        return 1;
    }
    if (dst->base == 0) {
        return 1;
    }
    if (src == 0) {
        return 2;
    }
    if (src->base == 0) {
        return 2;
    }
    if (doff > dst->cap) {
        return 3;
    }
    if (n > dst->cap - doff) {
        return 3;
    }
    if (soff > src->cap) {
        return 4;
    }
    if (n > src->cap - soff) {
        return 4;
    }
    if (n == 0) {
        return 0;
    }

    d = dst->base;
    s = src->base;

    if (d == s) {
        if (doff > soff) {
            i = n;
            while (i > 0) {
                i = i - 1;
                d[doff + i] = s[soff + i];
            }
            return 0;
        }
    }

    i = 0;
    while (i < n) {
        d[doff + i] = s[soff + i];
        i = i + 1;
    }
    return 0;
}
