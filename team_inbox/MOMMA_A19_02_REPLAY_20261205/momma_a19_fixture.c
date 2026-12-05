/* momma_a19_fixture.c - independent scratch-only A19-02 fixture source.
 * Creates bounded test payloads and preserved controls with O_EXCL.
 * Pure KCT syscalls; no libc, no heap, no host-generated test payload.
 */
long sys_open(char *path, long flags, long mode);
long sys_write(long fd, char *buf, long n);
long sys_close(long fd);

char block_buf[4096];

long write_all(long fd, char *p, long n)
{
    long k;
    while (n > 0) {
        k = sys_write(fd, p, n);
        if (k <= 0) return 0;
        p = p + k;
        n = n - k;
    }
    return 1;
}

long say(char *s)
{
    long n;
    n = 0;
    while (s[n]) n = n + 1;
    return write_all(1, s, n);
}

long fill_write(long fd, long c, long total)
{
    long n;
    long i;
    while (total > 0) {
        n = total;
        if (n > 4096) n = 4096;
        i = 0;
        while (i < n) {
            block_buf[i] = c;
            i = i + 1;
        }
        if (!write_all(fd, block_buf, n)) return 0;
        total = total - n;
    }
    return 1;
}

long put_byte(long fd, long c)
{
    block_buf[0] = c;
    return write_all(fd, block_buf, 1);
}

long put_existing(long fd)
{
    block_buf[0] = 69;
    block_buf[1] = 88;
    block_buf[2] = 73;
    block_buf[3] = 83;
    block_buf[4] = 84;
    block_buf[5] = 73;
    block_buf[6] = 78;
    block_buf[7] = 71;
    block_buf[8] = 10;
    return write_all(fd, block_buf, 9);
}

long make_file(char *path, long kind)
{
    long fd;
    long ok;
    fd = sys_open(path, 193, 420);
    if (fd < 0) return 1;
    ok = 1;
    if (kind == 0) {
        ok = fill_write(fd, 65, 65535);
        if (ok) ok = put_byte(fd, 10);
    }
    if (kind == 1) {
        ok = fill_write(fd, 66, 65535);
        if (ok) ok = put_byte(fd, 10);
    }
    if (kind == 2) {
        ok = fill_write(fd, 66, 65535);
        if (ok) ok = put_byte(fd, 10);
        if (ok) ok = put_byte(fd, 10);
    }
    if (kind == 3) {
        ok = fill_write(fd, 65, 65535);
        if (ok) ok = put_byte(fd, 10);
        if (ok) ok = fill_write(fd, 66, 65535);
        if (ok) ok = put_byte(fd, 10);
    }
    if (kind == 4) ok = put_byte(fd, 78);
    if (kind == 5) ok = 1;
    if (kind == 6) ok = put_existing(fd);
    if (sys_close(fd) != 0) return 1;
    if (!ok) return 1;
    return 0;
}

long main(void)
{
    if (make_file("a.txt", 0)) return 1;
    if (make_file("a_control.txt", 0)) return 1;
    if (make_file("b.txt", 1)) return 1;
    if (make_file("b_control.txt", 1)) return 1;
    if (make_file("b_plus.txt", 2)) return 1;
    if (make_file("b_plus_control.txt", 2)) return 1;
    if (make_file("expected.txt", 3)) return 1;
    if (make_file("no_lf.txt", 4)) return 1;
    if (make_file("no_lf_control.txt", 4)) return 1;
    if (make_file("empty.txt", 5)) return 1;
    if (make_file("empty_control.txt", 5)) return 1;
    if (make_file("existing.txt", 6)) return 1;
    if (make_file("existing_control.txt", 6)) return 1;
    say("FIXTURES_OK\n");
    return 0;
}
