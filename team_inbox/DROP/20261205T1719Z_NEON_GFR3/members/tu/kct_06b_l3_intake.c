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
/* g1_mod1_intake.c - Stage 3 G1 Module 1: Intake & Checkpoint Recovery.
 * Implements ingest_06a with A/B intake_state_{a|b}.txt, 10-call batching,
 * 475-byte trailing checkpoint resume, partial batch_P<n>_rec_1..10 recovery,
 * DUPLICATE_CALL_ID, CTX_CAP=16384 OVER_CAPACITY, and CORRUPT_INTAKE_STATE.
 */
char arg_cmd[32];
char arg_in[PATH_CAP];
char arg_slot9[PATH_CAP];
char in_buf[CTX_CAP];
char inc_buf[CTX_CAP];
char cur_batch[CTX_CAP];
char st_a[8192];
char st_b[8192];
char st_out[8192];
char tmp_path[PATH_CAP];
char tmp_name[64];
char tmp_sha[65];
char ver_buf[CTX_CAP];

long st_gen;
long st_last_rid;
long st_batches;
long st_trailing_calls;
long st_trailing_bytes;
char st_inc_sha[65];

long ap_str(char *dst, long pos, long cap, char *s)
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

long ap_bytes(char *dst, long pos, long cap, char *s, long n)
{
    long i;
    if (pos + n > cap) return -1;
    i = 0;
    while (i < n) {
        dst[pos + i] = s[i];
        i = i + 1;
    }
    return pos + n;
}

/* Validate intake_state text: header + fields + END sha256=<64hex>\n.
 * Returns 1 if valid (populating out_*), 0 if corrupt/incomplete.
 */
long parse_intake_state(char *buf, long len, long *o_gen, long *o_lrid, long *o_bat, long *o_tc, long *o_tb)
{
    long p;
    long end_pos;
    long i;
    char body_sha[65];
    char line[256];
    long ll;
    long v;
    long got_gen;
    long got_lrid;
    long got_bat;
    long got_tc;
    long got_tb;

    if (len < 80 || buf[len - 1] != 10) return 0;
    /* Find last line starting with "END sha256=" */
    end_pos = -1;
    p = 0;
    while (p < len) {
        if (p + 76 == len && str_starts(buf + p, "END sha256=")) {
            end_pos = p;
            break;
        }
        while (p < len && buf[p] != 10) p = p + 1;
        p = p + 1;
    }
    if (end_pos <= 0) return 0;
    sha256_hex(buf, end_pos, body_sha);
    i = 0;
    while (i < 64) {
        if (buf[end_pos + 11 + i] != body_sha[i]) return 0;
        i = i + 1;
    }
    if (buf[end_pos + 75] != 10) return 0;

    got_gen = 0; got_lrid = 0; got_bat = 0; got_tc = 0; got_tb = 0;
    p = 0;
    while (p < end_pos) {
        ll = 0;
        while (p < end_pos && buf[p] != 10 && ll < 250) {
            line[ll] = buf[p];
            ll = ll + 1;
            p = p + 1;
        }
        line[ll] = 0;
        if (p < end_pos && buf[p] == 10) p = p + 1;
        if (str_starts(line, "gen=")) {
            if (parse_u63_strict(line + 4, &v) != 0) return 0;
            *o_gen = v; got_gen = 1;
        } else if (str_starts(line, "last_rid=")) {
            if (parse_u63_strict(line + 9, &v) != 0) return 0;
            *o_lrid = v; got_lrid = 1;
        } else if (str_starts(line, "batches=")) {
            if (parse_u63_strict(line + 8, &v) != 0) return 0;
            *o_bat = v; got_bat = 1;
        } else if (str_starts(line, "trailing_calls=")) {
            if (parse_u63_strict(line + 15, &v) != 0) return 0;
            *o_tc = v; got_tc = 1;
        } else if (str_starts(line, "trailing_bytes=")) {
            if (parse_u63_strict(line + 15, &v) != 0) return 0;
            *o_tb = v; got_tb = 1;
        }
    }
    if (!(got_gen && got_lrid && got_bat && got_tc && got_tb)) return 0;
    return 1;
}

long load_intake_ab(char *slot9)
{
    long la;
    long lb;
    long va;
    long vb;
    long ga; long lra; long ba; long tca; long tba;
    long gb; long lrb; long bb; long tcb; long tbb;
    long i;

    if (!join_path_checked(slot9, "intake_state_a.txt", tmp_path)) return -1;
    la = read_file_checked(tmp_path, st_a, 8192);
    if (la == -3 || la == -4) return -2;

    if (!join_path_checked(slot9, "intake_state_b.txt", tmp_path)) return -1;
    lb = read_file_checked(tmp_path, st_b, 8192);
    if (lb == -3 || lb == -4) return -2;

    if (la == -2 && lb == -2) {
        st_gen = 0; st_last_rid = 0; st_batches = 0; st_trailing_calls = 0; st_trailing_bytes = 0;
        return 0;
    }

    va = 0; vb = 0;
    if (la >= 0) va = parse_intake_state(st_a, la, &ga, &lra, &ba, &tca, &tba);
    if (lb >= 0) vb = parse_intake_state(st_b, lb, &gb, &lrb, &bb, &tcb, &tbb);

    if (!va && !vb) return -2;
    if (va && vb && ga == gb) {
        if (la != lb) return -3;
        i = 0;
        while (i < la) { if (st_a[i] != st_b[i]) return -3; i = i + 1; }
    }
    if (va && (!vb || ga >= gb)) {
        st_gen = ga; st_last_rid = lra; st_batches = ba; st_trailing_calls = tca; st_trailing_bytes = tba;
    } else {
        st_gen = gb; st_last_rid = lrb; st_batches = bb; st_trailing_calls = tcb; st_trailing_bytes = tbb;
    }
    return 1;
}

long save_intake_ab(char *slot9)
{
    long pos;
    long next_gen;
    char d[32];
    char body_sha[65];

    if (st_gen == (922337203685477580 * 10 + 7)) return -2;
    next_gen = st_gen + 1;
    pos = 0;
    pos = ap_str(st_out, pos, 8192, "INTAKE_STATE_V2\n");
    fmt_dec(next_gen, d); pos = ap_str(st_out, pos, 8192, "gen="); pos = ap_str(st_out, pos, 8192, d); pos = ap_str(st_out, pos, 8192, "\n");
    fmt_dec(st_last_rid, d); pos = ap_str(st_out, pos, 8192, "last_rid="); pos = ap_str(st_out, pos, 8192, d); pos = ap_str(st_out, pos, 8192, "\n");
    fmt_dec(st_batches, d); pos = ap_str(st_out, pos, 8192, "batches="); pos = ap_str(st_out, pos, 8192, d); pos = ap_str(st_out, pos, 8192, "\n");
    fmt_dec(st_trailing_calls, d); pos = ap_str(st_out, pos, 8192, "trailing_calls="); pos = ap_str(st_out, pos, 8192, d); pos = ap_str(st_out, pos, 8192, "\n");
    fmt_dec(st_trailing_bytes, d); pos = ap_str(st_out, pos, 8192, "trailing_bytes="); pos = ap_str(st_out, pos, 8192, d); pos = ap_str(st_out, pos, 8192, "\n");
    if (pos < 0) return 0;
    sha256_hex(st_out, pos, body_sha);
    pos = ap_str(st_out, pos, 8192, "END sha256=");
    pos = ap_str(st_out, pos, 8192, body_sha);
    pos = ap_str(st_out, pos, 8192, "\n");
    if (pos < 0) return 0;

    if ((next_gen & 1) == 1) {
        if (!join_path_checked(slot9, "intake_state_a.txt", tmp_path)) return 0;
    } else {
        if (!join_path_checked(slot9, "intake_state_b.txt", tmp_path)) return 0;
    }
    if (!write_file_checked(tmp_path, st_out, pos, 0)) return 0;
    st_gen = next_gen;
    return 1;
}

/* Write batch_P<n>.ctx with P02a/b/c recovery: if exact match exists reuse it;
 * if partial/mismatched exists try batch_P<n>_rec_1..10.ctx; if all 10 used fail!
 */
long write_batch_ctx(char *slot9, long bnum, char *data, long len)
{
    char d[32];
    char rnum[16];
    long rlen;
    long i;
    long slot;
    long pos;

    fmt_dec(bnum, d);
    slot = 0;
    while (slot <= 10) {
        pos = 0;
        pos = ap_str(tmp_name, pos, 64, "batch_P");
        pos = ap_str(tmp_name, pos, 64, d);
        if (slot > 0) {
            fmt_dec(slot, rnum);
            pos = ap_str(tmp_name, pos, 64, "_rec_");
            pos = ap_str(tmp_name, pos, 64, rnum);
        }
        pos = ap_str(tmp_name, pos, 64, ".ctx");
        tmp_name[pos] = 0;
        if (!join_path_checked(slot9, tmp_name, tmp_path)) return -1;
        rlen = read_file_checked(tmp_path, ver_buf, CTX_CAP);
        if (rlen == -2) {
            if (!write_file_checked(tmp_path, data, len, 1)) return -2;
            return 0;
        }
        if (rlen == len) {
            i = 0;
            while (i < len && ver_buf[i] == data[i]) i = i + 1;
            if (i == len) return 0; /* P02a exact reuse */
        }
        slot = slot + 1;
    }
    return -3; /* P02c INTAKE_REC_SLOTS_EXHAUSTED */
}

long do_ingest_06a(char *in_path, char *slot9)
{
    long in_len;
    long load_rc;
    long inc_len;
    long p;
    long ls;
    long le;
    long ll;
    long bpos;
    long bcalls;
    long new_calls;
    long resumed;
    long rid;
    long prc;
    long i;
    long wrc;
    char rid_s[32];

    in_len = read_file_checked(in_path, in_buf, CTX_CAP);
    if (in_len == -4) return refuse("OVER_CAPACITY", 1);
    if (in_len < 0) return refuse("INPUT_READ_FAIL", 1);
    if (!valid_text_bytes(in_buf, in_len)) return refuse("INVALID_TEXT_BYTE", 1);

    load_rc = load_intake_ab(slot9);
    if (load_rc == -1) return refuse("PATH_OVERFLOW", 1);
    if (load_rc == -2) return refuse("CORRUPT_INTAKE_STATE", 1);
    if (load_rc == -3) return refuse("CONFLICTING_SAME_GEN", 1);

    bpos = 0;
    bcalls = 0;
    resumed = 0;
    if (st_trailing_calls > 0) {
        if (!join_path_checked(slot9, "incomplete_1.ctx", tmp_path)) return refuse("PATH_OVERFLOW", 1);
        inc_len = read_file_checked(tmp_path, inc_buf, CTX_CAP);
        if (inc_len != st_trailing_bytes) return refuse("CORRUPT_INTAKE_STATE", 1);
        bpos = ap_bytes(cur_batch, 0, CTX_CAP, inc_buf, inc_len);
        bcalls = st_trailing_calls;
        resumed = st_trailing_calls;
    }

    new_calls = 0;
    p = 0;
    while (p < in_len) {
        ls = p;
        while (p < in_len && in_buf[p] != 10) p = p + 1;
        if (p < in_len && in_buf[p] == 10) p = p + 1;
        le = p;
        ll = le - ls;

        if (ll >= 10 && str_starts(in_buf + ls, "DRAIN rid=")) {
            i = 0;
            while (ls + 10 + i < le && in_buf[ls + 10 + i] != 32 && i < 30) {
                rid_s[i] = in_buf[ls + 10 + i];
                i = i + 1;
            }
            rid_s[i] = 0;
            prc = parse_u63_strict(rid_s, &rid);
            if (prc == -2) return refuse("NUMERIC_OVERFLOW", 1);
            if (prc != 0) return refuse("BAD_NUMERIC", 1);
            if (rid <= st_last_rid) return refuse("DUPLICATE_CALL_ID", 1);
            st_last_rid = rid;
            bcalls = bcalls + 1;
            new_calls = new_calls + 1;
        }

        bpos = ap_bytes(cur_batch, bpos, CTX_CAP, in_buf + ls, ll);
        if (bpos < 0) return refuse("OVER_CAPACITY", 1);

        if (bcalls == 10) {
            st_batches = st_batches + 1;
            wrc = write_batch_ctx(slot9, st_batches, cur_batch, bpos);
            if (wrc == -1) return refuse("PATH_OVERFLOW", 1);
            if (wrc == -2) return refuse("WRITE_FAIL", 1);
            if (wrc == -3) return refuse("INTAKE_REC_SLOTS_EXHAUSTED", 1);
            bpos = 0;
            bcalls = 0;
        }
    }

    st_trailing_calls = bcalls;
    st_trailing_bytes = bpos;
    if (bcalls > 0) {
        if (!join_path_checked(slot9, "incomplete_1.ctx", tmp_path)) return refuse("PATH_OVERFLOW", 1);
        if (!write_file_checked(tmp_path, cur_batch, bpos, 0)) return refuse("WRITE_FAIL", 1);
    }

    i = save_intake_ab(slot9);
    if (i == -2) return refuse("NUMERIC_OVERFLOW", 1);
    if (i <= 0) return refuse("WRITE_FAIL", 1);

    ws("INGEST_DONE calls="); wdec(st_batches * 10 + st_trailing_calls);
    ws(" batches="); wdec(st_batches);
    ws(" trailing_calls="); wdec(st_trailing_calls);
    ws(" trailing_bytes="); wdec(st_trailing_bytes);
    ws(" resumed="); wdec(resumed);
    ws(" gen="); wdec(st_gen);
    ws("\n");
    return 0;
}

long main(void)
{
    long ac;
    long r;
    ac = kct_argc();
    if (ac < 4) return refuse("BAD_ARGC", 2);
    r = get_arg(1, arg_cmd, 32);
    if (r < 0 || r >= 32) return refuse("ARG_OVERFLOW", 2);
    r = get_arg(2, arg_in, PATH_CAP);
    if (r < 0 || r >= PATH_CAP) return refuse("ARG_OVERFLOW", 2);
    r = get_arg(3, arg_slot9, PATH_CAP);
    if (r < 0 || r >= PATH_CAP) return refuse("ARG_OVERFLOW", 2);
    if (streq(arg_cmd, "ingest_06a") && ac == 4) return do_ingest_06a(arg_in, arg_slot9);
    return refuse("BAD_ARGC", 2);
}
