#define CAT_BUF_CAP 4096
char cat_buf[CAT_BUF_CAP];

long main(void)
{
    struct kct_obj buf;
    long count;
    long sent;
    unsigned long offset;
    buf.base = cat_buf;
    buf.cap = CAT_BUF_CAP;
    if (kct_write(1, &buf, 0, 0) == -9) return 1;
    while (1) {
        count = kct_read(0, &buf, 0, buf.cap);
        if (count == -4) continue;
        if (count < 0) return 1;
        if (count == 0) return 0;
        offset = 0;
        while (offset < (unsigned long)count) {
            sent = kct_write(1, &buf, offset, (unsigned long)count - offset);
            if (sent == -4) continue;
            if (sent <= 0) return 1;
            offset += (unsigned long)sent;
        }
    }
}
