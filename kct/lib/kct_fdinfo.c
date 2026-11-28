/*
ATOM        kct_fdinfo
WORD        INTERNAL
MEANING     Astra_R7_7D_fdinfo_contract: snapshot kind and regular-file size of an open descriptor into a 9-byte record
INPUTS      fd: int; dst: struct kct_obj * (base, cap)
OUTPUT      long - 0 on success (dst->base[0] = kind 1 regular / 2 pipe or FIFO / 3 other; dst->base[1..8] = little-endian 64-bit st_size for regular or all zeros otherwise), or pre-check error -4101 / -4102, or kernel negative errno
ERRORS      -4101: dst == 0 or dst->base == 0; -4102: dst->cap < KCT_FDINFO_CAP (9); other negative: kernel errno from syscall 5
SYSCALLS    5 (fstat, A-14 + vote 6-A whitelist) - zero calls on pre-check failure, exactly one call otherwise
DETERMINISM deterministic over descriptor binding and kernel metadata at call time; no globals, no strings, no helper calls
BOUND       local kernel scratch char st[KCT_STAT_CAP] (144 bytes, x86_64 struct stat); writes exactly 9 bytes dst->base[0..8] on success, preserving cap and all bytes >= 9
FAILS LEAVE dst->base, dst->cap, and fd position unchanged on any error
ORACLE      native Linux x86_64 fstat(2) via kct/cc/stage1_3/shim13.c
*/

long sys_fstat(long fd, char *buf);

long kct_fdinfo(int fd, struct kct_obj *dst)
{
    char st[KCT_STAT_CAP];
    long r;
    unsigned long mode;
    unsigned long ftype;
    unsigned long kind;
    unsigned long i;

    if (dst == 0) {
        return -4101;
    }
    if (dst->base == 0) {
        return -4101;
    }
    if (dst->cap < KCT_FDINFO_CAP) {
        return -4102;
    }

    r = sys_fstat((long)fd, st);
    if (r != 0) {
        return r;
    }

    mode = ((unsigned long)(st[24] & 255))
         | (((unsigned long)(st[25] & 255)) << 8)
         | (((unsigned long)(st[26] & 255)) << 16)
         | (((unsigned long)(st[27] & 255)) << 24);
    ftype = mode & S_IFMT;

    if (ftype == S_IFREG) {
        kind = 1;
    } else if (ftype == S_IFIFO) {
        kind = 2;
    } else {
        kind = 3;
    }

    dst->base[0] = (char)kind;
    i = 0;
    if (kind == 1) {
        while (i < 8) {
            dst->base[1 + i] = st[48 + i];
            i = i + 1;
        }
    } else {
        while (i < 8) {
            dst->base[1 + i] = 0;
            i = i + 1;
        }
    }
    return 0;
}
