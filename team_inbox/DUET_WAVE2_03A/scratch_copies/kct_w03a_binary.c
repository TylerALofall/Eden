/* kct_shakti_binary.c - KCT port of Shakti binary bit-planes and FNV-1a hash */
/* overlap check dropped: fixed static arrays live at distinct addresses and cannot alias */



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

