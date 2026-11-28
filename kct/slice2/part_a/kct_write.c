/*
ATOM        kct_write
WORD        INTERNAL
MEANING     ROUND_4_ORDERS slice 2 contract: bounded write from struct kct_obj range with pre-syscall checks
INPUTS      fd: long; src: struct kct_obj * (base, cap); soff: unsigned long; n: unsigned long
OUTPUT      long - kernel write(2) return (bytes written >= 0, or negative kernel errno), or pre-check error -2 or -4
ERRORS      -2: src == 0 or src->base == 0; -4: soff > src->cap or n > src->cap - soff; other negative: kernel errno from syscall 1
SYSCALLS    1 (write, A-14 whitelist) - exactly one call after checks pass, zero calls on any failed check
DETERMINISM deterministic over (fd sink state, src, soff, n); no pointer order-compare
BOUND       at most n bytes read from src->base[soff .. soff + n - 1]; O(1) wrapper work
FAILS LEAVE fd unchanged and src untouched (zero syscalls on -2 or -4)
ORACLE      Linux x86_64 syscall 1 (write) on checked range
*/

long sys_write(long fd, char *buf, long n);

long kct_write(long fd, struct kct_obj *src, unsigned long soff, unsigned long n)
{
    if (src == 0) {
        return -2;
    }
    if (src->base == 0) {
        return -2;
    }
    if (soff > src->cap) {
        return -4;
    }
    if (n > src->cap - soff) {
        return -4;
    }
    return sys_write(fd, src->base + soff, (long)n);
}
