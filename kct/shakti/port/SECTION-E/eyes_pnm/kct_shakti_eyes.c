/* kct_shakti_eyes.c - KCT port of Shakti P5/P6 PNM eyes decoder (SECTION-E, stage S3) */
/* overlap check dropped: fixed static arrays live at distinct addresses and cannot alias */

long sys_write(long fd, char *buf, long n);

unsigned long shakti_eyes_width;
unsigned long shakti_eyes_height;
unsigned long shakti_eyes_bytes;

char g_rgb[64];
char g_v1[16];
char g_v2[20];
char g_v3[16];
char g_v4[16];
char g_v5[16];
char g_v6[16];
char g_v7[16];

int white(unsigned long c)
{
    if (c == 32) {
        return 1;
    }
    if (c == 10) {
        return 1;
    }
    if (c == 13) {
        return 1;
    }
    if (c == 9) {
        return 1;
    }
    if (c == 12) {
        return 1;
    }
    if (c == 11) {
        return 1;
    }
    return 0;
}

int number(char *file, unsigned long bytes, unsigned long *at, unsigned long *out)
{
    unsigned long value;
    unsigned long start;
    unsigned long pos;
    unsigned long ch;
    unsigned long digit;
    unsigned long uint_max;
    unsigned long s16;
    unsigned long ten;
    unsigned long c48;
    unsigned long c57;
    unsigned long lim;
    int outer_go;
    int inner_go;
    int is_w;

    value = 0;
    pos = at[0];
    s16 = 16;
    ten = 10;
    c48 = 48;
    c57 = 57;
    uint_max = 65535;
    uint_max = (uint_max << s16) | 65535;

    outer_go = 1;
    while (outer_go == 1) {
        inner_go = 1;
        while (inner_go == 1) {
            if (pos >= bytes) {
                inner_go = 0;
            } else {
                ch = file[pos];
                is_w = white(ch);
                if (is_w == 1) {
                    pos = pos + 1;
                } else {
                    inner_go = 0;
                }
            }
        }
        if (pos >= bytes) {
            outer_go = 0;
        } else {
            ch = file[pos];
            if (ch != 35) {
                outer_go = 0;
            } else {
                inner_go = 1;
                while (inner_go == 1) {
                    if (pos >= bytes) {
                        inner_go = 0;
                    } else {
                        ch = file[pos];
                        if (ch != 10) {
                            pos = pos + 1;
                        } else {
                            inner_go = 0;
                        }
                    }
                }
            }
        }
    }

    start = pos;
    inner_go = 1;
    while (inner_go == 1) {
        if (pos >= bytes) {
            inner_go = 0;
        } else {
            ch = file[pos];
            if (ch < c48) {
                inner_go = 0;
            } else {
                if (ch > c57) {
                    inner_go = 0;
                } else {
                    digit = ch - c48;
                    lim = (uint_max - digit) / ten;
                    if (value > lim) {
                        at[0] = pos;
                        return 0;
                    }
                    value = (value * ten) + digit;
                    pos = pos + 1;
                }
            }
        }
    }

    at[0] = pos;
    if (pos == start) {
        return 0;
    }
    if (pos >= bytes) {
        return 0;
    }
    ch = file[pos];
    is_w = white(ch);
    if (is_w == 0) {
        return 0;
    }
    out[0] = value;
    return 1;
}

int shakti_eyes_pnm(char *file, unsigned long bytes, char *rgb, unsigned long capacity)
{
    unsigned long at_box[4];
    unsigned long out_box[4];
    unsigned long width;
    unsigned long height;
    unsigned long maximum;
    unsigned long channels;
    unsigned long at;
    unsigned long count;
    unsigned long i;
    unsigned long ch;
    unsigned long delim;
    unsigned long four;
    unsigned long zero;
    unsigned long one;
    unsigned long three;
    unsigned long size_max;
    unsigned long max_pixels;
    unsigned long raw_bytes;
    unsigned long rgb_bytes;
    unsigned long rem;
    unsigned long dst;
    int is_w;
    int ok;

    /* overlap check dropped: fixed static arrays cannot alias */
    if (file == 0) {
        return 0;
    }
    if (rgb == 0) {
        return 0;
    }
    four = 4;
    if (bytes < four) {
        return 0;
    }
    ch = file[0];
    if (ch != 80) {
        return 0;
    }
    ch = file[1];
    if (ch != 53) {
        if (ch != 54) {
            return 0;
        }
    }
    ch = file[2];
    is_w = white(ch);
    if (is_w == 0) {
        return 0;
    }
    ch = file[1];
    if (ch == 54) {
        channels = 3;
    } else {
        channels = 1;
    }

    at_box[0] = 2;
    ok = number(file, bytes, at_box, out_box);
    if (ok == 0) {
        return 0;
    }
    width = out_box[0];

    ok = number(file, bytes, at_box, out_box);
    if (ok == 0) {
        return 0;
    }
    height = out_box[0];

    ok = number(file, bytes, at_box, out_box);
    if (ok == 0) {
        return 0;
    }
    maximum = out_box[0];
    at = at_box[0];

    if (width == 0) {
        return 0;
    }
    if (height == 0) {
        return 0;
    }
    if (maximum != 255) {
        return 0;
    }

    zero = 0;
    one = 1;
    three = 3;
    size_max = zero - one;
    max_pixels = size_max / three;
    count = width * height;
    if (count > max_pixels) {
        return 0;
    }

    raw_bytes = count * channels;
    delim = file[at];
    at = at + 1;
    if (delim == 13) {
        if (at < bytes) {
            ch = file[at];
            if (ch == 10) {
                rem = bytes - at;
                if (rem != raw_bytes) {
                    at = at + 1;
                }
            }
        }
    }

    rgb_bytes = count * three;
    if (capacity < rgb_bytes) {
        return 0;
    }
    rem = bytes - at;
    if (rem != raw_bytes) {
        return 0;
    }

    if (channels == 3) {
        i = 0;
        while (i < rgb_bytes) {
            rgb[i] = file[at + i];
            i = i + 1;
        }
    } else {
        i = 0;
        while (i < count) {
            ch = file[at + i];
            dst = i * three;
            rgb[dst] = ch;
            rgb[dst + 1] = ch;
            rgb[dst + 2] = ch;
            i = i + 1;
        }
    }

    shakti_eyes_width = width;
    shakti_eyes_height = height;
    shakti_eyes_bytes = rgb_bytes;
    return 1;
}

long put_char(long c)
{
    char buf[4];
    buf[0] = c;
    sys_write(1, buf, 1);
    return 0;
}

long put_str(char *s, long len)
{
    sys_write(1, s, len);
    return 0;
}

long put_ulong_dec(unsigned long v)
{
    char rev[24];
    char out[24];
    unsigned long ten;
    unsigned long n;
    unsigned long i;
    unsigned long rem;

    ten = 10;
    if (v == 0) {
        put_char(48);
        return 0;
    }
    n = 0;
    while (v > 0) {
        rem = v % ten;
        rev[n] = 48 + rem;
        v = v / ten;
        n = n + 1;
    }
    i = 0;
    while (i < n) {
        out[i] = rev[(n - 1) - i];
        i = i + 1;
    }
    sys_write(1, out, n);
    return 0;
}

long run_vec(unsigned long id, char *file, unsigned long len)
{
    unsigned long i;
    unsigned long cap;
    unsigned long bval;
    int ok;

    cap = 64;
    i = 0;
    while (i < cap) {
        g_rgb[i] = 0;
        i = i + 1;
    }
    shakti_eyes_width = 0;
    shakti_eyes_height = 0;
    shakti_eyes_bytes = 0;

    ok = shakti_eyes_pnm(file, len, g_rgb, cap);

    put_char(86);
    put_ulong_dec(id);
    if (ok == 1) {
        put_str(" ok ", 4);
        put_ulong_dec(shakti_eyes_width);
        put_char(32);
        put_ulong_dec(shakti_eyes_height);
        put_char(32);
        put_ulong_dec(shakti_eyes_bytes);
        put_char(58);
        i = 0;
        while (i < shakti_eyes_bytes) {
            put_char(32);
            bval = g_rgb[i];
            put_ulong_dec(bval);
            i = i + 1;
        }
    } else {
        put_str(" refused", 8);
    }
    put_char(10);
    return 0;
}

int main()
{
    g_v1[0] = 80;
    g_v1[1] = 54;
    g_v1[2] = 10;
    g_v1[3] = 49;
    g_v1[4] = 32;
    g_v1[5] = 49;
    g_v1[6] = 10;
    g_v1[7] = 50;
    g_v1[8] = 53;
    g_v1[9] = 53;
    g_v1[10] = 10;
    g_v1[11] = 10;
    g_v1[12] = 20;
    g_v1[13] = 30;
    run_vec(1, g_v1, 14);

    g_v2[0] = 80;
    g_v2[1] = 53;
    g_v2[2] = 32;
    g_v2[3] = 35;
    g_v2[4] = 32;
    g_v2[5] = 104;
    g_v2[6] = 105;
    g_v2[7] = 10;
    g_v2[8] = 50;
    g_v2[9] = 32;
    g_v2[10] = 49;
    g_v2[11] = 10;
    g_v2[12] = 50;
    g_v2[13] = 53;
    g_v2[14] = 53;
    g_v2[15] = 10;
    g_v2[16] = 7;
    g_v2[17] = 200;
    run_vec(2, g_v2, 18);

    g_v3[0] = 80;
    g_v3[1] = 53;
    g_v3[2] = 10;
    g_v3[3] = 49;
    g_v3[4] = 32;
    g_v3[5] = 49;
    g_v3[6] = 10;
    g_v3[7] = 49;
    g_v3[8] = 48;
    g_v3[9] = 48;
    g_v3[10] = 10;
    g_v3[11] = 9;
    run_vec(3, g_v3, 12);

    g_v4[0] = 80;
    g_v4[1] = 53;
    g_v4[2] = 10;
    g_v4[3] = 49;
    g_v4[4] = 32;
    g_v4[5] = 49;
    g_v4[6] = 10;
    g_v4[7] = 50;
    g_v4[8] = 53;
    g_v4[9] = 53;
    g_v4[10] = 13;
    g_v4[11] = 10;
    g_v4[12] = 65;
    run_vec(4, g_v4, 13);

    g_v5[0] = 80;
    g_v5[1] = 53;
    g_v5[2] = 10;
    g_v5[3] = 49;
    g_v5[4] = 32;
    g_v5[5] = 49;
    g_v5[6] = 10;
    g_v5[7] = 50;
    g_v5[8] = 53;
    g_v5[9] = 53;
    g_v5[10] = 13;
    g_v5[11] = 10;
    run_vec(5, g_v5, 12);

    g_v6[0] = 80;
    g_v6[1] = 54;
    g_v6[2] = 10;
    g_v6[3] = 50;
    g_v6[4] = 32;
    g_v6[5] = 49;
    g_v6[6] = 10;
    g_v6[7] = 50;
    g_v6[8] = 53;
    g_v6[9] = 53;
    g_v6[10] = 10;
    g_v6[11] = 1;
    g_v6[12] = 2;
    g_v6[13] = 3;
    g_v6[14] = 4;
    g_v6[15] = 5;
    run_vec(6, g_v6, 16);

    g_v7[0] = 80;
    g_v7[1] = 52;
    g_v7[2] = 10;
    g_v7[3] = 49;
    g_v7[4] = 32;
    g_v7[5] = 49;
    g_v7[6] = 10;
    g_v7[7] = 50;
    g_v7[8] = 53;
    g_v7[9] = 53;
    g_v7[10] = 10;
    g_v7[11] = 0;
    run_vec(7, g_v7, 12);

    return 0;
}
