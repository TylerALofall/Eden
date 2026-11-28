/*
ATOM        kct_read
WORD        INTERNAL
MEANING     ROUND_4_ORDERS slice 2 contract: bounded read into struct kct_obj range with pre-syscall checks
INPUTS      fd: long; dst: struct kct_obj * (base, cap); doff: unsigned long; n: unsigned long
OUTPUT      long - kernel read(2) return (bytes read >= 0, or negative kernel errno), or pre-check error -4097 or -4099
ERRORS      -4097: dst == 0 or dst->base == 0; -4099: doff > dst->cap or n > dst->cap - doff; other negative: kernel errno from syscall 0
SYSCALLS    0 (read, A-14 whitelist) - exactly one call after checks pass, zero calls on any failed check
DETERMINISM deterministic over (fd stream state, dst, doff, n); no pointer order-compare
BOUND       at most n bytes written into dst->base[doff .. doff + n - 1]; O(1) wrapper work
FAILS LEAVE dst unchanged and fd offset unchanged (zero syscalls on -4097 or -4099)
ORACLE      Linux x86_64 syscall 0 (read) on checked range
*/

long sys_read(long fd, char *buf, long n);

long kct_read(long fd, struct kct_obj *dst, unsigned long doff, unsigned long n)
{
    if (dst == 0) {
        return -4097;
    }
    if (dst->base == 0) {
        return -4097;
    }
    if (doff > dst->cap) {
        return -4099;
    }
    if (n > dst->cap - doff) {
        return -4099;
    }
    return sys_read(fd, dst->base + doff, (long)n);
}
