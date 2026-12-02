/* kct_shakti_ocr.c - KCT port of Shakti OCR letter reader (SECTION-E, stage S3) */

long sys_write(long fd, char *buf, long n);

char g_ocr_text[8192];
unsigned long g_ocr_count;
unsigned long g_ocr_lines;
unsigned long g_ocr_width;
unsigned long g_ocr_height;
unsigned long g_ocr_hash;

char g_chr_char[4096];
unsigned long g_chr_x[4096];
unsigned long g_chr_y[4096];
unsigned long g_chr_w[4096];
unsigned long g_chr_h[4096];
unsigned long g_chr_row[4096];
unsigned long g_chr_col[4096];

char g_atlas[64];
char g_img[128];
char g_alpha_ab[8];
char g_alpha_aa[8];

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

long clear_ocr_result()
{
    unsigned long i;
    unsigned long n_text;
    unsigned long n_chars;

    n_text = 8192;
    n_chars = 4096;

    i = 0;
    while (i < n_text) {
        g_ocr_text[i] = 0;
        i = i + 1;
    }
    g_ocr_count = 0;
    g_ocr_lines = 0;
    g_ocr_width = 0;
    g_ocr_height = 0;
    g_ocr_hash = 0;

    i = 0;
    while (i < n_chars) {
        g_chr_char[i] = 0;
        g_chr_x[i] = 0;
        g_chr_y[i] = 0;
        g_chr_w[i] = 0;
        g_chr_h[i] = 0;
        g_chr_row[i] = 0;
        g_chr_col[i] = 0;
        i = i + 1;
    }
    return 0;
}

unsigned long str_len(char *s)
{
    unsigned long n;
    unsigned long ch;
    int go;

    n = 0;
    go = 1;
    while (go == 1) {
        ch = s[n];
        if (ch == 0) {
            go = 0;
        } else {
            n = n + 1;
        }
    }
    return n;
}

int image_valid(char *rgb, unsigned long width, unsigned long height, unsigned long bytes)
{
    unsigned long zero;
    unsigned long one;
    unsigned long three;
    unsigned long size_max;
    unsigned long max_pixels;
    unsigned long lim_w;
    unsigned long expected;

    if (rgb == 0) {
        return 0;
    }
    if (width == 0) {
        return 0;
    }
    if (height == 0) {
        return 0;
    }
    zero = 0;
    one = 1;
    three = 3;
    size_max = zero - one;
    max_pixels = size_max / three;
    lim_w = max_pixels / height;
    if (width > lim_w) {
        return 0;
    }
    expected = (width * height) * three;
    if (bytes != expected) {
        return 0;
    }
    return 1;
}

int ink(char *rgb, unsigned long img_w, unsigned long x, unsigned long y)
{
    unsigned long three;
    unsigned long off;
    unsigned long r;
    unsigned long g;
    unsigned long b;
    unsigned long luma;
    unsigned long thresh;

    three = 3;
    thresh = 32768;
    off = ((y * img_w) + x) * three;
    r = rgb[off];
    g = rgb[off + 1];
    b = rgb[off + 2];
    luma = (77 * r) + (150 * g) + (29 * b);
    if (luma < thresh) {
        return 1;
    }
    return 0;
}

int same_cell(char *a_rgb, unsigned long a_w, unsigned long ax, unsigned long ay,
    char *b_rgb, unsigned long b_w, unsigned long bx, unsigned long by,
    unsigned long width, unsigned long height)
{
    unsigned long x;
    unsigned long y;
    int ia;
    int ib;

    y = 0;
    while (y < height) {
        x = 0;
        while (x < width) {
            ia = ink(a_rgb, a_w, ax + x, ay + y);
            ib = ink(b_rgb, b_w, bx + x, by + y);
            if (ia != ib) {
                return 0;
            }
            x = x + 1;
        }
        y = y + 1;
    }
    return 1;
}

int shakti_eyes_ocr(char *img_rgb, unsigned long img_w, unsigned long img_h, unsigned long img_bytes,
    char *atl_rgb, unsigned long atl_w, unsigned long atl_h, unsigned long atl_bytes,
    char *alphabet, unsigned long cw, unsigned long ch)
{
    unsigned long glyphs;
    unsigned long i;
    unsigned long j;
    unsigned long used;
    unsigned long last_nonempty;
    unsigned long row;
    unsigned long col;
    unsigned long rows;
    unsigned long columns;
    unsigned long row_start;
    unsigned long row_end;
    unsigned long matched;
    unsigned long ci;
    unsigned long cj;
    unsigned long idx;
    unsigned long c32;
    unsigned long c95;
    unsigned long c126;
    unsigned long c128;
    unsigned long text_cap;
    unsigned long char_cap;
    unsigned long one;
    unsigned long two;
    int ok;
    int found;

    clear_ocr_result();

    c32 = 32;
    c95 = 95;
    c126 = 126;
    c128 = 128;
    text_cap = 8192;
    char_cap = 4096;
    one = 1;
    two = 2;

    ok = image_valid(img_rgb, img_w, img_h, img_bytes);
    if (ok == 0) {
        return 0;
    }
    ok = image_valid(atl_rgb, atl_w, atl_h, atl_bytes);
    if (ok == 0) {
        return 0;
    }
    if (alphabet == 0) {
        return 0;
    }
    glyphs = str_len(alphabet);
    if (glyphs == 0) {
        return 0;
    }
    if (glyphs > c95) {
        return 0;
    }
    if (cw == 0) {
        return 0;
    }
    if (ch == 0) {
        return 0;
    }
    if (cw > c128) {
        return 0;
    }
    if (ch > c128) {
        return 0;
    }
    if (atl_h != ch) {
        return 0;
    }
    if ((glyphs * cw) != atl_w) {
        return 0;
    }
    if ((img_w % cw) != 0) {
        return 0;
    }
    if ((img_h % ch) != 0) {
        return 0;
    }
    ci = alphabet[0];
    if (ci != c32) {
        return 0;
    }

    i = 0;
    while (i < glyphs) {
        ci = alphabet[i];
        if (ci < c32) {
            return 0;
        }
        if (ci > c126) {
            return 0;
        }
        j = 0;
        while (j < i) {
            cj = alphabet[j];
            if (ci == cj) {
                return 0;
            }
            ok = same_cell(atl_rgb, atl_w, i * cw, 0, atl_rgb, atl_w, j * cw, 0, cw, ch);
            if (ok == 1) {
                return 0;
            }
            j = j + 1;
        }
        i = i + 1;
    }

    row = 0;
    while (row < ch) {
        col = 0;
        while (col < cw) {
            ok = ink(atl_rgb, atl_w, col, row);
            if (ok == 1) {
                return 0;
            }
            col = col + 1;
        }
        row = row + 1;
    }

    used = 0;
    last_nonempty = 0;
    rows = img_h / ch;
    columns = img_w / cw;

    row = 0;
    while (row < rows) {
        row_start = used;
        row_end = used;
        col = 0;
        while (col < columns) {
            matched = glyphs;
            found = 0;
            i = 0;
            while (i < glyphs) {
                if (found == 0) {
                    ok = same_cell(img_rgb, img_w, col * cw, row * ch, atl_rgb, atl_w, i * cw, 0, cw, ch);
                    if (ok == 1) {
                        matched = i;
                        found = 1;
                    }
                }
                i = i + 1;
            }
            if (matched == glyphs) {
                clear_ocr_result();
                return 0;
            }
            if ((used + two) >= text_cap) {
                clear_ocr_result();
                return 0;
            }
            ci = alphabet[matched];
            g_ocr_text[used] = ci;
            used = used + 1;
            if (matched != 0) {
                if (g_ocr_count == char_cap) {
                    clear_ocr_result();
                    return 0;
                }
                idx = g_ocr_count;
                g_ocr_count = g_ocr_count + 1;
                g_chr_char[idx] = ci;
                g_chr_x[idx] = col * cw;
                g_chr_y[idx] = row * ch;
                g_chr_w[idx] = cw;
                g_chr_h[idx] = ch;
                g_chr_row[idx] = row;
                g_chr_col[idx] = col;
                row_end = used;
            }
            col = col + 1;
        }
        used = row_end;
        if (used != row_start) {
            g_ocr_lines = g_ocr_lines + 1;
            last_nonempty = used;
        }
        if ((used + one) >= text_cap) {
            clear_ocr_result();
            return 0;
        }
        g_ocr_text[used] = 10;
        used = used + 1;
        row = row + 1;
    }

    g_ocr_text[last_nonempty] = 0;
    g_ocr_width = img_w;
    g_ocr_height = img_h;
    g_ocr_hash = shakti_media_hash(img_rgb, img_bytes);
    return 1;
}

long fill_row(char *rgb, unsigned long width, unsigned long row, char *pat)
{
    unsigned long x;
    unsigned long three;
    unsigned long off;
    unsigned long ch;

    three = 3;
    x = 0;
    while (x < width) {
        off = ((row * width) + x) * three;
        ch = pat[x];
        if (ch == 35) {
            rgb[off] = 0;
            rgb[off + 1] = 0;
            rgb[off + 2] = 0;
        } else {
            rgb[off] = 255;
            rgb[off + 1] = 255;
            rgb[off + 2] = 255;
        }
        x = x + 1;
    }
    return 0;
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

long run_test(unsigned long tid, unsigned long img_w, unsigned long img_h, char *alphabet, int print_hash)
{
    unsigned long img_bytes;
    unsigned long atl_bytes;
    unsigned long i;
    unsigned long ch;
    int ok;
    int go;

    img_bytes = (img_w * img_h) * 3;
    atl_bytes = 36;
    ok = shakti_eyes_ocr(g_img, img_w, img_h, img_bytes, g_atlas, 6, 2, atl_bytes, alphabet, 2, 2);

    put_char(84);
    put_ulong_dec(tid);
    if (ok == 1) {
        put_str(" ok text=", 9);
        i = 0;
        go = 1;
        while (go == 1) {
            ch = g_ocr_text[i];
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
        put_str(" count=", 7);
        put_ulong_dec(g_ocr_count);
        put_str(" lines=", 7);
        put_ulong_dec(g_ocr_lines);
        put_str(" chars=", 7);
        i = 0;
        while (i < g_ocr_count) {
            if (i > 0) {
                put_char(32);
            }
            ch = g_chr_char[i];
            put_char(ch);
            put_char(64);
            put_ulong_dec(g_chr_x[i]);
            put_char(44);
            put_ulong_dec(g_chr_y[i]);
            put_str(",r", 2);
            put_ulong_dec(g_chr_row[i]);
            put_str(",c", 2);
            put_ulong_dec(g_chr_col[i]);
            i = i + 1;
        }
        put_char(10);
        if (print_hash == 1) {
            put_char(84);
            put_ulong_dec(tid);
            put_str(" hash ", 6);
            put_hex64(g_ocr_hash);
            put_char(10);
        }
    } else {
        put_str(" refused", 8);
        put_char(10);
    }
    return 0;
}

int main()
{
    g_alpha_ab[0] = 32;
    g_alpha_ab[1] = 65;
    g_alpha_ab[2] = 66;
    g_alpha_ab[3] = 0;

    g_alpha_aa[0] = 32;
    g_alpha_aa[1] = 65;
    g_alpha_aa[2] = 65;
    g_alpha_aa[3] = 0;

    fill_row(g_atlas, 6, 0, "..#.##");
    fill_row(g_atlas, 6, 1, "...#..");

    fill_row(g_img, 6, 0, "#...#.");
    fill_row(g_img, 6, 1, ".#...#");
    fill_row(g_img, 6, 2, "......");
    fill_row(g_img, 6, 3, "......");
    run_test(1, 6, 4, g_alpha_ab, 1);

    fill_row(g_img, 4, 0, "..##");
    fill_row(g_img, 4, 1, "....");
    fill_row(g_img, 4, 2, "#...");
    fill_row(g_img, 4, 3, ".#..");
    run_test(2, 4, 4, g_alpha_ab, 1);

    fill_row(g_img, 2, 0, "##");
    fill_row(g_img, 2, 1, "##");
    run_test(3, 2, 2, g_alpha_ab, 0);

    fill_row(g_img, 2, 0, "#.");
    fill_row(g_img, 2, 1, ".#");
    run_test(4, 2, 2, g_alpha_aa, 0);

    fill_row(g_img, 3, 0, "#..");
    fill_row(g_img, 3, 1, ".#.");
    run_test(5, 3, 2, g_alpha_ab, 0);

    return 0;
}
