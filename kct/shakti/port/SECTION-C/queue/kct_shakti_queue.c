/* kct_shakti_queue.c - KCT port of shakti_media_queue loading zone (SECTION-C, stage S3) */
/* overlap and frame_conflicts checks dropped: fixed static arrays live at distinct addresses and cannot alias */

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

int g_state_present;
int g_grp_in_use[4];
int g_grp_taken[4];
int g_grp_held[4];
unsigned long g_grp_order[4];
unsigned long g_grp_req_mask[4];
unsigned long g_grp_retention[4];
unsigned long g_grp_q_mask[4];

char g_part_src[768];
char g_part_ctx[3072];
unsigned long g_part_pos64[12];
unsigned long g_part_sample_rate[12];
unsigned long g_part_channels[12];
unsigned long g_part_sample_bytes[12];

unsigned long g_next_order;
unsigned long g_submitted;
unsigned long g_rejected;
unsigned long g_last_group;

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

int str_eq_at(char *a, unsigned long a_off, char *b, unsigned long b_off)
{
    unsigned long i;
    unsigned long ca;
    unsigned long cb;
    int go;

    i = 0;
    go = 1;
    while (go == 1) {
        ca = a[a_off + i];
        cb = b[b_off + i];
        if (ca != cb) {
            return 0;
        }
        if (ca == 0) {
            go = 0;
        } else {
            i = i + 1;
        }
    }
    return 1;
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

long clear_one_group(unsigned long grp)
{
    unsigned long lane;
    unsigned long three;
    unsigned long slot;
    unsigned long k;
    unsigned long c64;
    unsigned long c256;

    three = 3;
    c64 = 64;
    c256 = 256;

    g_grp_in_use[grp] = 0;
    g_grp_taken[grp] = 0;
    g_grp_held[grp] = 0;
    g_grp_order[grp] = 0;
    g_grp_req_mask[grp] = 0;
    g_grp_retention[grp] = 0;
    g_grp_q_mask[grp] = 0;

    lane = 0;
    while (lane < three) {
        slot = (grp * three) + lane;
        k = 0;
        while (k < c64) {
            g_part_src[(slot * c64) + k] = 0;
            k = k + 1;
        }
        k = 0;
        while (k < c256) {
            g_part_ctx[(slot * c256) + k] = 0;
            k = k + 1;
        }
        g_part_pos64[slot] = 0;
        g_part_sample_rate[slot] = 0;
        g_part_channels[slot] = 0;
        g_part_sample_bytes[slot] = 0;
        lane = lane + 1;
    }
    return 0;
}

long copy_buf_n(char *dst, unsigned long dst_off, char *src, unsigned long n)
{
    unsigned long i;

    i = 0;
    while (i < n) {
        dst[dst_off + i] = src[i];
        i = i + 1;
    }
    return 0;
}

int reject_frame()
{
    g_rejected = g_rejected + 1;
    return 0;
}

int shakti_media_queue()
{
    unsigned long i;
    unsigned long lane;
    unsigned long target;
    unsigned long available;
    unsigned long window;
    unsigned long slot;
    unsigned long bit;
    unsigned long oc0;
    unsigned long fc0;
    unsigned long zero;
    unsigned long one;
    unsigned long two;
    unsigned long three;
    unsigned long four;
    unsigned long c64;
    unsigned long c256;
    unsigned long u64_max;

    /* frame_conflicts overlap checks dropped: fixed static arrays cannot alias; current_ready stays 0 */
    if (g_state_present == 0) {
        return 0;
    }
    if (frame_valid() == 0) {
        return reject_frame();
    }

    zero = 0;
    one = 1;
    two = 2;
    three = 3;
    four = 4;
    c64 = 64;
    c256 = 256;
    u64_max = zero - one;

    window = g_pos64 / two;
    target = four;
    available = four;

    i = 0;
    while (i < four) {
        if (g_grp_in_use[i] == 0) {
            if (available == four) {
                available = i;
            }
        } else {
            lane = 0;
            while (lane < three) {
                bit = one << lane;
                if ((g_grp_q_mask[i] & bit) != 0) {
                    slot = (i * three) + lane;
                    if ((g_part_pos64[slot] / two) == window) {
                        if (str_eq_at(g_part_src, slot * c64, g_source_id, 0) == 1) {
                            target = i;
                        }
                    }
                }
                lane = lane + 1;
            }
        }
        i = i + 1;
    }

    if (target == four) {
        target = available;
    }
    if (target == four) {
        return reject_frame();
    }

    if (g_grp_in_use[target] == 0) {
        if (g_next_order == u64_max) {
            return reject_frame();
        }
        clear_one_group(target);
        g_next_order = g_next_order + 1;
        g_grp_order[target] = g_next_order;
        g_grp_req_mask[target] = g_required_mask;
        g_grp_retention[target] = g_retention;
        g_grp_in_use[target] = 1;
    }

    if (g_grp_req_mask[target] != g_required_mask) {
        return reject_frame();
    }
    if (g_grp_retention[target] != g_retention) {
        return reject_frame();
    }
    if (g_grp_taken[target] != 0) {
        return reject_frame();
    }
    if (g_grp_held[target] != 0) {
        return reject_frame();
    }
    bit = one << g_lane;
    if ((g_grp_q_mask[target] & bit) != 0) {
        return reject_frame();
    }

    lane = 0;
    while (lane < three) {
        bit = one << lane;
        if ((g_grp_q_mask[target] & bit) != 0) {
            slot = (target * three) + lane;
            oc0 = g_part_ctx[slot * c256];
            fc0 = g_context[0];
            if (oc0 != 0) {
                if (fc0 != 0) {
                    if (str_eq_at(g_part_ctx, slot * c256, g_context, 0) == 0) {
                        return reject_frame();
                    }
                }
            }
            if (lane != 0) {
                if (g_lane != 0) {
                    if (g_part_sample_rate[slot] != g_sample_rate) {
                        return reject_frame();
                    }
                    if (g_part_channels[slot] != g_channels) {
                        return reject_frame();
                    }
                    if (g_part_sample_bytes[slot] != g_sample_bytes) {
                        return reject_frame();
                    }
                }
            }
        }
        lane = lane + 1;
    }

    slot = (target * three) + g_lane;
    copy_buf_n(g_part_src, slot * c64, g_source_id, c64);
    copy_buf_n(g_part_ctx, slot * c256, g_context, c256);
    g_part_pos64[slot] = g_pos64;
    g_part_sample_rate[slot] = g_sample_rate;
    g_part_channels[slot] = g_channels;
    g_part_sample_bytes[slot] = g_sample_bytes;

    bit = one << g_lane;
    g_grp_q_mask[target] = g_grp_q_mask[target] | bit;
    g_submitted = g_submitted + 1;
    g_last_group = target;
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

long init_state()
{
    unsigned long g;
    unsigned long four;

    four = 4;
    g_state_present = 1;
    g_next_order = 0;
    g_submitted = 0;
    g_rejected = 0;
    g_last_group = 0;

    g = 0;
    while (g < four) {
        clear_one_group(g);
        g = g + 1;
    }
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

long run_step(unsigned long qid)
{
    unsigned long grp;
    int ok;

    ok = shakti_media_queue();
    put_char(81);
    put_ulong_dec(qid);
    if (ok == 1) {
        grp = g_last_group;
        put_str(" ok group=", 10);
        put_ulong_dec(grp);
        put_str(" order=", 7);
        put_ulong_dec(g_grp_order[grp]);
        put_str(" mask=", 6);
        put_ulong_dec(g_grp_q_mask[grp]);
    } else {
        put_str(" refused", 8);
    }
    put_char(10);
    return 0;
}

int main()
{
    init_state();

    setup_s();
    run_step(1);

    setup_s();
    run_step(2);

    setup_a();
    run_step(3);

    setup_a();
    g_lane = 2;
    g_pos64 = 7;
    run_step(4);

    setup_a();
    copy_cstr(g_source_id, "mic2");
    g_sample_rate = 100;
    g_bytes = 2;
    g_ref_cap = 2;
    g_reb_cap = 2;
    g_bin_cap = 8;
    run_step(5);

    setup_a();
    copy_cstr(g_source_id, "mic2");
    g_lane = 2;
    g_pos64 = 7;
    g_sample_rate = 128;
    g_bytes = 4;
    run_step(6);

    setup_s();
    g_pos64 = 5;
    run_step(7);

    setup_s();
    copy_cstr(g_source_id, "cam_2");
    g_pos64 = 8;
    run_step(8);

    setup_s();
    copy_cstr(g_source_id, "cam_3");
    g_pos64 = 8;
    run_step(9);

    put_str("END submitted=", 14);
    put_ulong_dec(g_submitted);
    put_str(" rejected=", 10);
    put_ulong_dec(g_rejected);
    put_char(10);

    return 0;
}
