/* Hosted C99 test oracle. The system memmove is used only after validation. */
#include <stdio.h>
#include <string.h>
#include <limits.h>

#define OBJ_A_CAP 24
#define OBJ_B_CAP 12

enum handle { A, B, TWIN, BAD, NONE };
struct kct_obj { char *base; unsigned long cap; };
struct vector { enum handle dst, src; unsigned long doff, soff, n; };

static const struct vector vectors[] = {
    { A, B, 12, 0, 12 },
    { A, B, 13, 0, 12 },
    { A, B, 24, 12, 0 },
    { A, B, 25, 0, 0 },
    { A, B, 8, 0, ULONG_MAX },
    { A, B, 0, 8, 5 },
    { A, A, 0, 3, 12 },
    { A, A, 3, 0, 12 },
    { NONE, B, 0, 0, 1 },
    { A, NONE, 0, 0, 1 },
    { BAD, NONE, 0, 0, 1 },
    { A, BAD, 25, 0, 0 },
    { A, B, 24, 12, 1 },
    { A, B, 0, 13, 0 },
    { A, A, 4, 4, 8 },
    { A, B, ULONG_MAX, 0, 2 },
    { A, B, 1, ULONG_MAX, 2 },
    { A, B, 2, 3, 4 },
    { A, TWIN, 2, 0, 10 },
    { NONE, NONE, 0, 0, 0 },
};

static long evaluate(struct kct_obj *dst, unsigned long doff,
                     struct kct_obj *src, unsigned long soff, unsigned long n)
{
    if (!dst || !dst->base) return 1;
    if (!src || !src->base) return 2;
    if (doff > dst->cap || n > dst->cap - doff) return 3;
    if (soff > src->cap || n > src->cap - soff) return 4;
    if (n) memmove(dst->base + doff, src->base + soff, n);
    return 0;
}

int main(void)
{
    static const unsigned char initial_b[OBJ_B_CAP] = {
        0x80,0xff,0x00,0x7f,0xa5,0x5a,0xc3,0x3c,0x10,0xef,0x42,0xbd
    };
    unsigned long i, k;
    for (k = 0; k < sizeof vectors / sizeof vectors[0]; ++k) {
        char a[OBJ_A_CAP], b[OBJ_B_CAP];
        struct kct_obj oa = {a, OBJ_A_CAP}, ob = {b, OBJ_B_CAP};
        struct kct_obj twin = {a, OBJ_A_CAP}, bad = {NULL, 0};
        struct kct_obj *handles[] = {&oa, &ob, &twin, &bad, NULL};
        const struct vector *v = &vectors[k];
        struct kct_obj *dst = handles[v->dst];
        long result;
        for (i = 0; i < OBJ_A_CAP; ++i) a[i] = (char)i;
        memcpy(b, initial_b, OBJ_B_CAP);
        result = evaluate(dst, v->doff, handles[v->src], v->soff, v->n);
        if (result) {
            for (i = 0; i < OBJ_A_CAP; ++i)
                if ((unsigned char)a[i] != i) return 1;
        }
        if (memcmp(b, initial_b, OBJ_B_CAP)) return 2;
        printf("V%lu ret=%ld dst=", k + 1, result);
        if (dst && dst->base)
            for (i = 0; i < dst->cap; ++i)
                printf("%02x", (unsigned int)(unsigned char)dst->base[i]);
        putchar('\n');
    }
    return fflush(stdout) == EOF || ferror(stdout);
}
