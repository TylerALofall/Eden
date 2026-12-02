/* kct_recall.c - Brick 2 of kct/team/WO_SHAKTI_LOOP_BRICKS_1.txt (recall by her words).
 * Built with the frozen KCT chain from the Eden trunk root.
 *
 * Usage:
 *   kct_recall <store> <words file> <N> <out>
 *
 * Verifies <store>/CHAIN.txt and every capsule (SHA-256, one-shape XML, prev chain link)
 * before reading <words file> or writing <out>; refuses (exit 1, nothing written) on any break.
 * Refuses (exit 1) any capsule with an unescaped value="..." >= 65536 bytes (VAL_CAP).
 * Reads <words file> (one 7-bit non-space word per line, deduplicated).
 * Scores each capsule by the number of distinct listed words appearing as whole words
 * (bounded by space byte 32 or value ends) in its unescaped value="..." attributes.
 * Writes up to N scoring capsules (score > 0) to <out> (flags 193: never overwrites):
 *   <item name="recall">
 *   <item name="1" ref="/store/capsule_00000007">
 *   <item name="score" value="3"/>
 *   </item>
 *   </item>
 * Highest score first; tie goes to LOWER capsule number; score 0 never listed.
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
#define OUT_CAP 1048576
#define SIB_BUF_CAP 262144
#define SIB_MAX 4096
#define DEPTH_MAX 64
#define PATH_CAP 4096
#define WORD_POOL_CAP 262144
#define WORD_MAX 4096
#define CAP_MAX 16384
#define VAL_CAP 65536

char arg_store[PATH_CAP];
char arg_words[PATH_CAP];
char arg_n[64];
char arg_out[PATH_CAP];
char path_buf[PATH_CAP];

char chain_buf[CHAIN_CAP];
char file_buf[FILE_CAP];
char words_buf[FILE_CAP];
char out_buf[OUT_CAP];
char val_unesc[VAL_CAP];

char sib_buf[SIB_BUF_CAP];
long sib_off[SIB_MAX];
long sib_len[SIB_MAX];
long sib_dep[SIB_MAX];
long sib_cnt;
long sib_used;

char wpool[WORD_POOL_CAP];
long woff[WORD_MAX];
long wlen[WORD_MAX];
long wseen[WORD_MAX];
long wcnt;
long wpool_used;

long cap_score[CAP_MAX];
long cap_off[CAP_MAX];
long cap_len[CAP_MAX];
long rank_id[CAP_MAX];
long rank_sc[CAP_MAX];
long rank_cnt;

char sha_raw[32];
char hex_tmp[65];
char cur_cap_sha[65];
char cur_line_sha[65];
char num_buf[32];
char num_rev[32];
char n8_buf[16];

long g_first_child_is_prev;
char g_first_prev_val[128];
long g_cur_cap_idx;
long g_cur_score;
long g_scoring_mode;
long g_val_too_long;

long slen(char *s) { long n; n = 0; while (s[n]) n = n + 1; return n; }
long streq(char *a, char *b) { long i; i = 0; while (a[i] && a[i] == b[i]) i = i + 1; return a[i] == b[i]; }
void copy_bytes(char *dst, char *src, long n) { long i; i = 0; while (i < n) { dst[i] = src[i]; i = i + 1; } }

long write_all(long fd, char *p, long n)
{
    long k;
    while (n > 0) {
        k = sys_write(fd, p, n);
        if (k <= 0) return 0;
        p = p + k;
        n = n - k;
    }
    return 1;
}

void say_err(char *s) { write_all(2, s, slen(s)); }

void format_long(long v, char *dst)
{
    long i; long j;
    if (v == 0) { dst[0] = 48; dst[1] = 0; return; }
    i = 0; while (v > 0) { num_rev[i] = 48 + (v % 10); v = v / 10; i = i + 1; }
    j = 0; while (i > 0) { i = i - 1; dst[j] = num_rev[i]; j = j + 1; }
    dst[j] = 0;
}

void say_err_line(long line_no, char *msg)
{
    say_err("ERR line "); format_long(line_no, num_buf); say_err(num_buf);
    say_err(": "); say_err(msg); say_err("\n");
}

void format_8(long n, char *dst)
{
    long i; long v; v = n; i = 7;
    while (i >= 0) { dst[i] = 48 + (v % 10); v = v / 10; i = i - 1; }
    dst[8] = 0;
}

void sha256_hex(char *p, long n, char *hex_out)
{
    long i; long hi; long lo; unsigned long un; un = n;
    kct_sha256(p, un, sha_raw);
    i = 0;
    while (i < 32) {
        hi = (sha_raw[i] >> 4) & 15; lo = sha_raw[i] & 15;
        if (hi < 10) hex_out[i * 2] = 48 + hi; else hex_out[i * 2] = 87 + hi;
        if (lo < 10) hex_out[i * 2 + 1] = 48 + lo; else hex_out[i * 2 + 1] = 87 + lo;
        i = i + 1;
    }
    hex_out[64] = 0;
}

long is_hex64(char *p, long n)
{
    long i; long c;
    if (n != 64) return 0;
    i = 0;
    while (i < 64) {
        c = p[i];
        if (!((c >= 48 && c <= 57) || (c >= 97 && c <= 102))) return 0;
        i = i + 1;
    }
    return 1;
}

long read_file_all(char *path, char *buf, long cap)
{
    long fd; long total; long k;
    fd = sys_open(path, 0, 0);
    if (fd < 0) return -1;
    total = 0;
    while (1) {
        if (total >= cap - 1) {
            k = sys_read(fd, num_buf, 1);
            sys_close(fd);
            if (k > 0) return -2;
            buf[total] = 0;
            return total;
        }
        k = sys_read(fd, buf + total, (cap - 1) - total);
        if (k < 0) { sys_close(fd); return -1; }
        if (k == 0) break;
        total = total + k;
    }
    sys_close(fd);
    buf[total] = 0;
    return total;
}

long join_path(char *store, char *tail, char *dst, long cap)
{
    long a; long b;
    a = slen(store); b = slen(tail);
    if (a == 0) return 0;
    while (a > 1 && store[a - 1] == 47) a = a - 1;
    if (a + 1 + b + 1 > cap) return 0;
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

long match_lit(char *buf, long len, long p, char *lit)
{
    long i; i = 0;
    while (lit[i]) { if (p + i >= len || buf[p + i] != lit[i]) return 0; i = i + 1; }
    return 1;
}

long slice_eq_lit(char *buf, long off, long n, char *lit)
{
    long i; long ln; ln = slen(lit);
    if (n != ln) return 0;
    i = 0; while (i < n) { if (buf[off + i] != lit[i]) return 0; i = i + 1; }
    return 1;
}

long parse_attr_val(char *buf, long len, long *pos_p, long *vstart_p, long *vlen_p)
{
    long p; long start; long c;
    p = *pos_p; start = p;
    while (p < len) {
        c = buf[p];
        if (c == 34) { *vstart_p = start; *vlen_p = p - start; *pos_p = p + 1; return 1; }
        if (c == 60 || c == 62 || c < 32 || c > 126) return 0;
        if (c == 38) {
            if (p + 4 < len && buf[p + 1] == 97 && buf[p + 2] == 109 && buf[p + 3] == 112 && buf[p + 4] == 59) p = p + 5;
            else if (p + 3 < len && buf[p + 1] == 108 && buf[p + 2] == 116 && buf[p + 3] == 59) p = p + 4;
            else if (p + 3 < len && buf[p + 1] == 103 && buf[p + 2] == 116 && buf[p + 3] == 59) p = p + 4;
            else if (p + 5 < len && buf[p + 1] == 113 && buf[p + 2] == 117 && buf[p + 3] == 111 && buf[p + 4] == 116 && buf[p + 5] == 59) p = p + 6;
            else return 0;
        } else p = p + 1;
    }
    return 0;
}

long add_sibling(long depth, char *buf, long off, long n)
{
    long i; long j; long eq;
    i = 0;
    while (i < sib_cnt) {
        if (sib_dep[i] == depth && sib_len[i] == n) {
            eq = 1; j = 0;
            while (j < n) { if (sib_buf[sib_off[i] + j] != buf[off + j]) { eq = 0; break; } j = j + 1; }
            if (eq) return 0;
        }
        i = i + 1;
    }
    if (sib_cnt >= SIB_MAX || sib_used + n > SIB_BUF_CAP) return 0;
    sib_off[sib_cnt] = sib_used; sib_len[sib_cnt] = n; sib_dep[sib_cnt] = depth;
    copy_bytes(sib_buf + sib_used, buf + off, n);
    sib_used = sib_used + n; sib_cnt = sib_cnt + 1;
    return 1;
}

void pop_siblings(long depth)
{
    while (sib_cnt > 0 && sib_dep[sib_cnt - 1] == depth) {
        sib_cnt = sib_cnt - 1;
        sib_used = sib_off[sib_cnt];
    }
}

/* Unescapes value="..." into val_unesc; returns 0 if unescaped length >= VAL_CAP (F8 fix: never truncate). */
long score_value_attr(char *buf, long vstart, long vlen)
{
    long p; long end; long ulen; long ws; long we; long tlen; long wi; long j; long eq;
    p = vstart; end = vstart + vlen; ulen = 0;
    while (p < end) {
        if (ulen >= VAL_CAP - 1) {
            g_val_too_long = 1;
            return 0;
        }
        if (buf[p] == 38) {
            if (p + 4 < end && buf[p + 1] == 97 && buf[p + 2] == 109 && buf[p + 3] == 112 && buf[p + 4] == 59) {
                val_unesc[ulen] = 38; ulen = ulen + 1; p = p + 5;
            } else if (p + 3 < end && buf[p + 1] == 108 && buf[p + 2] == 116 && buf[p + 3] == 59) {
                val_unesc[ulen] = 60; ulen = ulen + 1; p = p + 4;
            } else if (p + 3 < end && buf[p + 1] == 103 && buf[p + 2] == 116 && buf[p + 3] == 59) {
                val_unesc[ulen] = 62; ulen = ulen + 1; p = p + 4;
            } else if (p + 5 < end && buf[p + 1] == 113 && buf[p + 2] == 117 && buf[p + 3] == 111 && buf[p + 4] == 116 && buf[p + 5] == 59) {
                val_unesc[ulen] = 34; ulen = ulen + 1; p = p + 6;
            } else {
                val_unesc[ulen] = buf[p]; ulen = ulen + 1; p = p + 1;
            }
        } else {
            val_unesc[ulen] = buf[p]; ulen = ulen + 1; p = p + 1;
        }
    }
    if (!g_scoring_mode) return 1;
    p = 0;
    while (p < ulen) {
        while (p < ulen && val_unesc[p] == 32) p = p + 1;
        if (p >= ulen) break;
        ws = p;
        while (p < ulen && val_unesc[p] != 32) p = p + 1;
        we = p;
        tlen = we - ws;
        wi = 0;
        while (wi < wcnt) {
            if (wseen[wi] != g_cur_cap_idx && wlen[wi] == tlen) {
                eq = 1; j = 0;
                while (j < tlen) {
                    if (wpool[woff[wi] + j] != val_unesc[ws + j]) { eq = 0; break; }
                    j = j + 1;
                }
                if (eq) { wseen[wi] = g_cur_cap_idx; g_cur_score = g_cur_score + 1; }
            }
            wi = wi + 1;
        }
    }
    return 1;
}

long validate_and_score_xml(char *buf, long len)
{
    long i; long p; long depth; long seen_root; long root_closed; long top_children;
    long nstart; long nlen; long vstart; long vlen; long has_val; long has_ref; long self_close; long c;

    if (len <= 0 || buf[len - 1] != 10) return 0;
    i = 0;
    while (i < len) {
        c = buf[i];
        if (!(c == 9 || c == 10 || (c >= 32 && c <= 126))) return 0;
        i = i + 1;
    }

    sib_cnt = 0; sib_used = 0; depth = 0; seen_root = 0; root_closed = 0; top_children = 0;
    g_first_child_is_prev = 0; g_first_prev_val[0] = 0; g_cur_score = 0; g_val_too_long = 0;

    p = 0;
    while (p < len) {
        while (p < len && (buf[p] == 32 || buf[p] == 9)) p = p + 1;
        if (p >= len || buf[p] == 10 || root_closed) return 0;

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
            if (!parse_attr_val(buf, len, &p, &nstart, &nlen) || nlen <= 0) return 0;
            has_val = 0; has_ref = 0; vstart = 0; vlen = 0;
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
                } else return 0;
            }
            self_close = 0;
            if (match_lit(buf, len, p, "/>")) { p = p + 2; self_close = 1; }
            else if (p < len && buf[p] == 62) { p = p + 1; self_close = 0; }
            else return 0;

            if (p >= len || buf[p] != 10) return 0;
            p = p + 1;

            if (!seen_root) {
                if (!slice_eq_lit(buf, nstart, nlen, "capsule") || has_val || has_ref) return 0;
                seen_root = 1;
                if (self_close) root_closed = 1; else depth = 1;
            } else {
                if (depth <= 0 || !add_sibling(depth, buf, nstart, nlen)) return 0;
                if (depth == 1) {
                    top_children = top_children + 1;
                    if (top_children == 1 && slice_eq_lit(buf, nstart, nlen, "prev") && self_close && has_val && !has_ref && vlen < 120) {
                        g_first_child_is_prev = 1;
                        copy_bytes(g_first_prev_val, buf + vstart, vlen);
                        g_first_prev_val[vlen] = 0;
                    }
                }
                if (has_val) {
                    if (!score_value_attr(buf, vstart, vlen)) return 0;
                }
                if (!self_close) {
                    depth = depth + 1;
                    if (depth >= DEPTH_MAX) return 0;
                }
            }
        } else return 0;
    }

    if (!seen_root || !root_closed || depth != 0) return 0;
    return 1;
}

long load_words(char *wpath)
{
    long len; long pos; long lstart; long lend; long n; long i; long j; long eq; long dup; long c;
    wcnt = 0; wpool_used = 0;
    len = read_file_all(wpath, words_buf, FILE_CAP);
    if (len == -1) { say_err("ERR: cannot open words file\n"); return 0; }
    if (len == -2) { say_err("ERR: words file too large\n"); return 0; }
    if (len == 0) return 1;
    if (words_buf[len - 1] != 10) { say_err("ERR: words file missing trailing newline\n"); return 0; }

    pos = 0;
    while (pos < len) {
        lstart = pos;
        while (pos < len && words_buf[pos] != 10) pos = pos + 1;
        lend = pos; pos = pos + 1;
        n = lend - lstart;
        if (n <= 0) { say_err("ERR: empty line in words file\n"); return 0; }
        i = 0;
        while (i < n) {
            c = words_buf[lstart + i];
            if (c < 33 || c > 126) { say_err("ERR: invalid byte in words file (must be 33-126)\n"); return 0; }
            i = i + 1;
        }
        dup = 0; i = 0;
        while (i < wcnt) {
            if (wlen[i] == n) {
                eq = 1; j = 0;
                while (j < n) { if (wpool[woff[i] + j] != words_buf[lstart + j]) { eq = 0; break; } j = j + 1; }
                if (eq) { dup = 1; break; }
            }
            i = i + 1;
        }
        if (!dup) {
            if (wcnt >= WORD_MAX || wpool_used + n > WORD_POOL_CAP) { say_err("ERR: too many words\n"); return 0; }
            woff[wcnt] = wpool_used; wlen[wcnt] = n; wseen[wcnt] = 0;
            copy_bytes(wpool + wpool_used, words_buf + lstart, n);
            wpool_used = wpool_used + n; wcnt = wcnt + 1;
        }
    }
    return 1;
}

long parse_nonneg(char *s)
{
    long i; long n; long v;
    n = slen(s);
    if (n <= 0 || n > 9) return -1;
    v = 0; i = 0;
    while (i < n) { if (s[i] < 48 || s[i] > 57) return -1; v = v * 10 + (s[i] - 48); i = i + 1; }
    return v;
}

long out_append(long pos, char *s)
{
    long n; n = slen(s);
    if (pos + n >= OUT_CAP) return -1;
    copy_bytes(out_buf + pos, s, n);
    return pos + n;
}

long main(void)
{
    long argc; long lim_n; long clen; long pos; long lstart; long lend; long line_no;
    long flen; long i; long j; long tmp_id; long tmp_sc; long out_len; long emit_n; long fd;
    char exp_n8[16]; char expect_prev_cap[65]; char expect_prev_line[65];
    struct kct_obj o;

    argc = kct_argc();
    if (argc != 5) { say_err("usage: kct_recall <store> <words file> <N> <out>\n"); return 2; }

    o.base = arg_store; o.cap = PATH_CAP; if (kct_arg(1, &o) < 0) return 2;
    o.base = arg_words; o.cap = PATH_CAP; if (kct_arg(2, &o) < 0) return 2;
    o.base = arg_n; o.cap = 64; if (kct_arg(3, &o) < 0) return 2;
    o.base = arg_out; o.cap = PATH_CAP; if (kct_arg(4, &o) < 0) return 2;

    lim_n = parse_nonneg(arg_n);
    if (lim_n < 0) { say_err("ERR: invalid N\n"); return 2; }

    /* F9 fix: verify store and CHAIN.txt BEFORE reading words file */
    if (!join_path(arg_store, "CHAIN.txt", path_buf, PATH_CAP)) { say_err("ERR: store path too long\n"); return 1; }
    clen = read_file_all(path_buf, chain_buf, CHAIN_CAP);
    if (clen <= 0) { say_err("ERR line 1: missing, empty, or unreadable CHAIN.txt\n"); return 1; }

    copy_bytes(expect_prev_cap, "none", 5);
    copy_bytes(expect_prev_line, "none", 5);
    g_scoring_mode = 0;

    pos = 0; line_no = 0;
    while (pos < clen) {
        line_no = line_no + 1;
        if (line_no >= CAP_MAX) { say_err_line(line_no, "too many capsules"); return 1; }
        lstart = pos;
        while (pos < clen && chain_buf[pos] != 10) pos = pos + 1;
        if (pos >= clen) { say_err_line(line_no, "CHAIN.txt missing trailing newline"); return 1; }
        lend = pos; pos = pos + 1;
        if (line_no == 1) { if (lend - lstart != 78) { say_err_line(line_no, "bad CHAIN line length"); return 1; } }
        else { if (lend - lstart != 138) { say_err_line(line_no, "bad CHAIN line length"); return 1; } }

        format_8(line_no, exp_n8);
        i = 0; while (i < 8) { if (chain_buf[lstart + i] != exp_n8[i]) { say_err_line(line_no, "capsule number sequence mismatch"); return 1; } i = i + 1; }
        if (chain_buf[lstart + 8] != 32 || chain_buf[lstart + 73] != 32) { say_err_line(line_no, "bad CHAIN delimiter"); return 1; }

        copy_bytes(cur_cap_sha, chain_buf + lstart + 9, 64); cur_cap_sha[64] = 0;
        if (!is_hex64(cur_cap_sha, 64)) { say_err_line(line_no, "invalid capsule sha256 hex"); return 1; }
        if (line_no == 1) {
            if (!slice_eq_lit(chain_buf, lstart + 74, 4, "none")) { say_err_line(line_no, "line 1 prev chain hash must be none"); return 1; }
        } else {
            copy_bytes(cur_line_sha, chain_buf + lstart + 74, 64); cur_line_sha[64] = 0;
            if (!streq(cur_line_sha, expect_prev_line)) { say_err_line(line_no, "prev chain line sha256 mismatch"); return 1; }
        }

        if (!make_cap_path(arg_store, exp_n8, path_buf, PATH_CAP)) { say_err_line(line_no, "capsule path too long"); return 1; }
        flen = read_file_all(path_buf, file_buf, FILE_CAP);
        if (flen < 0) { say_err_line(line_no, "missing or unreadable capsule file"); return 1; }
        sha256_hex(file_buf, flen, hex_tmp);
        if (!streq(hex_tmp, cur_cap_sha)) { say_err_line(line_no, "capsule file sha256 mismatch"); return 1; }

        if (!validate_and_score_xml(file_buf, flen)) {
            if (g_val_too_long) say_err_line(line_no, "capsule value exceeds 65535 bytes");
            else say_err_line(line_no, "capsule file is not valid one-shape XML");
            return 1;
        }
        if (!g_first_child_is_prev || !streq(g_first_prev_val, expect_prev_cap)) { say_err_line(line_no, "capsule prev child mismatch"); return 1; }

        copy_bytes(expect_prev_cap, cur_cap_sha, 65);
        sha256_hex(chain_buf + lstart, lend - lstart, expect_prev_line);
    }

    if (!load_words(arg_words)) return 1;

    /* Second pass: score verified capsules */
    g_scoring_mode = 1;
    i = 1;
    while (i <= line_no) {
        format_8(i, exp_n8);
        make_cap_path(arg_store, exp_n8, path_buf, PATH_CAP);
        flen = read_file_all(path_buf, file_buf, FILE_CAP);
        g_cur_cap_idx = i;
        validate_and_score_xml(file_buf, flen);
        cap_score[i] = g_cur_score;
        i = i + 1;
    }

    rank_cnt = 0; i = 1;
    while (i <= line_no) {
        if (cap_score[i] > 0) { rank_id[rank_cnt] = i; rank_sc[rank_cnt] = cap_score[i]; rank_cnt = rank_cnt + 1; }
        i = i + 1;
    }
    i = 0;
    while (i < rank_cnt) {
        j = i + 1;
        while (j < rank_cnt) {
            if (rank_sc[j] > rank_sc[i] || (rank_sc[j] == rank_sc[i] && rank_id[j] < rank_id[i])) {
                tmp_id = rank_id[i]; tmp_sc = rank_sc[i];
                rank_id[i] = rank_id[j]; rank_sc[i] = rank_sc[j];
                rank_id[j] = tmp_id; rank_sc[j] = tmp_sc;
            }
            j = j + 1;
        }
        i = i + 1;
    }

    emit_n = rank_cnt;
    if (lim_n < emit_n) emit_n = lim_n;

    out_len = 0;
    out_len = out_append(out_len, "<item name=\"recall\">\n");
    if (out_len < 0) { say_err("ERR: output too large\n"); return 1; }
    i = 0;
    while (i < emit_n) {
        out_len = out_append(out_len, "<item name=\""); format_long(i + 1, num_buf); out_len = out_append(out_len, num_buf);
        out_len = out_append(out_len, "\" ref=\"/store/capsule_"); format_8(rank_id[i], n8_buf); out_len = out_append(out_len, n8_buf);
        out_len = out_append(out_len, "\">\n<item name=\"score\" value=\""); format_long(rank_sc[i], num_buf); out_len = out_append(out_len, num_buf);
        out_len = out_append(out_len, "\"/>\n</item>\n");
        if (out_len < 0) { say_err("ERR: output too large\n"); return 1; }
        i = i + 1;
    }
    out_len = out_append(out_len, "</item>\n");
    if (out_len < 0) { say_err("ERR: output too large\n"); return 1; }

    fd = sys_open(arg_out, 193, 420);
    if (fd < 0) { say_err("ERR: cannot create output file (already exists or bad path)\n"); return 1; }
    if (!write_all(fd, out_buf, out_len)) { sys_close(fd); say_err("ERR: short write on output\n"); return 1; }
    sys_close(fd);
    return 0;
}
