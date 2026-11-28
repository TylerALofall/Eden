/*
ATOM        kct_decimal_field
WORD        INTERNAL
MEANING     Append one right-aligned unsigned decimal field at off.
INPUTS      dst is null or a valid descriptor of writable storage; off and
            value are unsigned long; width is the requested minimum width.
OUTPUT      Positive number of bytes stored, with ASCII spaces before the
            shortest base-ten digits. Zero is one digit. No terminator.
ERRORS      -1 if dst or its base is null, then -3 if width exceeds 20
            or the entire field does not fit in [off,cap).
SYSCALLS    none
DETERMINISM only value and width determine the successful field bytes.
BOUND       1 to 20 output bytes on the 64-bit target.
FAILS LEAVE all bytes and the descriptor unchanged; on success only the
            field changes. Descriptor storage must be disjoint from data.
ORACLE      decimal representation of value, left padded to width.
*/
long kct_decimal_field(struct kct_obj *dst, unsigned long off,
                       unsigned long value, unsigned long width)
{
    unsigned long digits;
    unsigned long size;
    unsigned long remaining;
    if (dst == 0) return -1;
    if (dst->base == 0) return -1;
    if (width > 20) return -3;
    if (off > dst->cap) return -3;
    digits = 1;
    remaining = value;
    while (remaining >= 10) {
        remaining = remaining / 10;
        digits++;
    }
    size = digits;
    if (width > size) size = width;
    if (size > dst->cap - off) return -3;
    remaining = size;
    while (digits > 0) {
        remaining--;
        dst->base[off + remaining] = 48 + value % 10;
        value = value / 10;
        digits--;
    }
    while (remaining > 0) {
        remaining--;
        dst->base[off + remaining] = 32;
    }
    return (long)size;
}
