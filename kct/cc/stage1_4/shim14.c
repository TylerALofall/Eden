/* NOTE 101 - THE TUNNEL MAP v1.2 | KCT STAGE 1.4 | host shim: TEST EQUIPMENT ONLY, never part of the lineage (A-22) - a copy of kct/cc/stage1_3/shim13.c with sys_argp (M2): _start saves the incoming stack pointer (the address of argc) BEFORE aligning it */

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
long *shim_argp;
long *sys_argp(void) { return shim_argp; }
long sys_exit(long code) { sc3(60, code, 0, 0); for (;;) { } }

void shim_start(void);
void shim_start(void) { sys_exit(main()); }

__asm__(
    ".text\n"
    ".globl _start\n"
    "_start:\n"
    "    xor %ebp, %ebp\n"
    "    mov %rsp, shim_argp(%rip)\n"
    "    and $-16, %rsp\n"
    "    call shim_start\n"
    "    hlt\n");
