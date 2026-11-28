#define WC_BUF_CAP 4096
#define WC_ROW_CAP 63
char wc_buf[WC_BUF_CAP];
char wc_row[WC_ROW_CAP];

long main(void)
{
    struct kct_obj input;
    struct kct_obj row;
    struct kct_obj info;
    char record[KCT_FDINFO_CAP];
    unsigned long bytes;
    unsigned long lines;
    unsigned long words;
    unsigned long offset;
    unsigned long width;
    unsigned long size;
    unsigned long used;
    long count;
    long index;
    long byte;
    long in_word;
    long status;
    input.base = wc_buf;
    input.cap = WC_BUF_CAP;
    row.base = wc_row;
    row.cap = WC_ROW_CAP;
    bytes = 0;
    lines = 0;
    words = 0;
    in_word = 0;
    status = 0;
    info.base = record;
    info.cap = KCT_FDINFO_CAP;
    width = 1;
    if (kct_fdinfo(0, &info) == 0) {
        if (record[0] == 1) {
            size = 0;
            index = KCT_FDINFO_CAP - 1;
            while (index > 0) {
                size = (size << 8) | (unsigned long)(record[index] & 255);
                index--;
            }
            while (size >= 10) {
                width++;
                size = size / 10;
            }
        } else {
            width = 7;
        }
    }
    while (1) {
        count = kct_read(0, &input, 0, input.cap);
        if (count == -4) continue;
        if (count <= 0) {
            if (count < 0) status = 1;
            break;
        }
        bytes += (unsigned long)count;
        index = 0;
        while (index < count) {
            byte = input.base[index];
            if (byte == 10) lines++;
            if (kct_isspace((unsigned long)byte)) {
                in_word = 0;
            } else if (byte >= 33 && byte <= 126 && in_word == 0) {
                words++;
                in_word = 1;
            }
            index++;
        }
    }
    count = kct_decimal_field(&row, 0, lines, width);
    if (count < 0) return 1;
    used = (unsigned long)count;
    if (used >= row.cap) return 1;
    row.base[used] = 32;
    used++;
    count = kct_decimal_field(&row, used, words, width);
    if (count < 0) return 1;
    used += (unsigned long)count;
    if (used >= row.cap) return 1;
    row.base[used] = 32;
    used++;
    count = kct_decimal_field(&row, used, bytes, width);
    if (count < 0) return 1;
    used += (unsigned long)count;
    if (used >= row.cap) return 1;
    row.base[used] = 10;
    used++;
    offset = 0;
    while (offset < used) {
        count = kct_write(1, &row, offset, used - offset);
        if (count == -4) continue;
        if (count <= 0) return 1;
        offset += (unsigned long)count;
    }
    return status;
}
