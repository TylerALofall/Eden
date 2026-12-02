/* kct_shakti_describe.c - KCT port of shakti_senses_describe (SECTION-C, stage S3) */

long sys_write(long fd, char *buf, long n);

unsigned long g_checked_mask;
char g_part_src[192];
char g_part_data[3072];
int g_part_has_data[3];
unsigned long g_part_bytes[3];
unsigned long g_part_format[3];
unsigned long g_part_width[3];
unsigned long g_part_height[3];
unsigned long g_part_channels[3];
unsigned long g_part_sample_bytes[3];
unsigned long g_part_sample_rate[3];
unsigned long g_part_pos64[3];
unsigned long g_part_val_hash[3];

int g_ocr_present;
char g_ocr_text[8192];
unsigned long g_ocr_width;
unsigned long g_ocr_height;
unsigned long g_ocr_hash;

char g_sight[8448];
char g_sound[256];
char g_out[2048];

unsigned long g_bpos;
int g_bovf;

unsigned long shakti_media_hash_at(char *buf, unsigned long off, unsigned long size)
{
    unsigned long hash;
    unsigned long prime;
    unsigned long s16;
    unsigned long s40;
    unsigned long i;
    unsigned long bval;

    s16 = 16;
    s40 = 40;

    hash = 52210;
    hash = (hash << s16) | 40164;
    hash = (hash << s16) | 33826;
    hash = (hash << s16) | 8997;

    prime = 1;
    prime = (prime << s40) + 435;

    i = 0;
    while (i < size) {
        bval = buf[off + i];
        hash = hash ^ bval;
        hash = hash * prime;
        i = i + 1;
    }
    return hash;
}

unsigned long shakti_media_hash(char *bytes, unsigned long size)
{
    return shakti_media_hash_at(bytes, 0, size);
}

int has_nul(char *buf, unsigned long off, unsigned long max_len)
{
    unsigned long i;
    unsigned long ch;

    i = 0;
    while (i < max_len) {
        ch = buf[off + i];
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

long buf_reset(char *dst, unsigned long cap)
{
    unsigned long zero;

    zero = 0;
    g_bpos = 0;
    g_bovf = 0;
    if (cap > zero) {
        dst[0] = 0;
    }
    return 0;
}

long buf_ch(char *dst, unsigned long cap, unsigned long ch)
{
    unsigned long one;

    one = 1;
    if (g_bovf != 0) {
        return 0;
    }
    if ((g_bpos + one) < cap) {
        dst[g_bpos] = ch;
        g_bpos = g_bpos + 1;
        dst[g_bpos] = 0;
    } else {
        g_bovf = 1;
    }
    return 0;
}

long buf_cstr(char *dst, unsigned long cap, char *s)
{
    unsigned long i;
    unsigned long ch;
    int go;

    i = 0;
    go = 1;
    while (go == 1) {
        ch = s[i];
        if (ch == 0) {
            go = 0;
        } else {
            buf_ch(dst, cap, ch);
            i = i + 1;
        }
    }
    return 0;
}

long buf_str_at(char *dst, unsigned long cap, char *src, unsigned long off)
{
    unsigned long i;
    unsigned long ch;
    int go;

    i = 0;
    go = 1;
    while (go == 1) {
        ch = src[off + i];
        if (ch == 0) {
            go = 0;
        } else {
            buf_ch(dst, cap, ch);
            i = i + 1;
        }
    }
    return 0;
}

long buf_uint(char *dst, unsigned long cap, unsigned long v)
{
    char rev[24];
    unsigned long zero;
    unsigned long one;
    unsigned long ten;
    unsigned long n;
    unsigned long i;
    unsigned long rem;

    zero = 0;
    one = 1;
    ten = 10;
    if (v == zero) {
        buf_ch(dst, cap, 48);
        return 0;
    }
    n = 0;
    while (v > zero) {
        rem = v % ten;
        rev[n] = 48 + rem;
        v = v / ten;
        n = n + 1;
    }
    i = 0;
    while (i < n) {
        buf_ch(dst, cap, rev[(n - one) - i]);
        i = i + 1;
    }
    return 0;
}

long buf_hex64(char *dst, unsigned long cap, unsigned long v)
{
    unsigned long k;
    unsigned long sixteen;
    unsigned long fifteen;
    unsigned long four;
    unsigned long mask;
    unsigned long ten;
    unsigned long sh;
    unsigned long nib;

    sixteen = 16;
    fifteen = 15;
    four = 4;
    mask = 15;
    ten = 10;

    k = 0;
    while (k < sixteen) {
        sh = (fifteen - k) * four;
        nib = (v >> sh) & mask;
        if (nib < ten) {
            buf_ch(dst, cap, 48 + nib);
        } else {
            buf_ch(dst, cap, 87 + nib);
        }
        k = k + 1;
    }
    return 0;
}

int shakti_senses_describe(char *thought, char *out, unsigned long capacity)
{
    unsigned long mask;
    unsigned long first_lane;
    unsigned long lane;
    unsigned long bit;
    unsigned long i;
    unsigned long solid;
    unsigned long zero;
    unsigned long one;
    unsigned long two;
    unsigned long three;
    unsigned long six;
    unsigned long seven;
    unsigned long c64;
    unsigned long c1024;
    unsigned long ocr_cap;
    unsigned long sight_cap;
    unsigned long sound_cap;
    unsigned long size_max;
    unsigned long max_pixels;
    unsigned long lim_w;
    unsigned long vw;
    unsigned long vh;
    unsigned long vbytes;
    unsigned long vhash;
    unsigned long d0;
    unsigned long d1;
    unsigned long d2;
    unsigned long di;
    unsigned long dmod;
    unsigned long true_hash;

    zero = 0;
    one = 1;
    two = 2;
    three = 3;
    six = 6;
    seven = 7;
    c64 = 64;
    c1024 = 1024;
    ocr_cap = 8192;
    sight_cap = 8448;
    sound_cap = 256;

    if (out != 0) {
        if (capacity != 0) {
            out[0] = 0;
        }
    }
    if (out == 0) {
        return 0;
    }
    if (capacity == 0) {
        return 0;
    }

    mask = g_checked_mask;
    if (mask != one) {
        if (mask != six) {
            if (mask != seven) {
                return 0;
            }
        }
    }

    if ((mask & one) != 0) {
        first_lane = 0;
    } else {
        first_lane = 1;
    }

    lane = 0;
    while (lane < three) {
        bit = one << lane;
        if ((mask & bit) != 0) {
            if (g_part_has_data[lane] == 0) {
                return 0;
            }
            if (g_part_bytes[lane] == 0) {
                return 0;
            }
            if (has_nul(g_part_src, first_lane * c64, c64) == 0) {
                return 0;
            }
            if (has_nul(g_part_src, lane * c64, c64) == 0) {
                return 0;
            }
            if (str_eq_at(g_part_src, first_lane * c64, g_part_src, lane * c64) == 0) {
                return 0;
            }
            if (lane != 0) {
                if (g_part_format[lane] != three) {
                    return 0;
                }
                if (g_part_sample_bytes[lane] != two) {
                    return 0;
                }
            }
            if ((g_part_pos64[lane] / two) != (g_part_pos64[first_lane] / two)) {
                return 0;
            }
            true_hash = shakti_media_hash_at(g_part_data, lane * c1024, g_part_bytes[lane]);
            if (true_hash != g_part_val_hash[lane]) {
                return 0;
            }
        }
        lane = lane + 1;
    }

    buf_reset(g_sight, sight_cap);
    if ((mask & one) != 0) {
        if (g_part_format[0] != one) {
            return 0;
        }
        if (g_part_channels[0] != three) {
            return 0;
        }
        if (g_part_sample_bytes[0] != one) {
            return 0;
        }
        vw = g_part_width[0];
        vh = g_part_height[0];
        vbytes = g_part_bytes[0];
        vhash = g_part_val_hash[0];
        if (vw == 0) {
            return 0;
        }
        if (vh == 0) {
            return 0;
        }
        size_max = zero - one;
        max_pixels = size_max / three;
        lim_w = max_pixels / vh;
        if (vw > lim_w) {
            return 0;
        }
        if (vbytes != ((vw * vh) * three)) {
            return 0;
        }

        solid = 1;
        i = 3;
        while (i < vbytes) {
            di = g_part_data[i];
            dmod = g_part_data[i % three];
            if (di != dmod) {
                solid = 0;
            }
            i = i + 1;
        }

        if (g_ocr_present != 0) {
            if (g_ocr_hash != vhash) {
                return 0;
            }
            if (g_ocr_width != vw) {
                return 0;
            }
            if (g_ocr_height != vh) {
                return 0;
            }
            if (has_nul(g_ocr_text, 0, ocr_cap) == 0) {
                return 0;
            }
            buf_cstr(g_sight, sight_cap, "visual=OCR_DOCUMENT RGB8 ");
            buf_uint(g_sight, sight_cap, vw);
            buf_ch(g_sight, sight_cap, 120);
            buf_uint(g_sight, sight_cap, vh);
            buf_cstr(g_sight, sight_cap, " hash=");
            buf_hex64(g_sight, sight_cap, vhash);
            buf_ch(g_sight, sight_cap, 10);
            buf_cstr(g_sight, sight_cap, "text=");
            buf_cstr(g_sight, sight_cap, g_ocr_text);
        } else {
            if (solid != 0) {
                d0 = g_part_data[0];
                d1 = g_part_data[1];
                d2 = g_part_data[2];
                buf_cstr(g_sight, sight_cap, "visual=SOLID_RGB8 ");
                buf_uint(g_sight, sight_cap, vw);
                buf_ch(g_sight, sight_cap, 120);
                buf_uint(g_sight, sight_cap, vh);
                buf_cstr(g_sight, sight_cap, " rgb=");
                buf_uint(g_sight, sight_cap, d0);
                buf_ch(g_sight, sight_cap, 44);
                buf_uint(g_sight, sight_cap, d1);
                buf_ch(g_sight, sight_cap, 44);
                buf_uint(g_sight, sight_cap, d2);
                buf_cstr(g_sight, sight_cap, " hash=");
                buf_hex64(g_sight, sight_cap, vhash);
            } else {
                buf_cstr(g_sight, sight_cap, "visual=UNINTERPRETED_RGB8 ");
                buf_uint(g_sight, sight_cap, vw);
                buf_ch(g_sight, sight_cap, 120);
                buf_uint(g_sight, sight_cap, vh);
                buf_cstr(g_sight, sight_cap, " hash=");
                buf_hex64(g_sight, sight_cap, vhash);
            }
        }
    } else {
        buf_cstr(g_sight, sight_cap, "visual=ABSENT");
    }
    if (g_bovf != 0) {
        return 0;
    }

    buf_reset(g_sound, sound_cap);
    if ((mask & six) != 0) {
        buf_cstr(g_sound, sound_cap, "audio=PCM_S16LE rate=");
        buf_uint(g_sound, sound_cap, g_part_sample_rate[1]);
        buf_cstr(g_sound, sound_cap, " channels=");
        buf_uint(g_sound, sound_cap, g_part_channels[1]);
        buf_cstr(g_sound, sound_cap, " positions=");
        buf_uint(g_sound, sound_cap, g_part_pos64[1]);
        buf_ch(g_sound, sound_cap, 44);
        buf_uint(g_sound, sound_cap, g_part_pos64[2]);
        buf_cstr(g_sound, sound_cap, " hashes=");
        buf_hex64(g_sound, sound_cap, g_part_val_hash[1]);
        buf_ch(g_sound, sound_cap, 44);
        buf_hex64(g_sound, sound_cap, g_part_val_hash[2]);
        buf_ch(g_sound, sound_cap, 10);
        buf_cstr(g_sound, sound_cap, "transcript=NOT_SUPPLIED");
    } else {
        buf_cstr(g_sound, sound_cap, "audio=ABSENT");
    }
    if (g_bovf != 0) {
        return 0;
    }

    buf_reset(out, capacity);
    buf_cstr(out, capacity, "SHAKTI_SENSE_V1");
    buf_ch(out, capacity, 10);
    buf_cstr(out, capacity, "source=");
    buf_str_at(out, capacity, g_part_src, first_lane * c64);
    buf_ch(out, capacity, 10);
    buf_cstr(out, capacity, "window=");
    buf_uint(out, capacity, g_part_pos64[first_lane] / two);
    buf_ch(out, capacity, 10);
    buf_cstr(out, capacity, g_sight);
    buf_ch(out, capacity, 10);
    buf_cstr(out, capacity, g_sound);
    buf_ch(out, capacity, 10);
    buf_cstr(out, capacity, "thought=");
    if (thought != 0) {
        buf_cstr(out, capacity, thought);
    } else {
        buf_cstr(out, capacity, "NOT_SUPPLIED");
    }
    if (g_bovf != 0) {
        out[0] = 0;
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

long copy_cstr(char *dst, unsigned long off, char *s)
{
    unsigned long i;
    unsigned long ch;
    int go;

    i = 0;
    go = 1;
    while (go == 1) {
        ch = s[i];
        dst[off + i] = ch;
        if (ch == 0) {
            go = 0;
        } else {
            i = i + 1;
        }
    }
    return 0;
}

long clear_group()
{
    unsigned long i;
    unsigned long n;

    g_checked_mask = 0;
    g_ocr_present = 0;
    g_ocr_width = 0;
    g_ocr_height = 0;
    g_ocr_hash = 0;

    n = 192;
    i = 0;
    while (i < n) {
        g_part_src[i] = 0;
        i = i + 1;
    }
    n = 3072;
    i = 0;
    while (i < n) {
        g_part_data[i] = 0;
        i = i + 1;
    }
    n = 8192;
    i = 0;
    while (i < n) {
        g_ocr_text[i] = 0;
        i = i + 1;
    }
    n = 3;
    i = 0;
    while (i < n) {
        g_part_has_data[i] = 0;
        g_part_bytes[i] = 0;
        g_part_format[i] = 0;
        g_part_width[i] = 0;
        g_part_height[i] = 0;
        g_part_channels[i] = 0;
        g_part_sample_bytes[i] = 0;
        g_part_sample_rate[i] = 0;
        g_part_pos64[i] = 0;
        g_part_val_hash[i] = 0;
        i = i + 1;
    }
    return 0;
}

long setup_d1()
{
    clear_group();
    g_checked_mask = 1;
    copy_cstr(g_part_src, 0, "cam");
    g_part_has_data[0] = 1;
    g_part_bytes[0] = 6;
    g_part_format[0] = 1;
    g_part_width[0] = 2;
    g_part_height[0] = 1;
    g_part_channels[0] = 3;
    g_part_sample_bytes[0] = 1;
    g_part_sample_rate[0] = 0;
    g_part_pos64[0] = 4;
    g_part_data[0] = 10;
    g_part_data[1] = 20;
    g_part_data[2] = 30;
    g_part_data[3] = 10;
    g_part_data[4] = 20;
    g_part_data[5] = 30;
    g_part_val_hash[0] = shakti_media_hash_at(g_part_data, 0, 6);
    return 0;
}

long setup_d2()
{
    setup_d1();
    g_part_data[3] = 40;
    g_part_data[4] = 50;
    g_part_data[5] = 60;
    g_part_val_hash[0] = shakti_media_hash_at(g_part_data, 0, 6);
    g_ocr_present = 1;
    copy_cstr(g_ocr_text, 0, "A A");
    g_ocr_width = 2;
    g_ocr_height = 1;
    g_ocr_hash = g_part_val_hash[0];
    return 0;
}

long setup_d3()
{
    clear_group();
    g_checked_mask = 6;

    copy_cstr(g_part_src, 64, "mic");
    g_part_has_data[1] = 1;
    g_part_bytes[1] = 4;
    g_part_format[1] = 3;
    g_part_sample_bytes[1] = 2;
    g_part_channels[1] = 1;
    g_part_sample_rate[1] = 128;
    g_part_pos64[1] = 6;
    g_part_data[1024] = 1;
    g_part_data[1025] = 2;
    g_part_data[1026] = 3;
    g_part_data[1027] = 4;
    g_part_val_hash[1] = shakti_media_hash_at(g_part_data, 1024, 4);

    copy_cstr(g_part_src, 128, "mic");
    g_part_has_data[2] = 1;
    g_part_bytes[2] = 4;
    g_part_format[2] = 3;
    g_part_sample_bytes[2] = 2;
    g_part_channels[2] = 1;
    g_part_sample_rate[2] = 128;
    g_part_pos64[2] = 7;
    g_part_data[2048] = 5;
    g_part_data[2049] = 6;
    g_part_data[2050] = 7;
    g_part_data[2051] = 8;
    g_part_val_hash[2] = shakti_media_hash_at(g_part_data, 2048, 4);
    return 0;
}

long run_moment(unsigned long did, char *thought)
{
    unsigned long cap;
    unsigned long i;
    unsigned long ch;
    int ok;
    int go;

    cap = 2048;
    ok = shakti_senses_describe(thought, g_out, cap);
    put_char(68);
    put_ulong_dec(did);
    if (ok == 1) {
        put_str(" ok ", 4);
        i = 0;
        go = 1;
        while (go == 1) {
            ch = g_out[i];
            if (ch == 0) {
                go = 0;
            } else {
                if (ch == 10) {
                    put_char(124);
                } else {
                    put_char(ch);
                }
                i = i + 1;
            }
        }
    } else {
        put_str(" refused", 8);
    }
    put_char(10);
    return 0;
}

int main()
{
    setup_d1();
    run_moment(1, "red?");

    setup_d2();
    run_moment(2, 0);

    setup_d3();
    run_moment(3, "hi");

    setup_d1();
    g_part_val_hash[0] = g_part_val_hash[0] + 1;
    run_moment(4, "red?");

    setup_d1();
    g_checked_mask = 2;
    run_moment(5, "red?");

    setup_d2();
    g_ocr_present = 0;
    run_moment(6, 0);

    return 0;
}
