/* kct_shakti_gate.c - KCT port of frame_valid gatekeeper (SECTION-C, stage S3) */
/* overlap check dropped: fixed static arrays live at distinct addresses and cannot alias */

long sys_write(long fd, char *buf, long n);

int g_frame_present;
char g_source_id[64];
char g_context[256];
unsigned long g_lane;
unsigned long g_retention;
unsigned long g_format;
unsigned long g_sample_bytes;
unsigned long g_required_mask;
unsigned long g_pos64;
unsigned long g_width;
unsigned long g_height;
unsigned long g_channels;
unsigned long g_sample_rate;
unsigned long g_bytes;

int g_has_input;
int g_has_ref;
int g_has_bin;
int g_has_reb;

unsigned long g_ref_cap;
unsigned long g_bin_cap;
unsigned long g_reb_cap;

unsigned long shakti_binary_capacity(unsigned long bytes)
{
    unsigned long zero;
    unsigned long seven;
    unsigned long eight;
    unsigned long limit;

    zero = 0;
    seven = 7;
    eight = 8;
    limit = zero - eight;

    if (bytes > limit) {
        return 0;
    }
    return ((bytes + seven) / eight) * eight;
}

int has_nul(char *buf, unsigned long max_len)
{
    unsigned long i;
    unsigned long ch;

    i = 0;
    while (i < max_len) {
        ch = buf[i];
        if (ch == 0) {
            return 1;
        }
        i = i + 1;
    }
    return 0;
}

int is_alnum_ascii(unsigned long c)
{
    unsigned long c48;
    unsigned long c57;
    unsigned long c65;
    unsigned long c90;
    unsigned long c97;
    unsigned long c122;

    c48 = 48;
    c57 = 57;
    c65 = 65;
    c90 = 90;
    c97 = 97;
    c122 = 122;

    if (c >= c48) {
        if (c <= c57) {
            return 1;
        }
    }
    if (c >= c65) {
        if (c <= c90) {
            return 1;
        }
    }
    if (c >= c97) {
        if (c <= c122) {
            return 1;
        }
    }
    return 0;
}

int is_src_char(unsigned long c)
{
    if (is_alnum_ascii(c) == 1) {
        return 1;
    }
    if (c == 95) {
        return 1;
    }
    if (c == 45) {
        return 1;
    }
    if (c == 46) {
        return 1;
    }
    return 0;
}

int frame_valid()
{
    unsigned long expected;
    unsigned long count;
    unsigned long i;
    unsigned long size;
    unsigned long part;
    unsigned long hi;
    unsigned long lo;
    unsigned long bit;
    unsigned long ch;
    unsigned long req_fmt;
    unsigned long zero;
    unsigned long one;
    unsigned long two;
    unsigned long three;
    unsigned long four;
    unsigned long six;
    unsigned long seven;
    unsigned long eight;
    unsigned long c64;
    unsigned long c256;
    unsigned long c384;
    unsigned long c1000;
    unsigned long max_rate;
    unsigned long u64_max;
    unsigned long lim;
    int go;

    /* overlap loop dropped: fixed static arrays cannot alias */
    zero = 0;
    one = 1;
    two = 2;
    three = 3;
    four = 4;
    six = 6;
    seven = 7;
    eight = 8;
    c64 = 64;
    c256 = 256;
    c384 = 384;
    c1000 = 1000;
    max_rate = c384 * c1000;
    u64_max = zero - one;

    if (g_frame_present == 0) {
        return 0;
    }
    if (has_nul(g_source_id, c64) == 0) {
        return 0;
    }
    ch = g_source_id[0];
    if (ch == 0) {
        return 0;
    }
    if (has_nul(g_context, c256) == 0) {
        return 0;
    }
    if (g_lane > two) {
        return 0;
    }
    if (g_retention > one) {
        return 0;
    }
    if (g_format > three) {
        return 0;
    }
    if (g_sample_bytes == 0) {
        return 0;
    }
    if (g_sample_bytes > eight) {
        return 0;
    }
    if (g_required_mask != one) {
        if (g_required_mask != six) {
            if (g_required_mask != seven) {
                return 0;
            }
        }
    }
    bit = one << g_lane;
    if ((g_required_mask & bit) == 0) {
        return 0;
    }

    i = 0;
    go = 1;
    while (go == 1) {
        ch = g_source_id[i];
        if (ch == 0) {
            go = 0;
        } else {
            if (is_src_char(ch) == 0) {
                return 0;
            }
            i = i + 1;
        }
    }

    if (g_lane == 0) {
        if ((g_pos64 & one) != 0) {
            return 0;
        }
        if (g_width == 0) {
            return 0;
        }
        if (g_height == 0) {
            return 0;
        }
        if (g_channels != three) {
            if (g_channels != four) {
                return 0;
            }
        }
        lim = u64_max / g_height;
        if (g_width > lim) {
            return 0;
        }
        count = g_width * g_height;
        lim = (u64_max / g_channels) / g_sample_bytes;
        if (count > lim) {
            return 0;
        }
        expected = (count * g_channels) * g_sample_bytes;
    } else {
        part = g_pos64 % c64;
        if (g_lane == one) {
            if ((g_pos64 & one) != 0) {
                return 0;
            }
        }
        if (g_lane == two) {
            if ((g_pos64 & one) == 0) {
                return 0;
            }
        }
        if (g_sample_rate == 0) {
            return 0;
        }
        if (g_sample_rate > max_rate) {
            return 0;
        }
        if (g_channels == 0) {
            return 0;
        }
        if (g_channels > eight) {
            return 0;
        }
        if (g_width != 0) {
            return 0;
        }
        if (g_height != 0) {
            return 0;
        }
        hi = (g_sample_rate * (part + one)) / c64;
        lo = (g_sample_rate * part) / c64;
        count = hi - lo;
        expected = (count * g_channels) * g_sample_bytes;
    }

    if (expected == 0) {
        return 0;
    }
    if (g_bytes != expected) {
        return 0;
    }

    if (g_format != 0) {
        if (g_lane != 0) {
            if (g_format != three) {
                return 0;
            }
            if (g_sample_bytes != two) {
                return 0;
            }
        } else {
            if (g_sample_bytes != one) {
                return 0;
            }
            if (g_channels == three) {
                req_fmt = one;
            } else {
                req_fmt = two;
            }
            if (g_format != req_fmt) {
                return 0;
            }
        }
    }

    size = shakti_binary_capacity(g_bytes);
    if (size == 0) {
        return 0;
    }
    if (g_has_input == 0) {
        return 0;
    }
    if (g_has_ref == 0) {
        return 0;
    }
    if (g_has_bin == 0) {
        return 0;
    }
    if (g_has_reb == 0) {
        return 0;
    }
    if (g_ref_cap < g_bytes) {
        return 0;
    }
    if (g_bin_cap < size) {
        return 0;
    }
    if (g_reb_cap < g_bytes) {
        return 0;
    }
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

long clear_frame()
{
    unsigned long i;
    unsigned long n;

    g_frame_present = 1;
    n = 64;
    i = 0;
    while (i < n) {
        g_source_id[i] = 0;
        i = i + 1;
    }
    n = 256;
    i = 0;
    while (i < n) {
        g_context[i] = 0;
        i = i + 1;
    }
    g_lane = 0;
    g_retention = 0;
    g_format = 0;
    g_sample_bytes = 0;
    g_required_mask = 0;
    g_pos64 = 0;
    g_width = 0;
    g_height = 0;
    g_channels = 0;
    g_sample_rate = 0;
    g_bytes = 0;
    g_has_input = 0;
    g_has_ref = 0;
    g_has_bin = 0;
    g_has_reb = 0;
    g_ref_cap = 0;
    g_bin_cap = 0;
    g_reb_cap = 0;
    return 0;
}

long copy_cstr(char *dst, char *s)
{
    unsigned long i;
    unsigned long ch;
    int go;

    i = 0;
    go = 1;
    while (go == 1) {
        ch = s[i];
        dst[i] = ch;
        if (ch == 0) {
            go = 0;
        } else {
            i = i + 1;
        }
    }
    return 0;
}

long setup_s()
{
    clear_frame();
    copy_cstr(g_source_id, "cam_1");
    g_context[0] = 0;
    g_lane = 0;
    g_required_mask = 1;
    g_format = 1;
    g_retention = 1;
    g_width = 2;
    g_height = 1;
    g_channels = 3;
    g_sample_bytes = 1;
    g_sample_rate = 0;
    g_pos64 = 4;
    g_bytes = 6;
    g_has_input = 1;
    g_has_ref = 1;
    g_has_bin = 1;
    g_has_reb = 1;
    g_ref_cap = 6;
    g_bin_cap = 8;
    g_reb_cap = 6;
    return 0;
}

long setup_a()
{
    clear_frame();
    copy_cstr(g_source_id, "mic");
    g_context[0] = 0;
    g_lane = 1;
    g_required_mask = 6;
    g_format = 3;
    g_retention = 1;
    g_width = 0;
    g_height = 0;
    g_channels = 1;
    g_sample_bytes = 2;
    g_sample_rate = 128;
    g_pos64 = 6;
    g_bytes = 4;
    g_has_input = 1;
    g_has_ref = 1;
    g_has_bin = 1;
    g_has_reb = 1;
    g_ref_cap = 4;
    g_bin_cap = 8;
    g_reb_cap = 4;
    return 0;
}

long run_frame(unsigned long fid)
{
    int ok;

    ok = frame_valid();
    put_char(70);
    put_ulong_dec(fid);
    if (ok == 1) {
        put_str(" valid", 6);
    } else {
        put_str(" refused", 8);
    }
    put_char(10);
    return 0;
}

int main()
{
    setup_s();
    run_frame(1);

    setup_s();
    g_pos64 = 5;
    run_frame(2);

    setup_s();
    copy_cstr(g_source_id, "cam 1");
    run_frame(3);

    setup_s();
    g_bin_cap = 7;
    run_frame(4);

    setup_s();
    g_format = 2;
    run_frame(5);

    setup_s();
    g_format = 0;
    run_frame(6);

    setup_a();
    run_frame(7);

    setup_a();
    g_lane = 2;
    run_frame(8);

    setup_a();
    g_sample_rate = 100;
    g_bytes = 2;
    run_frame(9);

    return 0;
}
