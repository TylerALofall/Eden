/* NOTE 101 - THE TUNNEL MAP v1.2 | log instrument: FNV-1a 64-bit chain | freestanding C99, no libc */

/*
 * What it does
 *   Reads log lines from stdin. Writes each line back to stdout with
 *   " | fnv64=<16 hex digits>" appended.
 *
 * The chain
 *   Line 1 is hashed with standard FNV-1a 64 (offset basis 0xcbf29ce484222325,
 *   prime 0x100000001b3) over its bytes, newline excluded.
 *   Every later line starts from the previous line's value instead of the
 *   offset basis. Change any byte of any line and every value after it changes.
 *
 * Checking a log
 *   fnvchain < log_body.txt | cmp - log.txt
 *
 * Exit codes
 *   0 ok | 2 line longer than 4096 bytes | 3 read failed
 *   4 last line has no newline | 5 write failed
 *
 * Memory (Law 1): fixed pools only. 4096-byte line buffer, 4096-byte read
 * buffer, 27-byte suffix. No malloc. Syscalls: 0 read, 1 write, 60 exit.
 */

#define LINE_MAX_BYTES 4096
#define READ_BYTES 4096

typedef long i64;
typedef unsigned long long u64;

static unsigned char line_buf[LINE_MAX_BYTES];
static unsigned char read_buf[READ_BYTES];
static unsigned char suffix[27] = " | fnv64=0000000000000000\n";
static const unsigned char hex_digits[17] = "0123456789abcdef";

int fnv_main(void);

__asm__(
    ".text\n"
    ".globl _start\n"
    "_start:\n"
    "    xor %ebp, %ebp\n"
    "    and $-16, %rsp\n"
    "    call fnv_main\n"
    "    mov %eax, %edi\n"
    "    mov $60, %eax\n"
    "    syscall\n"
    "    hlt\n");

static i64 sys3(i64 number, i64 a, i64 b, i64 c)
{
    i64 result;
    __asm__ __volatile__("syscall"
                         : "=a"(result)
                         : "a"(number), "D"(a), "S"(b), "d"(c)
                         : "rcx", "r11", "memory");
    return result;
}

static int write_all(const unsigned char *p, i64 n)
{
    while (n > 0) {
        i64 written = sys3(1, 1, (i64)p, n);
        if (written <= 0) {
            return 0;
        }
        p += written;
        n -= written;
    }
    return 1;
}

int fnv_main(void)
{
    u64 chain = 0xcbf29ce484222325ULL;
    u64 current = chain;
    i64 len = 0;

    for (;;) {
        i64 got = sys3(0, 0, (i64)read_buf, READ_BYTES);
        i64 i;
        if (got < 0) {
            return 3;
        }
        if (got == 0) {
            break;
        }
        for (i = 0; i < got; i++) {
            unsigned char c = read_buf[i];
            if (c == '\n') {
                int k;
                for (k = 0; k < 16; k++) {
                    suffix[9 + k] = hex_digits[(current >> (60 - 4 * k)) & 15u];
                }
                if (!write_all(line_buf, len) || !write_all(suffix, 26)) {
                    return 5;
                }
                chain = current;
                len = 0;
            } else {
                if (len >= LINE_MAX_BYTES) {
                    return 2;
                }
                line_buf[len] = c;
                len++;
                current ^= (u64)c;
                current *= 0x100000001b3ULL;
            }
        }
    }
    if (len != 0) {
        return 4;
    }
    return 0;
}
