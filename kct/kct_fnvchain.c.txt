/* NOTE 101 - THE TUNNEL MAP v1.2 | KCT LIB | cartridge kct_fnvchain: the log chain instrument, rebuilt under KCT (spec: kct/CARTRIDGE_kct_fnvchain.txt; the same behavior as tools/fnvchain.c). A-21 subset, built by m2. Syscalls: read 0, write 1, exit 60. */

/*
 * Reads log lines on stdin. Writes each line back with " | fnv64=" and 16
 * lowercase hex digits appended. Line 1 is FNV-1a 64 from the offset basis
 * 0xcbf29ce484222325 (prime 0x100000001b3) over its bytes, newline
 * excluded; every later line starts from the previous line's value.
 * Exit 0 ok; 2 a line over 4096 bytes; 3 read failed; 4 the last line has
 * no newline; 5 write failed.
 */

long sys_read(long fd, char *buf, long n);
long sys_write(long fd, char *buf, long n);
long write_all(char *p, long n);
long main();

char line_buf[4096];
char read_buf[4096];
char suffix[32];

long write_all(char *p, long n) {
    long w;
    while (n > 0) {
        w = sys_write(1, p, n);
        if (w <= 0) { return 0; }
        p = p + w;
        n = n - w;
    }
    return 1;
}

long main() {
    unsigned long current;
    unsigned long prime;
    long len;
    long got;
    long i;
    long k;
    long c;
    long go;
    char *hex;
    char *head;
    hex = "0123456789abcdef";
    head = " | fnv64=";
    i = 0;
    while (i < 9) { suffix[i] = head[i]; i = i + 1; }
    suffix[25] = 10;
    current = 3421674724;
    current = current << 32;
    current = current | 2216829733;
    prime = 1099511628211;
    len = 0;
    go = 1;
    while (go) {
        got = sys_read(0, read_buf, 4096);
        if (got < 0) { return 3; }
        if (got == 0) {
            go = 0;
        } else {
            i = 0;
            while (i < got) {
                c = read_buf[i];
                if (c == 10) {
                    k = 0;
                    while (k < 16) {
                        suffix[9 + k] = hex[(current >> (60 - 4 * k)) & 15];
                        k = k + 1;
                    }
                    if (write_all(line_buf, len) == 0) { return 5; }
                    if (write_all(suffix, 26) == 0) { return 5; }
                    len = 0;
                } else {
                    if (len >= 4096) { return 2; }
                    line_buf[len] = c;
                    len = len + 1;
                    current = (current ^ c) * prime;
                }
                i = i + 1;
            }
        }
    }
    if (len != 0) { return 4; }
    return 0;
}
