/* kct_shakti_binary.c - KCT port of Shakti binary bit-planes and FNV-1a hash */
/* overlap check dropped: fixed static arrays live at distinct addresses and cannot alias */

long sys_write(long fd, char *buf, long n);

char g_in_a[8];
char g_bin_a[8];
char g_out_a[8];

char g_in_b[16];
char g_bin_b[16];
char g_out_b[16];

char g_in_c[8];
char g_bin_c[8];
char g_out_c[8];

unsigned long transpose_bits(unsigned long value)
{
    unsigned long swap;
    unsigned long m1;
    unsigned long m2;
    unsigned long m3;
    unsigned long s7;
    unsigned long s14;
    unsigned long s16;
    unsigned long s28;
    unsigned long s32;

    s7 = 7;
    s14 = 14;
    s16 = 16;
    s28 = 28;
    s32 = 32;

    m1 = 170;
    m1 = m1 | (m1 << s16);
    m1 = m1 | (m1 << s32);

    m2 = 52428;
    m2 = m2 | (m2 << s32);

    m3 = 61680;
    m3 = m3 | (m3 << s16);

    swap = (value ^ (value >> s7)) & m1;
    value = value ^ (swap ^ (swap << s7));

    swap = (value ^ (value >> s14)) & m2;
    value = value ^ (swap ^ (swap << s14));

    swap = (value ^ (value >> s28)) & m3;
    value = value ^ (swap ^ (swap << s28));

    return value;
}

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

int shakti_binary_encode(char *input, unsigned long bytes, char *binary, unsigned long capacity)
{
    unsigned long group;
    unsigned long plane;
    unsigned long stride;
    unsigned long required;
    unsigned long packed;
    unsigned long i;
    unsigned long eight;
    unsigned long idx;
    unsigned long out_idx;
    unsigned long bval;
    unsigned long sh;
    unsigned long mask255;

    eight = 8;
    mask255 = 255;
    required = shakti_binary_capacity(bytes);

    if (input == 0) {
        return 0;
    }
    if (binary == 0) {
        return 0;
    }
    if (bytes == 0) {
        return 0;
    }
    if (required == 0) {
        return 0;
    }
    if (capacity < required) {
        return 0;
    }

    stride = required / eight;
    group = 0;
    while (group < stride) {
        packed = 0;
        i = 0;
        while (i < eight) {
            idx = (group * eight) + i;
            if (idx < bytes) {
                bval = input[idx];
                sh = i * eight;
                packed = packed | (bval << sh);
            }
            i = i + 1;
        }
        packed = transpose_bits(packed);
        plane = 0;
        while (plane < eight) {
            sh = plane * eight;
            out_idx = (plane * stride) + group;
            bval = (packed >> sh) & mask255;
            binary[out_idx] = bval;
            plane = plane + 1;
        }
        group = group + 1;
    }
    return 1;
}

unsigned long shakti_media_hash(char *bytes, unsigned long size)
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
        bval = bytes[i];
        hash = hash ^ bval;
        hash = hash * prime;
        i = i + 1;
    }
    return hash;
}

int shakti_binary_rebuild(char *binary, unsigned long bytes, char *out, unsigned long capacity)
{
    unsigned long group;
    unsigned long plane;
    unsigned long stride;
    unsigned long required;
    unsigned long packed;
    unsigned long i;
    unsigned long eight;
    unsigned long in_idx;
    unsigned long idx;
    unsigned long bval;
    unsigned long sh;
    unsigned long mask255;

    eight = 8;
    mask255 = 255;
    required = shakti_binary_capacity(bytes);

    if (binary == 0) {
        return 0;
    }
    if (out == 0) {
        return 0;
    }
    if (bytes == 0) {
        return 0;
    }
    if (required == 0) {
        return 0;
    }
    if (capacity < bytes) {
        return 0;
    }

    stride = required / eight;
    group = 0;
    while (group < stride) {
        packed = 0;
        plane = 0;
        while (plane < eight) {
            in_idx = (plane * stride) + group;
            bval = binary[in_idx];
            sh = plane * eight;
            packed = packed | (bval << sh);
            plane = plane + 1;
        }
        packed = transpose_bits(packed);
        i = 0;
        while (i < eight) {
            idx = (group * eight) + i;
            if (idx < bytes) {
                sh = i * eight;
                bval = (packed >> sh) & mask255;
                out[idx] = bval;
            }
            i = i + 1;
        }
        group = group + 1;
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

long put_hex64(unsigned long v)
{
    char out[16];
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
            out[k] = 48 + nib;
        } else {
            out[k] = 87 + nib;
        }
        k = k + 1;
    }
    sys_write(1, out, 16);
    return 0;
}

int run_case(long letter, char *in_buf, unsigned long n, char *bin_buf, unsigned long bin_cap, char *out_buf, unsigned long out_cap)
{
    unsigned long i;
    unsigned long req;
    unsigned long h;
    unsigned long b1;
    unsigned long b2;
    int ok_enc;
    int ok_reb;
    int same;

    i = 0;
    while (i < bin_cap) {
        bin_buf[i] = 0;
        i = i + 1;
    }
    i = 0;
    while (i < out_cap) {
        out_buf[i] = 123;
        i = i + 1;
    }

    req = shakti_binary_capacity(n);
    ok_enc = shakti_binary_encode(in_buf, n, bin_buf, bin_cap);
    ok_reb = shakti_binary_rebuild(bin_buf, n, out_buf, out_cap);

    put_char(letter);
    put_str(" planes:", 8);
    i = 0;
    while (i < req) {
        put_char(32);
        b1 = bin_buf[i];
        put_ulong_dec(b1);
        i = i + 1;
    }
    put_char(10);

    same = 1;
    if (ok_enc == 0) {
        same = 0;
    }
    if (ok_reb == 0) {
        same = 0;
    }
    i = 0;
    while (i < n) {
        b1 = in_buf[i];
        b2 = out_buf[i];
        if (b1 != b2) {
            same = 0;
        }
        i = i + 1;
    }

    put_char(letter);
    if (same == 1) {
        put_str(" rebuilt: SAME", 14);
    } else {
        put_str(" rebuilt: DIFFERENT", 19);
    }
    put_char(10);

    h = shakti_media_hash(in_buf, n);
    put_char(letter);
    put_str(" hash: ", 7);
    put_hex64(h);
    put_char(10);

    return same;
}

int main()
{
    int ok_a;
    int ok_b;
    int ok_c;
    unsigned long k;
    unsigned long nine;
    unsigned long eight;

    nine = 9;
    eight = 8;

    g_in_a[0] = 69;
    g_in_a[1] = 100;
    g_in_a[2] = 101;
    g_in_a[3] = 110;
    ok_a = run_case(65, g_in_a, 4, g_bin_a, 8, g_out_a, 8);

    k = 0;
    while (k < nine) {
        g_in_b[k] = k;
        k = k + 1;
    }
    ok_b = run_case(66, g_in_b, 9, g_bin_b, 16, g_out_b, 16);

    k = 0;
    while (k < eight) {
        g_in_c[k] = 255;
        k = k + 1;
    }
    ok_c = run_case(67, g_in_c, 8, g_bin_c, 8, g_out_c, 8);

    if (ok_a == 0) {
        return 1;
    }
    if (ok_b == 0) {
        return 1;
    }
    if (ok_c == 0) {
        return 1;
    }
    return 0;
}
