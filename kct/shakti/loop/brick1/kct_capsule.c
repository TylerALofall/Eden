/* kct_capsule.c - Brick 1 of kct/team/WO_SHAKTI_LOOP_BRICKS_1.txt (the capsule store).
 * Built with the frozen KCT chain from the Eden trunk root.
 *
 * Commands:
 *   kct_capsule seal <store> <draft>
 *       Validates existing <store>/CHAIN.txt (if present) and validates <draft> as
 *       well-formed one-shape XML with root <item name="capsule"> (no existing
 *       top-level child named "prev"). Writes <store>/capsule_<8-digit n>.cml.xml
 *       (flags 193: never overwrites) with added first child:
 *           <item name="prev" value="<prev capsule sha256 or none>"/>
 *       Then appends to <store>/CHAIN.txt (flags 1089):
 *           <n> <new capsule sha256> <sha256 of previous CHAIN line or none>
 *       PROPOSED: previous CHAIN line hash is SHA-256 of the line bytes excluding
 *       the trailing newline (byte 10).
 *   kct_capsule verify <store>
 *       Walks <store>/CHAIN.txt from line 1, recomputing every capsule SHA-256,
 *       every previous CHAIN line SHA-256, one-shape XML validity, and every
 *       capsule's first child <item name="prev" value="..."/>. Exit 0 if all hold,
 *       else exit 1 naming the first line that fails on stderr.
 *   kct_capsule copy <store> <n> <out>
 *       Copies <store>/capsule_<8-digit n>.cml.xml to <out> (flags 193: never
 *       overwrites) byte for byte without modifying the original.
 *
 * Exit codes: 0 ok, 1 refused or failed check (reason on stderr), 2 usage.
 */

struct kct_obj { char *base; long cap; };
long sys_open(char *path, long flags, long mode);
long sys_read(long fd, char *buf, long n);
long sys_write(long fd, char *buf, long n);
long sys_close(long fd);
#include "kct_argc.c"
#include "kct_arg.c"
#include "kct_sha256.c"

#define FILE_CAP 1048576
#define CHAIN_CAP 1048576
#define SIB_BUF_CAP 262144
#define SIB_MAX 4096
#define DEPTH_MAX 64
#define PATH_CAP 4096

char cmd_buf[32];
char arg1_buf[PATH_CAP];
char arg2_buf[PATH_CAP];
char arg3_buf[PATH_CAP];
char path_buf[PATH_CAP];

char chain_buf[CHAIN_CAP];
char file_buf[FILE_CAP];
char out_buf[FILE_CAP];

char sib_buf[SIB_BUF_CAP];
long sib_off[SIB_MAX];
long sib_len[SIB_MAX];
long sib_dep[SIB_MAX];
long sib_cnt;
long sib_used;

char sha_raw[32];
char hex_tmp[65];
char prev_cap_sha[65];
char prev_line_sha[65];
char cur_cap_sha[65];
char cur_line_sha[65];
char line_buf[256];
char n_str[16];
char num_buf[32];
char num_rev[32];

/* Parser results */
long g_root_line_end;
long g_root_self_close;
long g_has_top_prev;
long g_first_child_is_prev;
char g_first_prev_val[128];
long g_first_prev_len;

long slen(char *s)
{
    long n;
    n = 0;
    while (s[n]) n = n + 1;
    return n;
}

long streq(char *a, char *b)
{
    long i;
    i = 0;
    while (a[i] && a[i] == b[i]) i = i + 1;
    return a[i] == b[i];
}

void write_all(long fd, char *p, long n)
{
    long k;
    while (n > 0) {
        k = sys_write(fd, p, n);
        if (k <= 0) return;
        p = p + k;
        n = n - k;
    }
}

void say_err(char *s)
{
    write_all(2, s, slen(s));
}

void say_out(char *s)
{
    write_all(1, s, slen(s));
}

void format_long(long v, char *dst)
{
    long i;
    long j;
    if (v == 0) {
        dst[0] = 48;
        dst[1] = 0;
        return;
    }
    i = 0;
    while (v > 0) {
        num_rev[i] = 48 + (v % 10);
        v = v / 10;
        i = i + 1;
    }
    j = 0;
    while (i > 0) {
        i = i - 1;
        dst[j] = num_rev[i];
        j = j + 1;
    }
    dst[j] = 0;
}

void say_err_line(long line_no, char *msg)
{
    say_err("ERR line ");
    format_long(line_no, num_buf);
    say_err(num_buf);
    say_err(": ");
    say_err(msg);
    say_err("\n");
}

void format_8(long n, char *dst)
{
    long i;
    long v;
    v = n;
    i = 7;
    while (i >= 0) {
        dst[i] = 48 + (v % 10);
        v = v / 10;
        i = i - 1;
    }
    dst[8] = 0;
}

void sha256_hex(char *p, long n, char *hex_out)
{
    long i;
    long hi;
    long lo;
    unsigned long un;
    un = n;
    kct_sha256(p, un, sha_raw);
    i = 0;
    while (i < 32) {
        hi = (sha_raw[i] >> 4) & 15;
        lo = sha_raw[i] & 15;
        if (hi < 10) hex_out[i * 2] = 48 + hi;
        else hex_out[i * 2] = 87 + hi;
        if (lo < 10) hex_out[i * 2 + 1] = 48 + lo;
        else hex_out[i * 2 + 1] = 87 + lo;
        i = i + 1;
    }
    hex_out[64] = 0;
}

long is_hex64(char *p, long n)
{
    long i;
    long c;
    if (n != 64) return 0;
    i = 0;
    while (i < 64) {
        c = p[i];
        if (!((c >= 48 && c <= 57) || (c >= 97 && c <= 102))) return 0;
        i = i + 1;
    }
    return 1;
}

void copy_bytes(char *dst, char *src, long n)
{
    long i;
    i = 0;
    while (i < n) {
        dst[i] = src[i];
        i = i + 1;
    }
}

/* Read entire file into buf up to cap-1 bytes. Returns length >= 0, or -1 if open failed, -2 if too large. */
long read_file_all(char *path, char *buf, long cap)
{
    long fd;
    long total;
    long k;
    fd = sys_open(path, 0, 0);
    if (fd < 0) return -1;
    total = 0;
    while (1) {
        if (total >= cap - 1) {
            /* check if more bytes remain */
            k = sys_read(fd, num_buf, 1);
            sys_close(fd);
            if (k > 0) return -2;
            buf[total] = 0;
            return total;
        }
        k = sys_read(fd, buf + total, (cap - 1) - total);
        if (k < 0) {
            sys_close(fd);
            return -1;
        }
        if (k == 0) break;
        total = total + k;
    }
    sys_close(fd);
    buf[total] = 0;
    return total;
}

/* Build path: <store>/<tail> */
long join_path(char *store, char *tail, char *dst, long cap)
{
    long a;
    long b;
    long need;
    a = slen(store);
    b = slen(tail);
    if (a == 0) return 0;
    while (a > 1 && store[a - 1] == 47) a = a - 1;
    need = a + 1 + b + 1;
    if (need > cap) return 0;
    copy_bytes(dst, store, a);
    dst[a] = 47;
    copy_bytes(dst + a + 1, tail, b);
    dst[a + 1 + b] = 0;
    return 1;
}

long make_cap_path(char *store, char *n8, char *dst, long cap)
{
    char tail[32];
    copy_bytes(tail, "capsule_", 8);
    copy_bytes(tail + 8, n8, 8);
    copy_bytes(tail + 16, ".cml.xml", 8);
    tail[24] = 0;
    return join_path(store, tail, dst, cap);
}

/* Parse an XML attribute value starting after opening '"'.
 * Checks valid 7-bit chars and escapes (&amp; &lt; &gt; &quot;).
 * Advances *pos_p to the index AFTER closing '"'.
 * Stores start and len of attribute value text. Returns 1 ok, 0 bad.
 */
long parse_attr_val(char *buf, long len, long *pos_p, long *vstart_p, long *vlen_p)
{
    long p;
    long start;
    long c;
    p = *pos_p;
    start = p;
    while (p < len) {
        c = buf[p];
        if (c == 34) {
            *vstart_p = start;
            *vlen_p = p - start;
            *pos_p = p + 1;
            return 1;
        }
        if (c == 60 || c == 62 || c < 32 || c > 126) return 0;
        if (c == 38) {
            /* &amp; &lt; &gt; &quot; */
            if (p + 4 < len && buf[p + 1] == 97 && buf[p + 2] == 109 && buf[p + 3] == 112 && buf[p + 4] == 59) {
                p = p + 5;
            } else if (p + 3 < len && buf[p + 1] == 108 && buf[p + 2] == 116 && buf[p + 3] == 59) {
                p = p + 4;
            } else if (p + 3 < len && buf[p + 1] == 103 && buf[p + 2] == 116 && buf[p + 3] == 59) {
                p = p + 4;
            } else if (p + 5 < len && buf[p + 1] == 113 && buf[p + 2] == 117 && buf[p + 3] == 111 && buf[p + 4] == 116 && buf[p + 5] == 59) {
                p = p + 6;
            } else {
                return 0;
            }
        } else {
            p = p + 1;
        }
    }
    return 0;
}

long match_lit(char *buf, long len, long p, char *lit)
{
    long i;
    i = 0;
    while (lit[i]) {
        if (p + i >= len) return 0;
        if (buf[p + i] != lit[i]) return 0;
        i = i + 1;
    }
    return 1;
}

long slice_eq_lit(char *buf, long off, long n, char *lit)
{
    long i;
    long ln;
    ln = slen(lit);
    if (n != ln) return 0;
    i = 0;
    while (i < n) {
        if (buf[off + i] != lit[i]) return 0;
        i = i + 1;
    }
    return 1;
}

long add_sibling(long depth, char *buf, long off, long n)
{
    long i;
    long j;
    long eq;
    i = 0;
    while (i < sib_cnt) {
        if (sib_dep[i] == depth && sib_len[i] == n) {
            eq = 1;
            j = 0;
            while (j < n) {
                if (sib_buf[sib_off[i] + j] != buf[off + j]) {
                    eq = 0;
                    break;
                }
                j = j + 1;
            }
            if (eq) return 0;
        }
        i = i + 1;
    }
    if (sib_cnt >= SIB_MAX) return 0;
    if (sib_used + n > SIB_BUF_CAP) return 0;
    sib_off[sib_cnt] = sib_used;
    sib_len[sib_cnt] = n;
    sib_dep[sib_cnt] = depth;
    copy_bytes(sib_buf + sib_used, buf + off, n);
    sib_used = sib_used + n;
    sib_cnt = sib_cnt + 1;
    return 1;
}

void pop_siblings(long depth)
{
    while (sib_cnt > 0 && sib_dep[sib_cnt - 1] == depth) {
        sib_cnt = sib_cnt - 1;
        sib_used = sib_off[sib_cnt];
    }
}

/* Validate one-shape XML file whose root is <item name="capsule">.
 * Returns 1 if valid, 0 if invalid.
 */
long validate_capsule_xml(char *buf, long len)
{
    long i;
    long p;
    long depth;
    long seen_root;
    long root_closed;
    long top_children;
    long nstart;
    long nlen;
    long vstart;
    long vlen;
    long has_val;
    long has_ref;
    long self_close;
    long c;

    if (len <= 0) return 0;
    if (buf[len - 1] != 10) return 0;

    i = 0;
    while (i < len) {
        c = buf[i];
        if (!(c == 9 || c == 10 || (c >= 32 && c <= 126))) return 0;
        i = i + 1;
    }

    sib_cnt = 0;
    sib_used = 0;
    depth = 0;
    seen_root = 0;
    root_closed = 0;
    top_children = 0;
    g_root_line_end = 0;
    g_root_self_close = 0;
    g_has_top_prev = 0;
    g_first_child_is_prev = 0;
    g_first_prev_len = 0;
    g_first_prev_val[0] = 0;

    p = 0;
    while (p < len) {
        while (p < len && (buf[p] == 32 || buf[p] == 9)) p = p + 1;
        if (p >= len || buf[p] == 10) return 0;
        if (root_closed) return 0;

        if (match_lit(buf, len, p, "</item>")) {
            p = p + 7;
            if (p >= len || buf[p] != 10) return 0;
            p = p + 1;
            if (depth <= 0) return 0;
            pop_siblings(depth);
            depth = depth - 1;
            if (depth == 0) root_closed = 1;
        } else if (match_lit(buf, len, p, "<item name=\"")) {
            p = p + 12;
            if (!parse_attr_val(buf, len, &p, &nstart, &nlen)) return 0;
            if (nlen <= 0) return 0;

            has_val = 0;
            has_ref = 0;
            vstart = 0;
            vlen = 0;
            if (p < len && buf[p] == 32) {
                p = p + 1;
                if (match_lit(buf, len, p, "value=\"")) {
                    p = p + 7;
                    if (!parse_attr_val(buf, len, &p, &vstart, &vlen)) return 0;
                    has_val = 1;
                } else if (match_lit(buf, len, p, "ref=\"")) {
                    p = p + 5;
                    if (!parse_attr_val(buf, len, &p, &vstart, &vlen)) return 0;
                    if (vlen <= 0 || buf[vstart] != 47) return 0;
                    has_ref = 1;
                } else {
                    return 0;
                }
            }

            self_close = 0;
            if (match_lit(buf, len, p, "/>")) {
                p = p + 2;
                self_close = 1;
            } else if (p < len && buf[p] == 62) {
                p = p + 1;
                self_close = 0;
            } else {
                return 0;
            }

            if (p >= len || buf[p] != 10) return 0;
            p = p + 1;

            if (!seen_root) {
                if (!slice_eq_lit(buf, nstart, nlen, "capsule")) return 0;
                if (has_val || has_ref) return 0;
                seen_root = 1;
                g_root_line_end = p;
                g_root_self_close = self_close;
                if (self_close) {
                    root_closed = 1;
                } else {
                    depth = 1;
                }
            } else {
                if (depth <= 0) return 0;
                if (!add_sibling(depth, buf, nstart, nlen)) return 0;
                if (depth == 1) {
                    top_children = top_children + 1;
                    if (slice_eq_lit(buf, nstart, nlen, "prev")) {
                        g_has_top_prev = 1;
                        if (top_children == 1 && self_close && has_val && !has_ref && vlen < 120) {
                            g_first_child_is_prev = 1;
                            copy_bytes(g_first_prev_val, buf + vstart, vlen);
                            g_first_prev_val[vlen] = 0;
                            g_first_prev_len = vlen;
                        }
                    }
                }
                if (!self_close) {
                    depth = depth + 1;
                    if (depth >= DEPTH_MAX) return 0;
                }
            }
        } else {
            return 0;
        }
    }

    if (!seen_root || !root_closed || depth != 0) return 0;
    return 1;
}

/* Verify existing CHAIN.txt and all capsules in <store>.
 * If chain_missing_ok == 1 and CHAIN.txt does not exist: returns 0 (0 capsules),
 * sets prev_cap_sha = "none", prev_line_sha = "none".
 * On valid chain of K capsules: returns K (>= 1), sets prev_cap_sha to capsule K's sha,
 * prev_line_sha to sha256(line K without newline).
 * On failure: prints reason naming first failing line to stderr, returns -1.
 */
long verify_store(char *store, long chain_missing_ok)
{
    long clen;
    long pos;
    long lstart;
    long lend;
    long line_no;
    long expect_n;
    long flen;
    long i;
    char exp_n8[16];
    char expect_prev_cap[65];
    char expect_prev_line[65];

    if (!join_path(store, "CHAIN.txt", path_buf, PATH_CAP)) {
        say_err("ERR: store path too long\n");
        return -1;
    }
    clen = read_file_all(path_buf, chain_buf, CHAIN_CAP);
    if (clen == -1) {
        if (chain_missing_ok) {
            copy_bytes(prev_cap_sha, "none", 5);
            copy_bytes(prev_line_sha, "none", 5);
            return 0;
        }
        say_err("ERR line 1: cannot open CHAIN.txt\n");
        return -1;
    }
    if (clen == -2) {
        say_err("ERR: CHAIN.txt too large\n");
        return -1;
    }
    if (clen == 0) {
        say_err("ERR line 1: CHAIN.txt is empty\n");
        return -1;
    }

    copy_bytes(expect_prev_cap, "none", 5);
    copy_bytes(expect_prev_line, "none", 5);

    pos = 0;
    line_no = 0;
    while (pos < clen) {
        line_no = line_no + 1;
        lstart = pos;
        while (pos < clen && chain_buf[pos] != 10) pos = pos + 1;
        if (pos >= clen) {
            say_err_line(line_no, "CHAIN.txt line missing trailing newline");
            return -1;
        }
        lend = pos;
        pos = pos + 1;

        /* Expected format: "<8 digits> <64 hex> <none or 64 hex>" */
        if (line_no == 1) {
            if (lend - lstart != 78) {
                say_err_line(line_no, "bad CHAIN line length");
                return -1;
            }
        } else {
            if (lend - lstart != 138) {
                say_err_line(line_no, "bad CHAIN line length");
                return -1;
            }
        }

        expect_n = line_no;
        format_8(expect_n, exp_n8);
        i = 0;
        while (i < 8) {
            if (chain_buf[lstart + i] != exp_n8[i]) {
                say_err_line(line_no, "capsule number sequence mismatch");
                return -1;
            }
            i = i + 1;
        }
        if (chain_buf[lstart + 8] != 32 || chain_buf[lstart + 73] != 32) {
            say_err_line(line_no, "bad CHAIN delimiter");
            return -1;
        }

        copy_bytes(cur_cap_sha, chain_buf + lstart + 9, 64);
        cur_cap_sha[64] = 0;
        if (!is_hex64(cur_cap_sha, 64)) {
            say_err_line(line_no, "invalid capsule sha256 hex");
            return -1;
        }

        if (line_no == 1) {
            if (!slice_eq_lit(chain_buf, lstart + 74, 4, "none")) {
                say_err_line(line_no, "line 1 prev chain hash must be none");
                return -1;
            }
        } else {
            copy_bytes(cur_line_sha, chain_buf + lstart + 74, 64);
            cur_line_sha[64] = 0;
            if (!streq(cur_line_sha, expect_prev_line)) {
                say_err_line(line_no, "prev chain line sha256 mismatch");
                return -1;
            }
        }

        /* Read capsule file and verify sha256 + XML + prev child */
        if (!make_cap_path(store, exp_n8, path_buf, PATH_CAP)) {
            say_err_line(line_no, "capsule path too long");
            return -1;
        }
        flen = read_file_all(path_buf, file_buf, FILE_CAP);
        if (flen < 0) {
            say_err_line(line_no, "missing or unreadable capsule file");
            return -1;
        }

        sha256_hex(file_buf, flen, hex_tmp);
        if (!streq(hex_tmp, cur_cap_sha)) {
            say_err_line(line_no, "capsule file sha256 mismatch");
            return -1;
        }

        if (!validate_capsule_xml(file_buf, flen)) {
            say_err_line(line_no, "capsule file is not valid one-shape XML");
            return -1;
        }

        if (!g_first_child_is_prev || !streq(g_first_prev_val, expect_prev_cap)) {
            say_err_line(line_no, "capsule prev child mismatch");
            return -1;
        }

        /* Update expected values for next line */
        copy_bytes(expect_prev_cap, cur_cap_sha, 65);
        sha256_hex(chain_buf + lstart, lend - lstart, expect_prev_line);
    }

    copy_bytes(prev_cap_sha, expect_prev_cap, 65);
    copy_bytes(prev_line_sha, expect_prev_line, 65);
    return line_no;
}

long do_seal(char *store, char *draft)
{
    long k;
    long dlen;
    long next_n;
    long out_len;
    long fd;
    long prev_tag_len;
    long llen;
    long p;
    char prev_tag[128];

    /* First verify existing store chain so we never append to a damaged store */
    k = verify_store(store, 1);
    if (k < 0) return 1;
    if (k >= 99999999) {
        say_err("ERR: store full\n");
        return 1;
    }
    next_n = k + 1;

    dlen = read_file_all(draft, file_buf, FILE_CAP);
    if (dlen < 0) {
        say_err("ERR: cannot read draft\n");
        return 1;
    }

    if (!validate_capsule_xml(file_buf, dlen)) {
        say_err("ERR: draft is not valid one-shape capsule XML\n");
        return 1;
    }
    if (g_has_top_prev) {
        say_err("ERR: draft already has a top-level prev child\n");
        return 1;
    }

    /* Build <item name="prev" value="..."/>\n */
    p = 0;
    copy_bytes(prev_tag + p, "<item name=\"prev\" value=\"", 25);
    p = p + 25;
    copy_bytes(prev_tag + p, prev_cap_sha, slen(prev_cap_sha));
    p = p + slen(prev_cap_sha);
    copy_bytes(prev_tag + p, "\"/>\n", 4);
    p = p + 4;
    prev_tag_len = p;

    /* Assemble sealed capsule into out_buf */
    out_len = 0;
    if (g_root_self_close) {
        if (23 + prev_tag_len + 8 >= FILE_CAP) {
            say_err("ERR: sealed capsule too large\n");
            return 1;
        }
        copy_bytes(out_buf + out_len, "<item name=\"capsule\">\n", 22);
        out_len = out_len + 22;
        copy_bytes(out_buf + out_len, prev_tag, prev_tag_len);
        out_len = out_len + prev_tag_len;
        copy_bytes(out_buf + out_len, "</item>\n", 8);
        out_len = out_len + 8;
    } else {
        if (dlen + prev_tag_len >= FILE_CAP) {
            say_err("ERR: sealed capsule too large\n");
            return 1;
        }
        copy_bytes(out_buf + out_len, file_buf, g_root_line_end);
        out_len = out_len + g_root_line_end;
        copy_bytes(out_buf + out_len, prev_tag, prev_tag_len);
        out_len = out_len + prev_tag_len;
        copy_bytes(out_buf + out_len, file_buf + g_root_line_end, dlen - g_root_line_end);
        out_len = out_len + (dlen - g_root_line_end);
    }

    format_8(next_n, n_str);
    if (!make_cap_path(store, n_str, path_buf, PATH_CAP)) {
        say_err("ERR: capsule path too long\n");
        return 1;
    }

    /* Create new capsule file with O_WRONLY|O_CREAT|O_EXCL (193) */
    fd = sys_open(path_buf, 193, 420);
    if (fd < 0) {
        say_err("ERR: cannot create capsule file (already exists or bad store)\n");
        return 1;
    }
    write_all(fd, out_buf, out_len);
    sys_close(fd);

    /* Compute sha256 of sealed capsule and append to CHAIN.txt */
    sha256_hex(out_buf, out_len, cur_cap_sha);

    llen = 0;
    copy_bytes(line_buf + llen, n_str, 8);
    llen = llen + 8;
    line_buf[llen] = 32;
    llen = llen + 1;
    copy_bytes(line_buf + llen, cur_cap_sha, 64);
    llen = llen + 64;
    line_buf[llen] = 32;
    llen = llen + 1;
    copy_bytes(line_buf + llen, prev_line_sha, slen(prev_line_sha));
    llen = llen + slen(prev_line_sha);
    line_buf[llen] = 10;
    llen = llen + 1;

    if (!join_path(store, "CHAIN.txt", path_buf, PATH_CAP)) {
        say_err("ERR: chain path too long\n");
        return 1;
    }
    fd = sys_open(path_buf, 1089, 420);
    if (fd < 0) {
        say_err("ERR: cannot append to CHAIN.txt\n");
        return 1;
    }
    write_all(fd, line_buf, llen);
    sys_close(fd);

    say_out("sealed ");
    say_out(n_str);
    say_out(" ");
    say_out(cur_cap_sha);
    say_out("\n");
    return 0;
}

long parse_pos_n(char *s)
{
    long i;
    long v;
    long n;
    n = slen(s);
    if (n <= 0 || n > 8) return -1;
    v = 0;
    i = 0;
    while (i < n) {
        if (s[i] < 48 || s[i] > 57) return -1;
        v = v * 10 + (s[i] - 48);
        i = i + 1;
    }
    if (v <= 0) return -1;
    return v;
}

long do_copy(char *store, char *n_arg, char *out_path)
{
    long n;
    long flen;
    long fd;
    n = parse_pos_n(n_arg);
    if (n < 0) {
        say_err("ERR: invalid capsule number\n");
        return 2;
    }
    format_8(n, n_str);
    if (!make_cap_path(store, n_str, path_buf, PATH_CAP)) {
        say_err("ERR: capsule path too long\n");
        return 1;
    }
    flen = read_file_all(path_buf, file_buf, FILE_CAP);
    if (flen < 0) {
        say_err("ERR: cannot read capsule\n");
        return 1;
    }
    fd = sys_open(out_path, 193, 420);
    if (fd < 0) {
        say_err("ERR: cannot create output file (already exists or bad path)\n");
        return 1;
    }
    write_all(fd, file_buf, flen);
    sys_close(fd);
    return 0;
}

long main(void)
{
    long argc;
    long k;
    struct kct_obj o;

    argc = kct_argc();
    if (argc < 3) {
        say_err("usage: kct_capsule seal <store> <draft> | verify <store> | copy <store> <n> <out>\n");
        return 2;
    }

    o.base = cmd_buf;
    o.cap = 32;
    if (kct_arg(1, &o) < 0) return 2;

    if (streq(cmd_buf, "seal")) {
        if (argc != 4) {
            say_err("usage: kct_capsule seal <store> <draft>\n");
            return 2;
        }
        o.base = arg1_buf;
        o.cap = PATH_CAP;
        if (kct_arg(2, &o) < 0) return 2;
        o.base = arg2_buf;
        o.cap = PATH_CAP;
        if (kct_arg(3, &o) < 0) return 2;
        return do_seal(arg1_buf, arg2_buf);
    }

    if (streq(cmd_buf, "verify")) {
        if (argc != 3) {
            say_err("usage: kct_capsule verify <store>\n");
            return 2;
        }
        o.base = arg1_buf;
        o.cap = PATH_CAP;
        if (kct_arg(2, &o) < 0) return 2;
        k = verify_store(arg1_buf, 0);
        if (k < 0) return 1;
        say_out("OK ");
        format_long(k, num_buf);
        say_out(num_buf);
        say_out("\n");
        return 0;
    }

    if (streq(cmd_buf, "copy")) {
        if (argc != 5) {
            say_err("usage: kct_capsule copy <store> <n> <out>\n");
            return 2;
        }
        o.base = arg1_buf;
        o.cap = PATH_CAP;
        if (kct_arg(2, &o) < 0) return 2;
        o.base = arg2_buf;
        o.cap = PATH_CAP;
        if (kct_arg(3, &o) < 0) return 2;
        o.base = arg3_buf;
        o.cap = PATH_CAP;
        if (kct_arg(4, &o) < 0) return 2;
        return do_copy(arg1_buf, arg2_buf, arg3_buf);
    }

    say_err("usage: kct_capsule seal <store> <draft> | verify <store> | copy <store> <n> <out>\n");
    return 2;
}
