/* NOTE 101 - THE TUNNEL MAP v1.2 | KCT STAGE 1.3 | host shim: TEST EQUIPMENT ONLY, never part of the lineage (A-22) - a copy of layer6_m2/tests/shim.c (untouched) with sys_fstat (syscall 5) added for stage 1.3 witness builds */

/*
 * Lets host gcc build the same C0 test programs that cc0 builds, so the
 * two programs can be compared (the map's behavioral oracle, A-22).
 * Provides what cc0's runtime prelude provides: an entry point that calls
 * main and exits with its return value, and the five sys_* builtins with
 * the same meaning (A-14 syscalls 0, 1, 2, 3, 60). Freestanding: no libc.
 *
 * Build a test:  gcc -std=c99 -ffreestanding -fno-stack-protector -fno-pie
 *                    -nostdlib -static -O0 -o prog_gcc shim.c prog.c
 */

long main(void);

static long sc3(long n, long a, long b, long c)
{
    long r;
    __asm__ __volatile__("syscall"
                         : "=a"(r)
                         : "a"(n), "D"(a), "S"(b), "d"(c)
                         : "rcx", "r11", "memory");
    return r;
}

long sys_read(long fd, char *buf, long n) { return sc3(0, fd, (long)buf, n); }
long sys_write(long fd, char *buf, long n) { return sc3(1, fd, (long)buf, n); }
long sys_open(char *path, long flags, long mode) { return sc3(2, (long)path, flags, mode); }
long sys_close(long fd) { return sc3(3, fd, 0, 0); }
long sys_fstat(long fd, char *buf) { return sc3(5, fd, (long)buf, 0); }
long sys_exit(long code) { sc3(60, code, 0, 0); for (;;) { } }

void shim_start(void);
void shim_start(void) { sys_exit(main()); }

__asm__(
    ".text\n"
    ".globl _start\n"
    "_start:\n"
    "    xor %ebp, %ebp\n"
    "    and $-16, %rsp\n"
    "    call shim_start\n"
    "    hlt\n");
