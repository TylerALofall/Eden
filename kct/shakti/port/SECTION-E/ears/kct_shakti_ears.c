/* kct_shakti_ears.c - KCT port of Shakti WAV PCM reader and 1/64s slicer (SECTION-E, stage S3) */
/* overlap check dropped: fixed static arrays live at distinct addresses and cannot alias */

long sys_write(long fd, char *buf, long n);

int g_wave_valid;
unsigned long g_wave_pcm_at;
unsigned long g_wave_rate;
unsigned long g_wave_channels;
unsigned long g_wave_frames;
unsigned long g_wave_bytes;

char g_w1[64];
char g_w_mod[64];
char g_pcm[32];

unsigned long little_at(char *file, unsigned long off, unsigned long count)
{
    unsigned long value;
    unsigned long zero;
    unsigned long eight;
    unsigned long bval;

    value = 0;
    zero = 0;
    eight = 8;
    while (count > zero) {
        count = count - 1;
        bval = file[off + count];
        value = (value << eight) | bval;
    }
    return value;
}

int tag4_eq(char *file, unsigned long off, unsigned long b0, unsigned long b1, unsigned long b2, unsigned long b3)
{
    unsigned long ch;

    ch = file[off];
    if (ch != b0) {
        return 0;
    }
    ch = file[off + 1];
    if (ch != b1) {
        return 0;
    }
    ch = file[off + 2];
    if (ch != b2) {
        return 0;
    }
    ch = file[off + 3];
    if (ch != b3) {
        return 0;
    }
    return 1;
}

int shakti_ears_wave(char *file, unsigned long bytes)
{
    unsigned long at;
    unsigned long format_seen;
    unsigned long data_seen;
    unsigned long align;
    unsigned long cand_pcm_at;
    unsigned long cand_rate;
    unsigned long cand_channels;
    unsigned long cand_frames;
    unsigned long cand_bytes;
    unsigned long riff_sz;
    unsigned long n;
    unsigned long padded;
    unsigned long chunk_off;
    unsigned long rem;
    unsigned long byte_rate;
    unsigned long max_rate;
    unsigned long c384;
    unsigned long c1000;
    unsigned long c1;
    unsigned long c2;
    unsigned long c8;
    unsigned long c12;
    unsigned long c16;

    if (file == 0) {
        return 0;
    }

    c1 = 1;
    c2 = 2;
    c8 = 8;
    c12 = 12;
    c16 = 16;
    c384 = 384;
    c1000 = 1000;
    max_rate = c384 * c1000;

    if (bytes < c12) {
        return 0;
    }
    if (tag4_eq(file, 0, 82, 73, 70, 70) == 0) {
        return 0;
    }
    if (tag4_eq(file, 8, 87, 65, 86, 69) == 0) {
        return 0;
    }
    riff_sz = little_at(file, 4, 4);
    if ((riff_sz + c8) != bytes) {
        return 0;
    }

    at = 12;
    format_seen = 0;
    data_seen = 0;
    align = 0;
    cand_pcm_at = 0;
    cand_rate = 0;
    cand_channels = 0;
    cand_frames = 0;
    cand_bytes = 0;

    while (at < bytes) {
        rem = bytes - at;
        if (rem < c8) {
            return 0;
        }
        chunk_off = at;
        n = little_at(file, at + 4, 4);
        at = at + c8;
        padded = n + (n & c1);
        if (padded < n) {
            return 0;
        }
        rem = bytes - at;
        if (padded > rem) {
            return 0;
        }

        if (tag4_eq(file, chunk_off, 102, 109, 116, 32) == 1) {
            if (format_seen != 0) {
                return 0;
            }
            format_seen = 1;
            if (n < c16) {
                return 0;
            }
            if (little_at(file, at, 2) != c1) {
                return 0;
            }
            if (little_at(file, at + 14, 2) != c16) {
                return 0;
            }
            cand_channels = little_at(file, at + 2, 2);
            cand_rate = little_at(file, at + 4, 4);
            align = little_at(file, at + 12, 2);
            if (cand_channels == 0) {
                return 0;
            }
            if (cand_channels > c8) {
                return 0;
            }
            if (cand_rate == 0) {
                return 0;
            }
            if (cand_rate > max_rate) {
                return 0;
            }
            if (align != (cand_channels * c2)) {
                return 0;
            }
            byte_rate = little_at(file, at + 8, 4);
            if (byte_rate != (cand_rate * align)) {
                return 0;
            }
        } else {
            if (tag4_eq(file, chunk_off, 100, 97, 116, 97) == 1) {
                if (data_seen != 0) {
                    return 0;
                }
                data_seen = 1;
                cand_pcm_at = at;
                cand_bytes = n;
            }
        }
        at = at + padded;
    }

    if (format_seen == 0) {
        return 0;
    }
    if (data_seen == 0) {
        return 0;
    }
    if (align == 0) {
        return 0;
    }
    if ((cand_bytes % align) != 0) {
        return 0;
    }

    cand_frames = cand_bytes / align;
    g_wave_valid = 1;
    g_wave_pcm_at = cand_pcm_at;
    g_wave_rate = cand_rate;
    g_wave_channels = cand_channels;
    g_wave_frames = cand_frames;
    g_wave_bytes = cand_bytes;
    return 1;
}

int shakti_ears_slice(char *file, unsigned long position64, char *pcm, unsigned long capacity,
    unsigned long *out_bytes, unsigned long *out_recorded)
{
    unsigned long start;
    unsigned long end;
    unsigned long count;
    unsigned long recorded;
    unsigned long align;
    unsigned long zero;
    unsigned long one;
    unsigned long two;
    unsigned long c8;
    unsigned long c64;
    unsigned long c384;
    unsigned long c1000;
    unsigned long max_rate;
    unsigned long u64_max;
    unsigned long lim;
    unsigned long cap_frames;
    unsigned long n;
    unsigned long copy_n;
    unsigned long src_off;
    unsigned long i;

    /* overlap check dropped: fixed static arrays cannot alias */
    if (g_wave_valid == 0) {
        return 0;
    }
    if (file == 0) {
        return 0;
    }
    if (pcm == 0) {
        if (capacity != 0) {
            return 0;
        }
    }
    if (out_bytes == 0) {
        return 0;
    }
    if (out_recorded == 0) {
        return 0;
    }

    zero = 0;
    one = 1;
    two = 2;
    c8 = 8;
    c64 = 64;
    c384 = 384;
    c1000 = 1000;
    max_rate = c384 * c1000;
    u64_max = zero - one;

    if (g_wave_rate == 0) {
        return 0;
    }
    if (g_wave_rate > max_rate) {
        return 0;
    }
    if (g_wave_channels == 0) {
        return 0;
    }
    if (g_wave_channels > c8) {
        return 0;
    }
    if (position64 == u64_max) {
        return 0;
    }
    lim = u64_max / g_wave_rate;
    if ((position64 + one) > lim) {
        return 0;
    }

    align = g_wave_channels * two;
    lim = u64_max / align;
    if (g_wave_frames > lim) {
        return 0;
    }
    if (g_wave_bytes != (g_wave_frames * align)) {
        return 0;
    }

    start = (position64 * g_wave_rate) / c64;
    end = ((position64 + one) * g_wave_rate) / c64;
    count = end - start;
    if (count == 0) {
        return 0;
    }
    if (count > lim) {
        return 0;
    }
    if (pcm != 0) {
        cap_frames = capacity / align;
        if (count > cap_frames) {
            return 0;
        }
    }

    if (start < g_wave_frames) {
        recorded = g_wave_frames - start;
    } else {
        recorded = 0;
    }
    if (recorded > count) {
        recorded = count;
    }

    n = count * align;
    if (pcm != 0) {
        i = 0;
        while (i < n) {
            pcm[i] = 0;
            i = i + 1;
        }
        if (recorded != 0) {
            copy_n = recorded * align;
            src_off = g_wave_pcm_at + (start * align);
            i = 0;
            while (i < copy_n) {
                pcm[i] = file[src_off + i];
                i = i + 1;
            }
        }
    }

    out_bytes[0] = n;
    out_recorded[0] = recorded;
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

long copy_w1_to_mod()
{
    unsigned long i;
    unsigned long n;

    n = 50;
    i = 0;
    while (i < n) {
        g_w_mod[i] = g_w1[i];
        i = i + 1;
    }
    return 0;
}

long run_wave(unsigned long wid, char *file, unsigned long len)
{
    int ok;

    ok = shakti_ears_wave(file, len);
    put_char(87);
    put_ulong_dec(wid);
    if (ok == 1) {
        put_str(" ok rate=", 9);
        put_ulong_dec(g_wave_rate);
        put_str(" channels=", 10);
        put_ulong_dec(g_wave_channels);
        put_str(" frames=", 8);
        put_ulong_dec(g_wave_frames);
        put_str(" bytes=", 7);
        put_ulong_dec(g_wave_bytes);
        put_str(" pcm_at=", 8);
        put_ulong_dec(g_wave_pcm_at);
    } else {
        put_str(" refused", 8);
    }
    put_char(10);
    return 0;
}

long run_slice(unsigned long sid, char *file, unsigned long pos, unsigned long cap)
{
    unsigned long b_box[4];
    unsigned long r_box[4];
    unsigned long i;
    unsigned long n;
    unsigned long bval;
    int ok;

    i = 0;
    n = 32;
    while (i < n) {
        g_pcm[i] = 99;
        i = i + 1;
    }
    b_box[0] = 0;
    r_box[0] = 0;

    ok = shakti_ears_slice(file, pos, g_pcm, cap, b_box, r_box);
    put_char(83);
    put_ulong_dec(sid);
    if (ok == 1) {
        n = b_box[0];
        put_str(" ok bytes=", 10);
        put_ulong_dec(n);
        put_str(" recorded=", 10);
        put_ulong_dec(r_box[0]);
        put_char(58);
        i = 0;
        while (i < n) {
            put_char(32);
            bval = g_pcm[i];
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
    g_wave_valid = 0;

    g_w1[0] = 82;
    g_w1[1] = 73;
    g_w1[2] = 70;
    g_w1[3] = 70;
    g_w1[4] = 42;
    g_w1[5] = 0;
    g_w1[6] = 0;
    g_w1[7] = 0;
    g_w1[8] = 87;
    g_w1[9] = 65;
    g_w1[10] = 86;
    g_w1[11] = 69;

    g_w1[12] = 102;
    g_w1[13] = 109;
    g_w1[14] = 116;
    g_w1[15] = 32;
    g_w1[16] = 16;
    g_w1[17] = 0;
    g_w1[18] = 0;
    g_w1[19] = 0;
    g_w1[20] = 1;
    g_w1[21] = 0;
    g_w1[22] = 1;
    g_w1[23] = 0;
    g_w1[24] = 128;
    g_w1[25] = 0;
    g_w1[26] = 0;
    g_w1[27] = 0;
    g_w1[28] = 0;
    g_w1[29] = 1;
    g_w1[30] = 0;
    g_w1[31] = 0;
    g_w1[32] = 2;
    g_w1[33] = 0;
    g_w1[34] = 16;
    g_w1[35] = 0;

    g_w1[36] = 100;
    g_w1[37] = 97;
    g_w1[38] = 116;
    g_w1[39] = 97;
    g_w1[40] = 6;
    g_w1[41] = 0;
    g_w1[42] = 0;
    g_w1[43] = 0;
    g_w1[44] = 10;
    g_w1[45] = 20;
    g_w1[46] = 30;
    g_w1[47] = 40;
    g_w1[48] = 50;
    g_w1[49] = 60;

    run_wave(1, g_w1, 50);

    copy_w1_to_mod();
    g_w_mod[34] = 8;
    run_wave(2, g_w_mod, 50);

    copy_w1_to_mod();
    g_w_mod[4] = 43;
    run_wave(3, g_w_mod, 50);

    copy_w1_to_mod();
    g_w_mod[24] = 0;
    run_wave(4, g_w_mod, 50);

    shakti_ears_wave(g_w1, 50);
    run_slice(0, g_w1, 0, 16);
    run_slice(1, g_w1, 1, 16);
    run_slice(2, g_w1, 2, 16);
    run_slice(3, g_w1, 0, 2);

    return 0;
}
