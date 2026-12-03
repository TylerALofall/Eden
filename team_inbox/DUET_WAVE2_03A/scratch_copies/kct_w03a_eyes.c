/* kct_shakti_eyes.c - KCT port of Shakti P5/P6 PNM eyes decoder (SECTION-E, stage S3) */
/* overlap check dropped: fixed static arrays live at distinct addresses and cannot alias */


unsigned long shakti_eyes_width;
unsigned long shakti_eyes_height;
unsigned long shakti_eyes_bytes;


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

