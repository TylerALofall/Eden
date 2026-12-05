/* g1_shared_contract.c - Stage 3 Canonical G1 Shared Contract (WO01-03).
 * Pure 5-syscall KCT C99; zero heap, zero float, zero libc, zero STONE edits.
 * Joined onto each of the 4 G1 module bodies via authorized kct_tu_join.
 */
struct kct_obj { char *base; long cap; };
long sys_open(char *path, long flags, long mode);
long sys_read(long fd, char *buf, long n);
long sys_write(long fd, char *buf, long n);
long sys_close(long fd);
#include "kct_argc.c"
#include "kct_arg.c"
#include "kct_sha256.c"

#define PATH_CAP 1024
#define CTX_CAP 16384
#define FILE_CAP 65536
#define ARENA_PYR64K 65536
#define ARENA_LEG16K 16384
#define SLOTS_PYR64K 16
#define SLOTS_LEG16K 8
#define RESERVE_BYTES 8192
#define BASE_DESC_FLOOR 2
#define COMPACT_CAP 607
#define CHAIN_CAP 65536
#define MAX_TX 64
#define MAX_EVICT 64

char g_num_buf[32];
char g_sha_raw[32];

long get_arg(long idx, char *buf, long cap)
{
    struct kct_obj o;
    o.base = buf;
    o.cap = cap;
    return kct_arg(idx, &o);
}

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

long str_starts(char *s, char *pre)
{
    long i;
    i = 0;
    while (pre[i]) {
        if (s[i] != pre[i]) return 0;
        i = i + 1;
    }
    return 1;
}

void scopy(char *dst, char *src, long cap)
{
    long i;
    i = 0;
    while (src[i] && i + 1 < cap) {
        dst[i] = src[i];
        i = i + 1;
    }
    dst[i] = 0;
}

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

long ws(char *s)
{
    return write_all(1, s, slen(s));
}

long wdec(long v)
{
    char tmp[32];
    long i;
    long j;
    if (v == 0) return ws("0");
    if (v < 0) { ws("-"); v = 0 - v; }
    i = 0;
    while (v > 0) {
        tmp[i] = 48 + (v % 10);
        v = v / 10;
        i = i + 1;
    }
    j = 0;
    while (i > 0) {
        i = i - 1;
        g_num_buf[j] = tmp[i];
        j = j + 1;
    }
    g_num_buf[j] = 0;
    return ws(g_num_buf);
}

void fmt_dec(long v, char *out)
{
    char tmp[32];
    long i;
    long j;
    if (v == 0) { out[0] = 48; out[1] = 0; return; }
    i = 0;
    while (v > 0) {
        tmp[i] = 48 + (v % 10);
        v = v / 10;
        i = i + 1;
    }
    j = 0;
    while (i > 0) {
        i = i - 1;
        out[j] = tmp[i];
        j = j + 1;
    }
    out[j] = 0;
}

void fmt_cid8(long id, char *out)
{
    long i;
    i = 7;
    while (i >= 0) {
        out[i] = 48 + (id % 10);
        id = id / 10;
        i = i - 1;
    }
    out[8] = 0;
}

void sha256_hex(char *data, long len, char *hex)
{
    char *hd;
    long i;
    long b;
    kct_sha256(data, len, g_sha_raw);
    hd = "0123456789abcdef";
    i = 0;
    while (i < 32) {
        b = g_sha_raw[i] & 255;
        hex[i * 2] = hd[(b >> 4) & 15];
        hex[i * 2 + 1] = hd[b & 15];
        i = i + 1;
    }
    hex[64] = 0;
}

long refuse(char *reason, long code)
{
    ws("REFUSED reason=");
    ws(reason);
    ws("\n");
    return code;
}

/* Strict canonical non-negative 63-bit integer parser.
 * Rejects empty, leading zero ("01"), non-digits ("1abc"), and >= 2^63.
 * Returns: 0 on OK (*out set), -1 on BAD_NUMERIC, -2 on NUMERIC_OVERFLOW.
 */
long parse_u63_strict(char *s, long *out)
{
    long i;
    long v;
    long d;
    long lim;
    if (s[0] == 0) return -1;
    if (s[0] == 48 && s[1] != 0) return -1;
    lim = 922337203685477580; /* INT64_MAX / 10 */
    v = 0;
    i = 0;
    while (s[i]) {
        if (s[i] < 48 || s[i] > 57) return -1;
        d = s[i] - 48;
        if (v > lim) return -2;
        if (v == lim && d > 7) return -2;
        v = v * 10 + d;
        i = i + 1;
    }
    *out = v;
    return 0;
}

long valid_name(char *s)
{
    long i;
    long c;
    if (s[0] == 0) return 0;
    i = 0;
    while (s[i]) {
        if (i >= 31) return 0;
        c = s[i] & 255;
        if (!((c >= 48 && c <= 57) || (c >= 65 && c <= 90) || (c >= 97 && c <= 122) || c == 95 || c == 45)) return 0;
        i = i + 1;
    }
    return 1;
}

long valid_text_bytes(char *buf, long len)
{
    long i;
    long c;
    i = 0;
    while (i < len) {
        c = buf[i] & 255;
        if (c != 10 && (c < 32 || c > 126)) return 0;
        i = i + 1;
    }
    return 1;
}

long join_path_checked(char *dir, char *name, char *out)
{
    long dl;
    long nl;
    long i;
    dl = slen(dir);
    nl = slen(name);
    if (dl + 1 + nl + 1 > PATH_CAP) return 0;
    i = 0;
    while (i < dl) { out[i] = dir[i]; i = i + 1; }
    out[dl] = 47;
    i = 0;
    while (i < nl) { out[dl + 1 + i] = name[i]; i = i + 1; }
    out[dl + 1 + nl] = 0;
    return 1;
}

/* Checked file read distinguishing ENOENT (-2), other open/read error (-3),
 * and OVER_CAPACITY (-4). Returns >= 0 byte count on success.
 */
long read_file_checked(char *path, char *buf, long cap)
{
    long fd;
    long tot;
    long k;
    char probe;
    fd = sys_open(path, 0, 0);
    if (fd == -2) return -2;
    if (fd < 0) return -3;
    tot = 0;
    while (1) {
        if (tot < cap) {
            k = sys_read(fd, buf + tot, cap - tot);
            if (k < 0) { sys_close(fd); return -3; }
            if (k == 0) break;
            tot = tot + k;
        } else {
            k = sys_read(fd, &probe, 1);
            if (k < 0) { sys_close(fd); return -3; }
            if (k == 0) break;
            sys_close(fd);
            return -4;
        }
    }
    if (sys_close(fd) != 0) return -3;
    return tot;
}

/* Write file with O_WRONLY|O_CREAT|O_TRUNC (577) or O_EXCL (193) + checked close */
long write_file_checked(char *path, char *buf, long len, long excl)
{
    long fd;
    long flags;
    if (excl) flags = 193;
    else flags = 577;
    fd = sys_open(path, flags, 420);
    if (fd < 0) return 0;
    if (!write_all(fd, buf, len)) { sys_close(fd); return 0; }
    if (sys_close(fd) != 0) return 0;
    return 1;
}

/* Established 13 A5 self-reflection prompts (SHAKTI_RESPONSE_DESIGN_1.txt Addendum 1) */
char *a5_prompt(long idx)
{
    if (idx == 1) return "Title the last 10 tool calls";
    if (idx == 2) return "Summary";
    if (idx == 3) return "Did I finish - if no, the reason";
    if (idx == 4) return "Was it successful";
    if (idx == 5) return "If I was to redo it, what would I do different";
    if (idx == 6) return "Tools used";
    if (idx == 7) return "What tools would have helped";
    if (idx == 8) return "What could Tyler have done different to help";
    if (idx == 9) return "What files did I save, and their paths";
    if (idx == 10) return "Memories recalled that helped, by the epoch of the first memory in the batch";
    if (idx == 11) return "Notes";
    if (idx == 12) return "Meta tags for auto-search - shoot for 15";
    return "Cross reference - override all additional memory sets to link this to:";
}
/* g1_mod2_bundle.c - Stage 3 G1 Module 2: Schema v2 Bundle, Store & Recall.
 * Implements seed_anchor_ver, prepare_bundle_pyr, verify_bundle, and
 * recall_bundle_store with streaming CHAIN.txt dual-linkage verification,
 * exact 13 A5 prompts, P18a arena-fit preflight, and open-only k+1 probe.
 */
char m2_cmd[32];
char m2_a1[PATH_CAP];
char m2_a2[PATH_CAP];
char m2_a3[PATH_CAP];
char m2_a4[PATH_CAP];
char m2_a5[PATH_CAP];
char m2_a6[PATH_CAP];
char m2_a7[32];
char m2_a8[32];
char m2_a9[32];

char m2_ctx[CTX_CAP];
char m2_ans[8192];
char m2_draft[FILE_CAP];
char m2_cap[FILE_CAP];
char m2_path[PATH_CAP];
char m2_line[512];
char m2_rbuf[4096];
char m2_ans_lines[7800];

long m2_chain_rows;
long m2_chain_bytes;

long m2_ap(char *dst, long pos, long cap, char *s)
{
    long i;
    i = 0;
    while (s[i]) {
        if (pos >= cap) return -1;
        dst[pos] = s[i];
        pos = pos + 1;
        i = i + 1;
    }
    return pos;
}

long m2_ap_esc(char *dst, long pos, long cap, char *s, long n)
{
    long i;
    long c;
    i = 0;
    while (i < n) {
        c = s[i] & 255;
        if (c == 38) pos = m2_ap(dst, pos, cap, "&amp;");
        else if (c == 60) pos = m2_ap(dst, pos, cap, "&lt;");
        else if (c == 62) pos = m2_ap(dst, pos, cap, "&gt;");
        else if (c == 34) pos = m2_ap(dst, pos, cap, "&quot;");
        else {
            if (pos >= cap) return -1;
            dst[pos] = (char)c;
            pos = pos + 1;
        }
        if (pos < 0) return -1;
        i = i + 1;
    }
    return pos;
}

/* Streaming CHAIN.txt dual-linkage verifier (supports 473+ and 7544 rows).
 * Returns: 0 CLEAN (m2_chain_rows/m2_chain_bytes set),
 *         -1 CHAIN_READ_FAIL, -2 CHAIN_CORRUPT.
 */
long g1_verify_existing_store(char *store)
{
    long fd;
    long k;
    long i;
    long lp;
    long rnum;
    long row_ok;
    long cap_len;
    long total_b;
    long j;
    long ep;
    long fpos;
    long matched;
    long m;
    char prev_row_sha[65];
    char prev_cap_sha[65];
    char cur_cap_sha[65];
    char cid8[16];
    char cap_fn[64];
    char cap_p[PATH_CAP];
    char expect_prev[96];

    m2_chain_rows = 0;
    m2_chain_bytes = 0;
    if (!join_path_checked(store, "CHAIN.txt", m2_path)) return -1;
    fd = sys_open(m2_path, 0, 0);
    if (fd == -2) return 0; /* Empty store */
    if (fd < 0) return -1;

    lp = 0;
    rnum = 0;
    total_b = 0;
    while (1) {
        k = sys_read(fd, m2_rbuf, 4096);
        if (k < 0) { sys_close(fd); return -1; }
        if (k == 0) break;
        i = 0;
        while (i < k) {
            if (lp >= 500) { sys_close(fd); return -2; }
            m2_line[lp] = m2_rbuf[i];
            lp = lp + 1;
            total_b = total_b + 1;
            if (m2_rbuf[i] == 10) {
                rnum = rnum + 1;
                m2_line[lp] = 0;
                /* Row 1: 79 B ("00000001 <64hex> none\n"); Row >1: 139 B */
                if (rnum == 1 && lp != 79) { sys_close(fd); return -2; }
                if (rnum > 1 && lp != 139) { sys_close(fd); return -2; }
                fmt_cid8(rnum, cid8);
                if (!str_starts(m2_line, cid8) || m2_line[8] != 32) { sys_close(fd); return -2; }
                if (rnum == 1) {
                    if (!str_starts(m2_line + 74, "none\n")) { sys_close(fd); return -2; }
                } else {
                    j = 0;
                    while (j < 64) {
                        if (m2_line[74 + j] != prev_row_sha[j]) { sys_close(fd); return -2; }
                        j = j + 1;
                    }
                }
                /* Verify capsule file exists and matches field 2 SHA + prev link */
                row_ok = 0;
                row_ok = m2_ap(cap_fn, 0, 64, "capsule_");
                row_ok = m2_ap(cap_fn, row_ok, 64, cid8);
                row_ok = m2_ap(cap_fn, row_ok, 64, ".cml.xml");
                cap_fn[row_ok] = 0;
                if (!join_path_checked(store, cap_fn, cap_p)) { sys_close(fd); return -1; }
                cap_len = read_file_checked(cap_p, m2_cap, FILE_CAP);
                if (cap_len <= 0) { sys_close(fd); return -2; }
                sha256_hex(m2_cap, cap_len, cur_cap_sha);
                {
                    j = 0;
                    while (j < 64) {
                        if (m2_line[9 + j] != cur_cap_sha[j]) { sys_close(fd); return -2; }
                        j = j + 1;
                    }
                }
                if (rnum > 1) {
                    ep = m2_ap(expect_prev, 0, 96, "<item name=\"prev\" value=\"");
                    ep = m2_ap(expect_prev, ep, 96, prev_cap_sha);
                    ep = m2_ap(expect_prev, ep, 96, "\"/>");
                    expect_prev[ep] = 0;
                    matched = 0;
                    fpos = 0;
                    while (fpos + ep <= cap_len) {
                        m = 0;
                        while (m < ep && m2_cap[fpos + m] == expect_prev[m]) m = m + 1;
                        if (m == ep) { matched = 1; break; }
                        fpos = fpos + 1;
                    }
                    if (!matched) { sys_close(fd); return -2; }
                }
                sha256_hex(m2_line, lp - 1, prev_row_sha);
                scopy(prev_cap_sha, cur_cap_sha, 65);
                lp = 0;
            }
            i = i + 1;
        }
    }
    if (sys_close(fd) != 0) return -1;
    if (lp != 0) return -2; /* Non-LF truncated tail */
    m2_chain_rows = rnum;
    m2_chain_bytes = total_b;
    return 0;
}

/* S19-03 / S24-02 New-seal authorization guard (prospective k+1 probe + 7544 cap).
 * Returns: 0 OK, -1 CHAIN_READ_FAIL, -2 CHAIN_CORRUPT,
 *         -3 STORE_SEAL_INTERRUPTED_AMBIGUOUS, -4 STORE_CHAIN_CAPACITY_EXHAUSTED.
 */
long g1_authorize_new_seal(char *store)
{
    long vrc;
    long next_b;
    long fd;
    long p;
    char cid8[16];
    char cap_fn[64];
    char cap_p[PATH_CAP];

    vrc = g1_verify_existing_store(store);
    if (vrc != 0) return vrc;

    if (m2_chain_rows == 0) next_b = 79;
    else next_b = m2_chain_bytes + 139;
    if (next_b > CHAIN_CAP - 1) return -4;

    fmt_cid8(m2_chain_rows + 1, cid8);
    p = m2_ap(cap_fn, 0, 64, "capsule_");
    p = m2_ap(cap_fn, p, 64, cid8);
    p = m2_ap(cap_fn, p, 64, ".cml.xml");
    cap_fn[p] = 0;
    if (!join_path_checked(store, cap_fn, cap_p)) return -1;
    fd = sys_open(cap_p, 0, 0);
    if (fd == -2) return 0; /* ENOENT -> clean */
    if (fd >= 0) { sys_close(fd); return -3; } /* ORPHAN_NEXT_CAPSULE (incl. dir) */
    return -1; /* Non-ENOENT negative open error (EACCES/ELOOP) */
}

/* Strict 13-line answer preflight (rejects missing/extra/unterminated 14th/bad bytes) */
long parse_13_answers(char *ans_path)
{
    long alen;
    long p;
    long idx;
    long ll;

    alen = read_file_checked(ans_path, m2_ans, 8192);
    if (alen <= 0) return -1;
    if (!valid_text_bytes(m2_ans, alen)) return -2;
    if (m2_ans[alen - 1] != 10) return -1;

    idx = 0;
    p = 0;
    while (p < alen) {
        if (idx >= 13) return -1;
        ll = 0;
        while (p < alen && m2_ans[p] != 10) {
            if (ll >= 512) return -1;
            m2_ans_lines[idx * 600 + ll] = m2_ans[p];
            ll = ll + 1;
            p = p + 1;
        }
        m2_ans_lines[idx * 600 + ll] = 0;
        if (ll == 0) return -1;
        if (p < alen && m2_ans[p] == 10) p = p + 1;
        idx = idx + 1;
    }
    if (idx != 13) return -1;
    return 0;
}

long do_seed_anchor_ver(char *out_p, char *ver_s, char *tag_s)
{
    long v;
    long pos;
    if (parse_u63_strict(ver_s, &v) != 0) return refuse("BAD_NUMERIC", 1);
    pos = 0;
    pos = m2_ap(m2_draft, pos, FILE_CAP, "<item name=\"capsule\">\n");
    pos = m2_ap(m2_draft, pos, FILE_CAP, "<item name=\"identity\" value=\"");
    pos = m2_ap_esc(m2_draft, pos, FILE_CAP, tag_s, slen(tag_s));
    pos = m2_ap(m2_draft, pos, FILE_CAP, "\"/>\n<item name=\"version\" value=\"");
    pos = m2_ap(m2_draft, pos, FILE_CAP, ver_s);
    pos = m2_ap(m2_draft, pos, FILE_CAP, "\"/>\n<item name=\"anchor\" value=\"1\"/>\n</item>\n");
    if (pos < 0) return refuse("OVER_CAPACITY", 1);
    if (!write_file_checked(out_p, m2_draft, pos, 0)) return refuse("WRITE_FAIL", 1);
    ws("ANCHOR_SEEDED bytes="); wdec(pos); ws("\n");
    return 0;
}

long arena_fit_for(char *prof, long tier, long use_res)
{
    if (streq(prof, "leg16k")) return ARENA_LEG16K;
    if (tier == 1) return ARENA_PYR64K - (2 * RESERVE_BYTES); /* 49152 */
    if (tier == 2) {
        if (use_res) return 24576;
        return 16384;
    }
    if (tier == 3) {
        if (use_res) return RESERVE_BYTES;
        return RESERVE_BYTES;
    }
    return 0;
}

long do_prepare_bundle_pyr(char *slot9, char *store, char *batch, char *epoch_s,
                           char *ans_p, char *draft_out, char *tier_s, char *ures_s, char *prof)
{
    long ep;
    long tier;
    long ures;
    long arc;
    long s_rc;
    long ctx_len;
    long pos;
    long p;
    long ls;
    long le;
    long ord;
    long fit;
    long i;
    char *pt;
    char ctx_fn[64];
    char ctx_p[PATH_CAP];
    char ctx_sha[65];
    char d[32];

    if (!valid_name(batch)) return refuse("INVALID_NAME", 1);
    if (parse_u63_strict(epoch_s, &ep) != 0) return refuse("BAD_NUMERIC", 1);
    if (parse_u63_strict(tier_s, &tier) != 0 || tier < 1 || tier > 3) return refuse("BAD_NUMERIC", 1);
    if (parse_u63_strict(ures_s, &ures) != 0 || ures < 0 || ures > 1) return refuse("BAD_NUMERIC", 1);

    /* Preflight 13 answers */
    arc = parse_13_answers(ans_p);
    if (arc == -2) return refuse("INVALID_TEXT_BYTE", 1);
    if (arc != 0) return refuse("INVALID_ANSWERS_INPUT", 1);

    /* Preflight store new-seal authority */
    s_rc = g1_authorize_new_seal(store);
    if (s_rc == -1) return refuse("CHAIN_READ_FAIL", 1);
    if (s_rc == -2) return refuse("CHAIN_CORRUPT", 1);
    if (s_rc == -3) return refuse("STORE_SEAL_INTERRUPTED_AMBIGUOUS", 1);
    if (s_rc == -4) return refuse("STORE_CHAIN_CAPACITY_EXHAUSTED", 1);

    /* Step 1 (M30-01.B): read_file_checked(CTX_CAP=16384) */
    p = m2_ap(ctx_fn, 0, 64, "batch_");
    p = m2_ap(ctx_fn, p, 64, batch);
    p = m2_ap(ctx_fn, p, 64, ".ctx");
    ctx_fn[p] = 0;
    if (!join_path_checked(slot9, ctx_fn, ctx_p)) return refuse("PATH_OVERFLOW", 1);
    ctx_len = read_file_checked(ctx_p, m2_ctx, CTX_CAP);
    if (ctx_len == -4) return refuse("OVER_CAPACITY", 1);
    if (ctx_len <= 0) return refuse("MISSING_PENDING_BATCH", 1);
    if (!valid_text_bytes(m2_ctx, ctx_len)) return refuse("INVALID_TEXT_BYTE", 1);
    sha256_hex(m2_ctx, ctx_len, ctx_sha);

    /* Step 2 (M30-01.B): serialize canonical schema=2 bundle in memory (FILE_CAP=65536) */
    pos = 0;
    pos = m2_ap(m2_draft, pos, FILE_CAP, "<item name=\"capsule\">\n");
    pos = m2_ap(m2_draft, pos, FILE_CAP, "<item name=\"identity\" value=\"bundle_");
    pos = m2_ap(m2_draft, pos, FILE_CAP, batch);
    pos = m2_ap(m2_draft, pos, FILE_CAP, "\"/>\n<item name=\"version\" value=\"2\"/>\n");
    pos = m2_ap(m2_draft, pos, FILE_CAP, "<item name=\"epoch\" value=\"");
    pos = m2_ap(m2_draft, pos, FILE_CAP, epoch_s);
    pos = m2_ap(m2_draft, pos, FILE_CAP, "\"/>\n<item name=\"batch_id\" value=\"");
    pos = m2_ap(m2_draft, pos, FILE_CAP, batch);
    pos = m2_ap(m2_draft, pos, FILE_CAP, "\"/>\n<item name=\"reflection_state\" value=\"immediate_lt\"/>\n");
    pos = m2_ap(m2_draft, pos, FILE_CAP, "<item name=\"ctx_sha256\" value=\"");
    pos = m2_ap(m2_draft, pos, FILE_CAP, ctx_sha);
    pos = m2_ap(m2_draft, pos, FILE_CAP, "\"/>\n<item name=\"context_bundle\">\n");
    if (pos < 0) return refuse("OVER_CAPACITY", 1);

    ord = 0;
    p = 0;
    while (p < ctx_len) {
        ls = p;
        while (p < ctx_len && m2_ctx[p] != 10) p = p + 1;
        le = p;
        if (p < ctx_len && m2_ctx[p] == 10) p = p + 1;
        ord = ord + 1;
        fmt_dec(ord, d);
        pos = m2_ap(m2_draft, pos, FILE_CAP, "<item name=\"e");
        pos = m2_ap(m2_draft, pos, FILE_CAP, d);
        pos = m2_ap(m2_draft, pos, FILE_CAP, "\" value=\"");
        pos = m2_ap_esc(m2_draft, pos, FILE_CAP, m2_ctx + ls, le - ls);
        pos = m2_ap(m2_draft, pos, FILE_CAP, "\"/>\n");
        if (pos < 0) return refuse("OVER_CAPACITY", 1);
    }

    pos = m2_ap(m2_draft, pos, FILE_CAP, "</item>\n<item name=\"reflection\">\n");
    i = 1;
    while (i <= 13) {
        fmt_dec(i, d);
        pos = m2_ap(m2_draft, pos, FILE_CAP, "<item name=\"q");
        pos = m2_ap(m2_draft, pos, FILE_CAP, d);
        pos = m2_ap(m2_draft, pos, FILE_CAP, "\">\n<item name=\"prompt\" value=\"");
        pt = a5_prompt(i);
        pos = m2_ap_esc(m2_draft, pos, FILE_CAP, pt, slen(pt));
        pos = m2_ap(m2_draft, pos, FILE_CAP, "\"/>\n<item name=\"answer\" value=\"");
        pos = m2_ap_esc(m2_draft, pos, FILE_CAP, (m2_ans_lines + (i - 1) * 600), slen((m2_ans_lines + (i - 1) * 600)));
        pos = m2_ap(m2_draft, pos, FILE_CAP, "\"/>\n</item>\n");
        if (pos < 0) return refuse("OVER_CAPACITY", 1);
        i = i + 1;
    }
    pos = m2_ap(m2_draft, pos, FILE_CAP, "</item>\n</item>\n");
    if (pos < 0) return refuse("OVER_CAPACITY", 1);

    /* Step 3 (M30-01.B): check arena_fit BEFORE creating any draft file! */
    fit = arena_fit_for(prof, tier, ures);
    if (pos > fit) return refuse("BUNDLE_EXCEEDS_ARENA_FIT", 1);

    if (!write_file_checked(draft_out, m2_draft, pos, 0)) return refuse("WRITE_FAIL", 1);
    ws("PREPARE_OK schema=2 batch="); ws(batch); ws(" ser_len="); wdec(pos); ws("\n");
    return 0;
}

long buf_contains(char *buf, long len, char *lit)
{
    long n;
    long i;
    long j;
    n = slen(lit);
    i = 0;
    while (i + n <= len) {
        j = 0;
        while (j < n && buf[i + j] == lit[j]) j = j + 1;
        if (j == n) return 1;
        i = i + 1;
    }
    return 0;
}

long do_verify_bundle(char *draft_p, char *ans_p, char *exp_batch, char *exp_epoch)
{
    long dlen;
    long arc;
    long i;
    char expect[128];
    char pbuf[256];
    long ep;
    char *pt;

    dlen = read_file_checked(draft_p, m2_draft, FILE_CAP);
    if (dlen <= 0) return refuse("INPUT_READ_FAIL", 1);

    /* Schema version=2 strict check (P04b) */
    if (!buf_contains(m2_draft, dlen, "<item name=\"version\" value=\"2\"/>")) {
        return refuse("SCHEMA_VERSION_MISMATCH", 1);
    }

    /* Identity / epoch / reflection_state checks (P05f.1v2..3v2) */
    ep = m2_ap(expect, 0, 128, "<item name=\"identity\" value=\"bundle_");
    ep = m2_ap(expect, ep, 128, exp_batch);
    ep = m2_ap(expect, ep, 128, "\"/>");
    expect[ep] = 0;
    if (!buf_contains(m2_draft, dlen, expect)) return refuse("IDENTITY_MISMATCH", 1);

    ep = m2_ap(expect, 0, 128, "<item name=\"epoch\" value=\"");
    ep = m2_ap(expect, ep, 128, exp_epoch);
    ep = m2_ap(expect, ep, 128, "\"/>");
    expect[ep] = 0;
    if (!buf_contains(m2_draft, dlen, expect)) return refuse("IDENTITY_MISMATCH", 1);

    if (!buf_contains(m2_draft, dlen, "<item name=\"reflection_state\" value=\"immediate_lt\"/>")) {
        return refuse("IDENTITY_MISMATCH", 1);
    }

    arc = parse_13_answers(ans_p);
    if (arc == -2) return refuse("INVALID_TEXT_BYTE", 1);
    if (arc != 0) return refuse("INVALID_ANSWERS_INPUT", 1);

    /* Verify all 13 A5 prompts & captured answers verbatim */
    i = 1;
    while (i <= 13) {
        pt = a5_prompt(i);
        ep = m2_ap(pbuf, 0, 256, "<item name=\"prompt\" value=\"");
        ep = m2_ap_esc(pbuf, ep, 256, pt, slen(pt));
        ep = m2_ap(pbuf, ep, 256, "\"/>");
        pbuf[ep] = 0;
        if (!buf_contains(m2_draft, dlen, pbuf)) return refuse("PROMPT_MISMATCH", 1);

        ep = m2_ap(pbuf, 0, 256, "<item name=\"answer\" value=\"");
        ep = m2_ap_esc(pbuf, ep, 256, (m2_ans_lines + (i - 1) * 600), slen((m2_ans_lines + (i - 1) * 600)));
        ep = m2_ap(pbuf, ep, 256, "\"/>");
        pbuf[ep] = 0;
        if (!buf_contains(m2_draft, dlen, pbuf)) return refuse("ANSWER_VALUE_MISMATCH", 1);
        i = i + 1;
    }

    ws("VERIFY_OK schema=2 batch="); ws(exp_batch); ws(" bytes="); wdec(dlen); ws("\n");
    return 0;
}

long do_recall_bundle_store(char *store, char *cid_s, char *out_p)
{
    long vrc;
    long cid;
    long clen;
    long p;
    long sch;
    char cid8[16];
    char cap_fn[64];
    char cap_p[PATH_CAP];

    if (parse_u63_strict(cid_s, &cid) != 0 || cid < 1) return refuse("BAD_NUMERIC", 1);
    vrc = g1_verify_existing_store(store);
    if (vrc == -1) return refuse("CHAIN_READ_FAIL", 1);
    if (vrc == -2) return refuse("CHAIN_CORRUPT", 1);
    if (cid > m2_chain_rows) return refuse("CAPSULE_NOT_FOUND", 1);

    fmt_cid8(cid, cid8);
    p = m2_ap(cap_fn, 0, 64, "capsule_");
    p = m2_ap(cap_fn, p, 64, cid8);
    p = m2_ap(cap_fn, p, 64, ".cml.xml");
    cap_fn[p] = 0;
    if (!join_path_checked(store, cap_fn, cap_p)) return refuse("PATH_OVERFLOW", 1);
    clen = read_file_checked(cap_p, m2_cap, FILE_CAP);
    if (clen <= 0) return refuse("CHAIN_CORRUPT", 1);

    if (buf_contains(m2_cap, clen, "<item name=\"version\" value=\"2\"/>")) sch = 2;
    else sch = 1;
    if (!write_file_checked(out_p, m2_cap, clen, 0)) return refuse("WRITE_FAIL", 1);
    ws("RECALL_STORE_OK cid="); ws(cid8); ws(" schema="); wdec(sch); ws(" bytes="); wdec(clen); ws("\n");
    return 0;
}

long main(void)
{
    long ac;
    ac = kct_argc();
    if (ac < 4) return refuse("BAD_ARGC", 2);
    if (get_arg(1, m2_cmd, 32) < 0) return refuse("ARG_OVERFLOW", 2);

    if (streq(m2_cmd, "seed_anchor_ver") && ac == 5) {
        if (get_arg(2, m2_a1, PATH_CAP) < 0 || get_arg(3, m2_a2, PATH_CAP) < 0 || get_arg(4, m2_a3, PATH_CAP) < 0) return refuse("ARG_OVERFLOW", 2);
        return do_seed_anchor_ver(m2_a1, m2_a2, m2_a3);
    }
    if (streq(m2_cmd, "recall_bundle_store") && ac == 5) {
        if (get_arg(2, m2_a1, PATH_CAP) < 0 || get_arg(3, m2_a2, PATH_CAP) < 0 || get_arg(4, m2_a3, PATH_CAP) < 0) return refuse("ARG_OVERFLOW", 2);
        return do_recall_bundle_store(m2_a1, m2_a2, m2_a3);
    }
    if (streq(m2_cmd, "verify_bundle") && ac == 6) {
        if (get_arg(2, m2_a1, PATH_CAP) < 0 || get_arg(3, m2_a2, PATH_CAP) < 0 || get_arg(4, m2_a3, PATH_CAP) < 0 || get_arg(5, m2_a4, PATH_CAP) < 0) return refuse("ARG_OVERFLOW", 2);
        return do_verify_bundle(m2_a1, m2_a2, m2_a3, m2_a4);
    }
    if (streq(m2_cmd, "prepare_bundle_pyr") && ac == 11) {
        if (get_arg(2, m2_a1, PATH_CAP) < 0 || get_arg(3, m2_a2, PATH_CAP) < 0 || get_arg(4, m2_a3, PATH_CAP) < 0 ||
            get_arg(5, m2_a4, PATH_CAP) < 0 || get_arg(6, m2_a5, PATH_CAP) < 0 || get_arg(7, m2_a6, PATH_CAP) < 0 ||
            get_arg(8, m2_a7, 32) < 0 || get_arg(9, m2_a8, 32) < 0 || get_arg(10, m2_a9, 32) < 0) return refuse("ARG_OVERFLOW", 2);
        return do_prepare_bundle_pyr(m2_a1, m2_a2, m2_a3, m2_a4, m2_a5, m2_a6, m2_a7, m2_a8, m2_a9);
    }
    return refuse("BAD_ARGC", 2);
}
