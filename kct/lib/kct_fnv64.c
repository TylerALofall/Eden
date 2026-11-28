/*
ATOM        kct_fnv64_start, kct_fnv64_add
WORD        INTERNAL - the catalog's (vote 18-1); in no table yet
MEANING     FNV-1a 64, the hash the compiler's receipts use (kct/cc/stage1_5/kct_cc.c,
            kc_atom): start at the offset basis cbf29ce484222325; for each byte b,
            h = h xor b, then h = h * 1099511628211, modulo 2^64
INPUTS      kct_fnv64_add: h, a running value; p, the bytes; n, how many
OUTPUT      unsigned long - the running value
SYSCALLS    none
CHECKED     kct/catalog/tests/fnv_vector.c - the published values for "" and "foobar"
*/
unsigned long kct_fnv64_start(void)
{
    unsigned long h;
    h = 3421674724;
    h = h << 32;
    h = h | 2216829733;
    return h;
}

unsigned long kct_fnv64_add(unsigned long h, char *p, long n)
{
    long i;
    i = 0;
    while (i < n) {
        h = h ^ (p[i] & 255);
        h = h * 1099511628211;
        i = i + 1;
    }
    return h;
}
