/* NOTE 101 - THE TUNNEL MAP v1.2 | KCT LIB | TEST EQUIPMENT ONLY (A-22), never lineage: the outside oracle for library batch 1 - the CPU's own string instructions under the same four names, built with gcc + shim */

/*
 * memset  = rep stosb; memcpy = rep movsb (direction flag clear);
 * memmove = two rep movsb through a separate buffer - the standard's own
 * words, "as if copied to a temporary array"; memcmp = repe cmpsb, the
 * value taken at the byte where the instruction stopped.
 */

void *kct_memset(void *dst, int c, unsigned long n);
void *kct_memcpy(void *dst, void *src, unsigned long n);
void *kct_memmove(void *dst, void *src, unsigned long n);
int kct_memcmp(void *a, void *b, unsigned long n);

static unsigned char ref_tmp[4096];

void *kct_memset(void *dst, int c, unsigned long n)
{
    void *d = dst;
    __asm__ __volatile__("cld\n\trep stosb" : "+D"(d), "+c"(n) : "a"(c) : "memory", "cc");
    return dst;
}

void *kct_memcpy(void *dst, void *src, unsigned long n)
{
    void *d = dst;
    void *s = src;
    __asm__ __volatile__("cld\n\trep movsb" : "+D"(d), "+S"(s), "+c"(n) : : "memory", "cc");
    return dst;
}

void *kct_memmove(void *dst, void *src, unsigned long n)
{
    if (n > sizeof ref_tmp) { __builtin_trap(); }
    kct_memcpy(ref_tmp, src, n);
    kct_memcpy(dst, ref_tmp, n);
    return dst;
}

int kct_memcmp(void *a, void *b, unsigned long n)
{
    unsigned char *p = a;
    unsigned char *q = b;
    if (n == 0) { return 0; }
    __asm__ __volatile__("cld\n\trepe cmpsb" : "+S"(p), "+D"(q), "+c"(n) : : "memory", "cc");
    if (p[-1] == q[-1]) { return 0; }
    return (int) p[-1] - (int) q[-1];
}
