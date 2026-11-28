/*
ATOM        kct_arg
WORD        INTERNAL
MEANING     Astra_R14_Argument_Contract: copy argument i (payload + NUL) into dst->base, return payload length
INPUTS      i: long; dst: struct kct_obj * (base, cap)
OUTPUT      long - payload length n (>= 0) on success with n+1 bytes written at dst->base[0..n], or -4103 / -4104 / -4105
ERRORS      -4103: dst == 0 or dst->base == 0; -4104: i < 0 or i >= argc; -4105: dst->cap == 0 or no NUL within dst->cap bytes
SYSCALLS    none (reads process entry stack via sys_argp)
DETERMINISM deterministic over (process startup vector, i, dst); read-only, no globals, no strings, no helper calls
BOUND       scans at most dst->cap bytes of argv[i]; writes n + 1 bytes only after NUL is found at n < dst->cap
FAILS LEAVE dst->base, guards, and dst->cap completely unchanged on any error
ORACLE      native Linux x86-64 argv[i] via kct/cc/stage1_4/shim14.c
*/

long *sys_argp(void);

long kct_arg(long i, struct kct_obj *dst)
{
    long *p;
    long argc;
    char *s;
    unsigned long n;
    unsigned long j;

    if (dst == 0) {
        return -4103;
    }
    if (dst->base == 0) {
        return -4103;
    }

    p = sys_argp();
    argc = p[0];
    if (i < 0) {
        return -4104;
    }
    if (i >= argc) {
        return -4104;
    }

    if (dst->cap == 0) {
        return -4105;
    }

    s = (char *)p[1 + i];
    n = 0;
    while (n < dst->cap) {
        if (s[n] == 0) {
            break;
        }
        n = n + 1;
    }
    if (n == dst->cap) {
        return -4105;
    }

    j = 0;
    while (j <= n) {
        dst->base[j] = s[j];
        j = j + 1;
    }
    return (long)n;
}
