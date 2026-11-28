/* Compare the complete files from five independent, trusted captures. */
#include "eden_io.h"
#include "sha256.c"

long probe_file(char *path, char *out, long cap)
{
    long fd;
    long got;
    long n;
    char extra[1];
    fd = sys_open(path, O_RDONLY, 0);
    if (fd < 0) return -1;
    got = 0;
    while (got < cap) {
        n = sys_read(fd, out + got, cap - got);
        if (n < 0) {
            sys_close(fd);
            return -1;
        }
        if (n == 0) break;
        got = got + n;
    }
    n = sys_read(fd, extra, 1);
    if (sys_close(fd) < 0 || n != 0) return -1;
    return got;
}

int probe_same(char *a, char *b, long n)
{
    long i;
    for (i = 0; i < n; i++) if (a[i] != b[i]) return 0;
    return 1;
}

void probe_name(char *dst, char *pattern, long run)
{
    long i;
    i = 0;
    while (pattern[i]) {
        dst[i] = pattern[i];
        i++;
    }
    dst[i] = 0;
    dst[6] = (char)(48 + run);
}

int probe_write(char *data, long size)
{
    long n;
    while (size > 0) {
        n = sys_write(1, data, size);
        if (n <= 0) return 1;
        data = data + n;
        size = size - n;
    }
    return 0;
}

int probe_digest(char *label, long label_len, char *data, long size)
{
    char hash[32];
    char hex[65];
    char *alphabet;
    long i;
    long v;
    alphabet = "0123456789abcdef";
    kct_sha256(data, size, hash);
    for (i = 0; i < 32; i++) {
        v = hash[i] & 255;
        hex[2 * i] = alphabet[v >> 4];
        hex[2 * i + 1] = alphabet[v & 15];
    }
    hex[64] = 10;
    if (probe_write(label, label_len)) return 1;
    return probe_write(hex, 65);
}

int check_five_probes(void)
{
    char envelope[57];
    char raw[56];
    char input[7];
    char status[2];
    char path[20];
    long run;
    long i;
    envelope[0] = 0;
    for (run = 1; run <= 5; run++) {
        probe_name(path, "probe.1.in", run);
        if (probe_file(path, input, 7) != 7 || !probe_same(input, "0AaS9Z\n", 7)) return 2;
        probe_name(path, "probe.1.exit", run);
        if (probe_file(path, status, 2) != 2 || !probe_same(status, "0\n", 2)) return 2;
        probe_name(path, "probe.1.err", run);
        if (probe_file(path, status, 0) != 0) return 2;
        probe_name(path, "probe.1.out", run);
        if (probe_file(path, raw, 56) != 56) return 2;
        if (run == 1) {
            for (i = 0; i < 56; i++) envelope[i + 1] = raw[i];
        } else if (!probe_same(raw, envelope + 1, 56)) {
            return 3;
        }
    }
    if (probe_digest("ANSWERS ", 8, envelope + 1, 56)) return 4;
    if (probe_digest("REPLAY ", 7, envelope, 57)) return 4;
    return 0;
}
