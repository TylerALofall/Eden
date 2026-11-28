/*
 * Round 6 Task 6-C (Gemini) | Independent C99 Oracle for kct_decimal_field
 * Written blind to Astra's implementation, strictly from the card contract
 * quoted in kct/ROUND_6_ORDERS.txt.
 *
 * Build: gcc -std=c99 -pedantic -Wall -Wextra -Werror oracle.c -o oracle
 * Run:   ./oracle > expect_report.txt
 */
#include <stdio.h>
#include <string.h>

#define OBJ_A_CAP 24

struct kct_obj {
    char *base;
    unsigned long cap;
};

static const char INIT_A[OBJ_A_CAP] = {
    'A','B','C','D','E','F','G','H','I','J','K','L',
    'M','N','O','P','Q','R','S','T','U','V','W','X'
};

static long oracle_decimal_field(struct kct_obj *dst, unsigned long off,
                                 unsigned long value, unsigned long width)
{
    char digits[32];
    unsigned long dlen;
    unsigned long flen;
    unsigned long pads;
    unsigned long i;
    int n;

    if (dst == NULL || dst->base == NULL) {
        return -1;
    }
    if (width > 20UL) {
        return -3;
    }
    n = snprintf(digits, sizeof(digits), "%lu", value);
    if (n <= 0 || n > 20) {
        return -3;
    }
    dlen = (unsigned long)n;
    flen = (width > dlen) ? width : dlen;
    if (off > dst->cap || flen > dst->cap - off) {
        return -3;
    }
    pads = flen - dlen;
    for (i = 0; i < pads; i++) {
        dst->base[off + i] = ' ';
    }
    for (i = 0; i < dlen; i++) {
        dst->base[off + pads + i] = digits[i];
    }
    return (long)flen;
}

static void run_vec(int k, struct kct_obj *dst, unsigned long off,
                    unsigned long value, unsigned long width,
                    char *backing_a)
{
    long ret;
    unsigned long i;

    memcpy(backing_a, INIT_A, OBJ_A_CAP);
    ret = oracle_decimal_field(dst, off, value, width);
    printf("V%d ret=%ld dst=", k, ret);
    if (dst != NULL && dst->base != NULL) {
        for (i = 0; i < dst->cap; i++) {
            printf("%02x", (unsigned int)(unsigned char)dst->base[i]);
        }
    }
    printf("\n");
}

int main(void)
{
    char obj_a[OBJ_A_CAP];
    struct kct_obj a;
    struct kct_obj bad;
    unsigned long maxv;
    unsigned long maxm1;
    unsigned long halfv;
    unsigned long highbit;

    a.base = obj_a;
    a.cap = OBJ_A_CAP;
    bad.base = NULL;
    bad.cap = OBJ_A_CAP;

    maxv = (unsigned long)0 - 1UL;
    maxm1 = maxv - 1UL;
    halfv = maxv / 2UL;
    highbit = halfv + 1UL;

    run_vec(1,  &a,   0,     0,         0,    obj_a);
    run_vec(2,  &a,   0,     0,         1,    obj_a);
    run_vec(3,  &a,   0,     0,         7,    obj_a);
    run_vec(4,  &a,   0,     7,         0,    obj_a);
    run_vec(5,  &a,   0,     9,         3,    obj_a);
    run_vec(6,  &a,   0,     10,        2,    obj_a);
    run_vec(7,  &a,   0,     12345,     3,    obj_a);
    run_vec(8,  &a,   0,     12345,     5,    obj_a);
    run_vec(9,  &a,   0,     12345,     8,    obj_a);
    run_vec(10, &a,   4,     0,         20,   obj_a);
    run_vec(11, &a,   0,     maxv,      0,    obj_a);
    run_vec(12, &a,   4,     maxv,      20,   obj_a);
    run_vec(13, &a,   2,     maxm1,     10,   obj_a);
    run_vec(14, &a,   2,     halfv,     20,   obj_a);
    run_vec(15, &a,   2,     highbit,   19,   obj_a);
    run_vec(16, &a,   5,     987654321, 12,   obj_a);
    run_vec(17, &a,   17,    123,       7,    obj_a);
    run_vec(18, &a,   18,    123,       7,    obj_a);
    run_vec(19, &a,   22,    123,       0,    obj_a);
    run_vec(20, &a,   5,     maxv,      0,    obj_a);
    run_vec(21, &a,   0,     0,         21,   obj_a);
    run_vec(22, &a,   0,     1,         maxv, obj_a);
    run_vec(23, &a,   24,    0,         0,    obj_a);
    run_vec(24, &a,   25,    0,         0,    obj_a);
    run_vec(25, &a,   maxv,  0,         0,    obj_a);
    run_vec(26, NULL, 25,    0,         21,   obj_a);
    run_vec(27, &bad, 0,     42,        5,    obj_a);
    run_vec(28, &bad, 25,    42,        21,   obj_a);

    return 0;
}
