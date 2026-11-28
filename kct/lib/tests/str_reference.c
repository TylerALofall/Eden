/* NOTE 101 - THE TUNNEL MAP v1.2 | KCT LIB | TEST EQUIPMENT ONLY (A-22), never lineage: the outside oracle for library batch 2 - the CPU's own string instructions under the same four names, by the standard's own identities, built with gcc + shim */

/*
 * strlen  = repne scasb for 0, rcx from -1.
 * strcmp  = repe cmpsb over min(strlen a, strlen b) + 1 bytes: the
 *           shorter string's terminator lies inside that range, so this
 *           is strcmp by definition.
 * strncmp = the same over min(n, min(strlen a, strlen b) + 1) bytes.
 * strchr  = repne scasb for (c & 255) over strlen + 1 bytes, the
 *           terminator included.
 */

unsigned long kct_strlen(char *s);
int kct_strcmp(char *a, char *b);
char *kct_strchr(char *s, int c);
int kct_strncmp(char *a, char *b, unsigned long n);

static unsigned long ref_len(char *s)
{
    char *p = s;
    unsigned long cnt = ~0UL;
    __asm__ __volatile__("cld\n\trepne scasb" : "+D"(p), "+c"(cnt) : "a"(0) : "memory", "cc");
    return ~cnt - 1;
}

static int ref_cmpn(char *a, char *b, unsigned long n)
{
    unsigned char *p = (unsigned char *) a;
    unsigned char *q = (unsigned char *) b;
    if (n == 0) { return 0; }
    __asm__ __volatile__("cld\n\trepe cmpsb" : "+S"(p), "+D"(q), "+c"(n) : : "memory", "cc");
    if (p[-1] == q[-1]) { return 0; }
    return (int) p[-1] - (int) q[-1];
}

unsigned long kct_strlen(char *s)
{
    return ref_len(s);
}

int kct_strcmp(char *a, char *b)
{
    unsigned long la = ref_len(a);
    unsigned long lb = ref_len(b);
    unsigned long m = la;
    if (lb < m) { m = lb; }
    return ref_cmpn(a, b, m + 1);
}

int kct_strncmp(char *a, char *b, unsigned long n)
{
    unsigned long la = ref_len(a);
    unsigned long lb = ref_len(b);
    unsigned long m = la;
    if (lb < m) { m = lb; }
    m = m + 1;
    if (n < m) { m = n; }
    return ref_cmpn(a, b, m);
}

char *kct_strchr(char *s, int c)
{
    char *p = s;
    unsigned long cnt = ref_len(s) + 1;
    int ch = c & 255;
    __asm__ __volatile__("cld\n\trepne scasb" : "+D"(p), "+c"(cnt) : "a"(ch) : "memory", "cc");
    if ((unsigned char) p[-1] == (unsigned char) ch) { return p - 1; }
    return 0;
}
