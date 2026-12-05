/*
 * g1_mod4_commit.c -- Stage 3 G1 Module 4: kct_06b_l3_commit (Rev 3)
 * Pure 5-syscall KCT C99. Zero heap, zero float, zero libc.
 * Joined with g1_shared_contract.c via authorized kct_tu_join (A19-02).
 *
 * Authoritative Transaction State (closes GFR2-01..GFR2-04 from Sol a07e9f0):
 *   - GFR2-01: Durable CONSUMED ledger in signed state; duplicate permanent capsule
 *              consumption is refused (DUPLICATE_CAPSULE_COMMIT) even after eviction.
 *   - GFR2-02: Identical paired A/B loader/saver (pool_state_{a,b}.txt + pool_arena_{a,b}.bin
 *              with arena_sha256 verification) so Pool and Commit always agree on generation.
 *   - GFR2-03: Re-hashes live arena bytes c_arena[off..off+len) during commit_verified_actual
 *              and verifies live_sha == slot_sha AND (live_sha == store_sha || unseal_sha).
 */

#define POOL_MAX_SLOTS 16

char c_cmd[32];
char c_a1[PATH_CAP];
char c_a2[PATH_CAP];
char c_a3[PATH_CAP];
char c_a4[64];
char c_a5[PATH_CAP];

char c_path[PATH_CAP];
char c_arena[ARENA_PYR64K];
char c_arena_b[ARENA_PYR64K];
char c_stbuf[16384];
char c_stbuf_b[16384];
char c_capbuf[FILE_CAP];
char c_unseal[FILE_CAP];
char c_rbuf[4096];
char c_line[512];
char c_logbuf[1024];

long c_gen;
long c_arena_cap;
long c_max_slots;
long c_arena_used;
long c_res_focus;
long c_res_mid;
long c_cycles;
long c_evictions;
long c_commits;
long c_cons_n;
char c_arena_sha[65];

long c_st[POOL_MAX_SLOTS];
long c_tier[POOL_MAX_SLOTS];
long c_off[POOL_MAX_SLOTS];
long c_len[POOL_MAX_SLOTS];
long c_cons[POOL_MAX_SLOTS];
long c_age[POOL_MAX_SLOTS];
long c_ep[POOL_MAX_SLOTS];
char c_name[512];
char c_sha[1040];

long c_cons_cid[MAX_TX];
char c_cons_sha[4160];

long c_chain_rows;
char c_target_row_sha[65];

long c_ap(char *dst, long pos, long cap, char *src)
{
    long i;
    if (pos < 0) return -1;
    i = 0;
    while (src[i]) {
        if (pos >= cap) return -1;
        dst[pos] = src[i];
        pos = pos + 1;
        i = i + 1;
    }
    return pos;
}

long c_ap_num(char *dst, long pos, long cap, long v)
{
    char nb[32];
    if (pos < 0) return -1;
    fmt_dec(v, nb);
    return c_ap(dst, pos, cap, nb);
}

long c_buf_contains(char *buf, long len, char *needle)
{
    long nlen;
    long i;
    long j;
    nlen = slen(needle);
    i = 0;
    while (i + nlen <= len) {
        j = 0;
        while (j < nlen && buf[i + j] == needle[j]) j = j + 1;
        if (j == nlen) return 1;
        i = i + 1;
    }
    return 0;
}

long c_next_tok(char *buf, long len, long *pos, char *out, long cap)
{
    long p;
    long n;
    p = *pos;
    while (p < len && (buf[p] == 32 || buf[p] == 10)) p = p + 1;
    if (p >= len) { *pos = p; return -1; }
    n = 0;
    while (p < len && buf[p] != 32 && buf[p] != 10) {
        if (n + 1 >= cap) return -2;
        out[n] = buf[p];
        n = n + 1;
        p = p + 1;
    }
    out[n] = 0;
    *pos = p;
    return n;
}

long c_read_tok_u63(char *buf, long len, long *pos, long *out)
{
    char tok[64];
    if (c_next_tok(buf, len, pos, tok, 64) <= 0) return -1;
    return parse_u63_strict(tok, out);
}

long c_parse_pair(char *buf, long len, char *dir, char *arena_fn, char *arena_dst, long *out_gen)
{
    long body_end;
    long pos;
    long i;
    long idx;
    long v;
    long alen;
    char calc_sha[65];
    char tok[128];

    if (len < 80) return -1;
    body_end = len - 72;
    if (!str_starts(buf + body_end, "SHA256 ")) return -1;
    if (buf[len - 1] != 10) return -1;
    sha256_hex(buf, body_end, calc_sha);
    i = 0;
    while (i < 64) {
        if (buf[body_end + 7 + i] != calc_sha[i]) return -1;
        i = i + 1;
    }

    pos = 0;
    if (c_next_tok(buf, body_end, &pos, tok, 128) <= 0 || !streq(tok, "POOL")) return -2;
    if (c_read_tok_u63(buf, body_end, &pos, &v) != 0) return -2; c_gen = v;
    if (c_read_tok_u63(buf, body_end, &pos, &v) != 0) return -2; c_arena_cap = v;
    if (c_read_tok_u63(buf, body_end, &pos, &v) != 0) return -2; c_max_slots = v;
    if (c_max_slots != SLOTS_PYR64K && c_max_slots != SLOTS_LEG16K) return -2;
    if (c_read_tok_u63(buf, body_end, &pos, &v) != 0) return -2; c_arena_used = v;
    if (c_arena_used < 0 || c_arena_used > c_arena_cap) return -2;
    if (c_read_tok_u63(buf, body_end, &pos, &v) != 0) return -2; c_res_focus = v;
    if (c_read_tok_u63(buf, body_end, &pos, &v) != 0) return -2; c_res_mid = v;
    if (c_read_tok_u63(buf, body_end, &pos, &v) != 0) return -2; c_cycles = v;
    if (c_read_tok_u63(buf, body_end, &pos, &v) != 0) return -2; c_evictions = v;
    if (c_read_tok_u63(buf, body_end, &pos, &v) != 0) return -2; c_commits = v;
    if (c_read_tok_u63(buf, body_end, &pos, &v) != 0) return -2; c_cons_n = v;
    if (c_cons_n < 0 || c_cons_n > MAX_TX) return -2;
    if (c_next_tok(buf, body_end, &pos, c_arena_sha, 65) != 64) return -2;

    i = 0;
    while (i < c_max_slots) {
        if (c_next_tok(buf, body_end, &pos, tok, 128) <= 0 || !streq(tok, "SLOT")) return -2;
        if (c_read_tok_u63(buf, body_end, &pos, &idx) != 0 || idx != i) return -2;
        if (c_read_tok_u63(buf, body_end, &pos, &v) != 0) return -2; c_st[i] = v;
        if (c_read_tok_u63(buf, body_end, &pos, &v) != 0) return -2; c_tier[i] = v;
        if (c_read_tok_u63(buf, body_end, &pos, &v) != 0) return -2; c_off[i] = v;
        if (c_read_tok_u63(buf, body_end, &pos, &v) != 0) return -2; c_len[i] = v;
        if (c_read_tok_u63(buf, body_end, &pos, &v) != 0) return -2; c_cons[i] = v;
        if (c_read_tok_u63(buf, body_end, &pos, &v) != 0) return -2; c_age[i] = v;
        if (c_read_tok_u63(buf, body_end, &pos, &v) != 0) return -2; c_ep[i] = v;
        if (c_next_tok(buf, body_end, &pos, c_name + i * 32, 32) <= 0) return -2;
        if (c_next_tok(buf, body_end, &pos, c_sha + i * 65, 65) <= 0) return -2;
        i = i + 1;
    }

    i = 0;
    while (i < c_cons_n) {
        if (c_next_tok(buf, body_end, &pos, tok, 128) <= 0 || !streq(tok, "CONSUMED")) return -2;
        if (c_read_tok_u63(buf, body_end, &pos, &v) != 0) return -2; c_cons_cid[i] = v;
        if (c_next_tok(buf, body_end, &pos, c_cons_sha + i * 65, 65) != 64) return -2;
        i = i + 1;
    }

    if (!join_path_checked(dir, arena_fn, c_path)) return -1;
    alen = read_file_checked(c_path, arena_dst, ARENA_PYR64K);
    if (alen != c_arena_used) return -3;
    sha256_hex(arena_dst, alen, calc_sha);
    if (!streq(calc_sha, c_arena_sha)) return -3;

    *out_gen = c_gen;
    return 0;
}

long c_load_pool(char *dir)
{
    long len_a;
    long len_b;
    long ok_a;
    long ok_b;
    long gen_a;
    long gen_b;
    long dummy;
    long use_b;
    long k;

    ok_a = 0;
    ok_b = 0;
    gen_a = -1;
    gen_b = -1;

    if (!join_path_checked(dir, "pool_state_a.txt", c_path)) return -1;
    len_a = read_file_checked(c_path, c_stbuf, 16384);
    if (len_a > 0 && c_parse_pair(c_stbuf, len_a, dir, "pool_arena_a.bin", c_arena, &gen_a) == 0) ok_a = 1;

    if (!join_path_checked(dir, "pool_state_b.txt", c_path)) return -1;
    len_b = read_file_checked(c_path, c_stbuf_b, 16384);
    if (len_b > 0 && c_parse_pair(c_stbuf_b, len_b, dir, "pool_arena_b.bin", c_arena_b, &gen_b) == 0) ok_b = 1;

    if (!ok_a && !ok_b) return -2;
    use_b = 0;
    if (ok_b && (!ok_a || gen_b >= gen_a)) use_b = 1;

    if (use_b) {
        if (c_parse_pair(c_stbuf_b, len_b, dir, "pool_arena_b.bin", c_arena_b, &dummy) != 0) return -2;
        k = 0;
        while (k < c_arena_used) {
            c_arena[k] = c_arena_b[k];
            k = k + 1;
        }
    } else {
        if (c_parse_pair(c_stbuf, len_a, dir, "pool_arena_a.bin", c_arena, &dummy) != 0) return -2;
    }
    return 0;
}

long c_save_pool(char *dir)
{
    long pos;
    long i;
    char sha[65];

    c_gen = c_gen + 1;
    sha256_hex(c_arena, c_arena_used, c_arena_sha);

    if ((c_gen % 2) == 1) {
        if (!join_path_checked(dir, "pool_arena_a.bin", c_path)) return 0;
    } else {
        if (!join_path_checked(dir, "pool_arena_b.bin", c_path)) return 0;
    }
    if (!write_file_checked(c_path, c_arena, c_arena_used, 0)) return 0;

    pos = 0;
    pos = c_ap(c_stbuf, pos, 16000, "POOL ");
    pos = c_ap_num(c_stbuf, pos, 16000, c_gen);
    pos = c_ap(c_stbuf, pos, 16000, " ");
    pos = c_ap_num(c_stbuf, pos, 16000, c_arena_cap);
    pos = c_ap(c_stbuf, pos, 16000, " ");
    pos = c_ap_num(c_stbuf, pos, 16000, c_max_slots);
    pos = c_ap(c_stbuf, pos, 16000, " ");
    pos = c_ap_num(c_stbuf, pos, 16000, c_arena_used);
    pos = c_ap(c_stbuf, pos, 16000, " ");
    pos = c_ap_num(c_stbuf, pos, 16000, c_res_focus);
    pos = c_ap(c_stbuf, pos, 16000, " ");
    pos = c_ap_num(c_stbuf, pos, 16000, c_res_mid);
    pos = c_ap(c_stbuf, pos, 16000, " ");
    pos = c_ap_num(c_stbuf, pos, 16000, c_cycles);
    pos = c_ap(c_stbuf, pos, 16000, " ");
    pos = c_ap_num(c_stbuf, pos, 16000, c_evictions);
    pos = c_ap(c_stbuf, pos, 16000, " ");
    pos = c_ap_num(c_stbuf, pos, 16000, c_commits);
    pos = c_ap(c_stbuf, pos, 16000, " ");
    pos = c_ap_num(c_stbuf, pos, 16000, c_cons_n);
    pos = c_ap(c_stbuf, pos, 16000, " ");
    pos = c_ap(c_stbuf, pos, 16000, c_arena_sha);
    pos = c_ap(c_stbuf, pos, 16000, "\n");

    i = 0;
    while (i < c_max_slots) {
        pos = c_ap(c_stbuf, pos, 16000, "SLOT ");
        pos = c_ap_num(c_stbuf, pos, 16000, i);
        pos = c_ap(c_stbuf, pos, 16000, " ");
        pos = c_ap_num(c_stbuf, pos, 16000, c_st[i]);
        pos = c_ap(c_stbuf, pos, 16000, " ");
        pos = c_ap_num(c_stbuf, pos, 16000, c_tier[i]);
        pos = c_ap(c_stbuf, pos, 16000, " ");
        pos = c_ap_num(c_stbuf, pos, 16000, c_off[i]);
        pos = c_ap(c_stbuf, pos, 16000, " ");
        pos = c_ap_num(c_stbuf, pos, 16000, c_len[i]);
        pos = c_ap(c_stbuf, pos, 16000, " ");
        pos = c_ap_num(c_stbuf, pos, 16000, c_cons[i]);
        pos = c_ap(c_stbuf, pos, 16000, " ");
        pos = c_ap_num(c_stbuf, pos, 16000, c_age[i]);
        pos = c_ap(c_stbuf, pos, 16000, " ");
        pos = c_ap_num(c_stbuf, pos, 16000, c_ep[i]);
        pos = c_ap(c_stbuf, pos, 16000, " ");
        pos = c_ap(c_stbuf, pos, 16000, c_name + i * 32);
        pos = c_ap(c_stbuf, pos, 16000, " ");
        pos = c_ap(c_stbuf, pos, 16000, c_sha + i * 65);
        pos = c_ap(c_stbuf, pos, 16000, "\n");
        i = i + 1;
    }

    i = 0;
    while (i < c_cons_n) {
        pos = c_ap(c_stbuf, pos, 16000, "CONSUMED ");
        pos = c_ap_num(c_stbuf, pos, 16000, c_cons_cid[i]);
        pos = c_ap(c_stbuf, pos, 16000, " ");
        pos = c_ap(c_stbuf, pos, 16000, c_cons_sha + i * 65);
        pos = c_ap(c_stbuf, pos, 16000, "\n");
        i = i + 1;
    }

    if (pos < 0) return 0;
    sha256_hex(c_stbuf, pos, sha);
    pos = c_ap(c_stbuf, pos, 16384, "SHA256 ");
    pos = c_ap(c_stbuf, pos, 16384, sha);
    pos = c_ap(c_stbuf, pos, 16384, "\n");
    if (pos < 0) return 0;

    if ((c_gen % 2) == 1) {
        if (!join_path_checked(dir, "pool_state_a.txt", c_path)) return 0;
    } else {
        if (!join_path_checked(dir, "pool_state_b.txt", c_path)) return 0;
    }
    return write_file_checked(c_path, c_stbuf, pos, 0);
}

long c_strip_prev_line(char *src, long slen_in, char *dst)
{
    long p1;
    long p2;
    long i;
    long out_n;

    if (!str_starts(src, "<item name=\"capsule\">\n")) return -1;
    p1 = 22;
    if (p1 >= slen_in || !str_starts(src + p1, "<item name=\"prev\" value=\"")) return -1;
    p2 = p1;
    while (p2 < slen_in && src[p2] != 10) p2 = p2 + 1;
    if (p2 >= slen_in) return -1;
    p2 = p2 + 1;

    out_n = 0;
    i = 0;
    while (i < p1) {
        dst[out_n] = src[i];
        out_n = out_n + 1;
        i = i + 1;
    }
    i = p2;
    while (i < slen_in) {
        dst[out_n] = src[i];
        out_n = out_n + 1;
        i = i + 1;
    }
    return out_n;
}

long c_verify_store(char *store, long target_cid)
{
    long fd;
    long k;
    long i;
    long lp;
    long rnum;
    long j;
    char prev_row_sha[65];
    char cid8[16];

    c_chain_rows = 0;
    c_target_row_sha[0] = 0;
    if (!join_path_checked(store, "CHAIN.txt", c_path)) return -1;
    fd = sys_open(c_path, 0, 0);
    if (fd == -2) return 0;
    if (fd < 0) return -1;

    lp = 0;
    rnum = 0;
    while (1) {
        k = sys_read(fd, c_rbuf, 4096);
        if (k < 0) { sys_close(fd); return -1; }
        if (k == 0) break;
        i = 0;
        while (i < k) {
            if (lp >= 500) { sys_close(fd); return -2; }
            c_line[lp] = c_rbuf[i];
            lp = lp + 1;
            if (c_rbuf[i] == 10) {
                rnum = rnum + 1;
                c_line[lp] = 0;
                if (rnum == 1 && lp != 79) { sys_close(fd); return -2; }
                if (rnum > 1 && lp != 139) { sys_close(fd); return -2; }
                fmt_cid8(rnum, cid8);
                if (!str_starts(c_line, cid8) || c_line[8] != 32) { sys_close(fd); return -2; }
                if (rnum == 1) {
                    if (!str_starts(c_line + 74, "none\n")) { sys_close(fd); return -2; }
                } else {
                    j = 0;
                    while (j < 64) {
                        if (c_line[74 + j] != prev_row_sha[j]) { sys_close(fd); return -2; }
                        j = j + 1;
                    }
                }
                if (rnum == target_cid) {
                    j = 0;
                    while (j < 64) {
                        c_target_row_sha[j] = c_line[9 + j];
                        j = j + 1;
                    }
                    c_target_row_sha[64] = 0;
                }
                sha256_hex(c_line, lp - 1, prev_row_sha);
                lp = 0;
            }
            i = i + 1;
        }
    }
    if (sys_close(fd) != 0) return -1;
    if (lp != 0) return -2;
    c_chain_rows = rnum;
    return 0;
}

long do_commit_verified_actual(char *pool_dir, char *store_dir, char *batch, char *cid_s, char *cap_file)
{
    long cid;
    long vrc;
    long clen;
    long flen;
    long ulen;
    long i;
    long matched;
    long name_hit;
    long pos;
    char cid8[16];
    char cap_fn[64];
    char cap_p[PATH_CAP];
    char store_sha[65];
    char file_sha[65];
    char unseal_sha[65];
    char live_sha[65];
    char alt_name[64];
    char expect_bid[96];

    if (!valid_name(batch)) return refuse("INVALID_NAME", 1);
    if (parse_u63_strict(cid_s, &cid) != 0 || cid < 1) return refuse("BAD_NUMERIC", 1);

    vrc = c_verify_store(store_dir, cid);
    if (vrc == -1) return refuse("CHAIN_READ_FAIL", 1);
    if (vrc == -2) return refuse("CHAIN_CORRUPT", 1);
    if (cid > c_chain_rows || c_target_row_sha[0] == 0) return refuse("CAPSULE_NOT_FOUND", 1);

    fmt_cid8(cid, cid8);
    pos = c_ap(cap_fn, 0, 64, "capsule_");
    pos = c_ap(cap_fn, pos, 64, cid8);
    pos = c_ap(cap_fn, pos, 64, ".cml.xml");
    cap_fn[pos] = 0;
    if (!join_path_checked(store_dir, cap_fn, cap_p)) return refuse("PATH_OVERFLOW", 1);
    clen = read_file_checked(cap_p, c_capbuf, FILE_CAP);
    if (clen <= 0) return refuse("CHAIN_CORRUPT", 1);
    sha256_hex(c_capbuf, clen, store_sha);
    if (!streq(store_sha, c_target_row_sha)) return refuse("CHAIN_CORRUPT", 1);

    if (!c_buf_contains(c_capbuf, clen, "<item name=\"version\" value=\"2\"/>")) {
        return refuse("SEAL_IDENTITY_MISMATCH", 1);
    }
    pos = c_ap(expect_bid, 0, 96, "<item name=\"batch_id\" value=\"");
    pos = c_ap(expect_bid, pos, 96, batch);
    pos = c_ap(expect_bid, pos, 96, "\"/>");
    expect_bid[pos] = 0;
    if (!c_buf_contains(c_capbuf, clen, expect_bid)) {
        return refuse("SEAL_IDENTITY_MISMATCH", 1);
    }

    ulen = c_strip_prev_line(c_capbuf, clen, c_unseal);
    if (ulen <= 0) return refuse("CHAIN_CORRUPT", 1);
    sha256_hex(c_unseal, ulen, unseal_sha);

    flen = read_file_checked(cap_file, c_capbuf, FILE_CAP);
    if (flen <= 0) return refuse("INPUT_READ_FAIL", 1);
    sha256_hex(c_capbuf, flen, file_sha);
    if (!streq(file_sha, store_sha)) return refuse("SEAL_HASH_MISMATCH", 1);

    /* Paired A/B load (verifies descriptor SHA + paired arena SHA) */
    if (c_load_pool(pool_dir) != 0) return refuse("POOL_LOAD_FAIL", 1);

    /* GFR2-01: Check durable CONSUMED ledger (survives eviction!) */
    i = 0;
    while (i < c_cons_n) {
        if (c_cons_cid[i] == cid || streq(c_cons_sha + i * 65, store_sha)) {
            return refuse("DUPLICATE_CAPSULE_COMMIT", 1);
        }
        i = i + 1;
    }
    if (c_cons_n >= MAX_TX) return refuse("CONSUMED_LEDGER_FULL", 1);

    pos = c_ap(alt_name, 0, 64, "batch_");
    pos = c_ap(alt_name, pos, 64, batch);
    alt_name[pos] = 0;

    matched = 0;
    name_hit = 0;
    i = 0;
    while (i < c_max_slots) {
        if (c_st[i] == 3 && c_cons[i] == 0) {
            if (streq(c_name + i * 32, batch) || streq(c_name + i * 32, alt_name)) {
                name_hit = 1;
                if (c_off[i] < 0 || c_len[i] <= 0 || c_off[i] + c_len[i] > c_arena_used) {
                    return refuse("ARENA_CORRUPT", 1);
                }
                /* GFR2-03: Re-hash LIVE arena bytes directly */
                sha256_hex(c_arena + c_off[i], c_len[i], live_sha);
                if (!streq(live_sha, c_sha + i * 65)) return refuse("ARENA_CORRUPT", 1);
                if (streq(live_sha, store_sha) || streq(live_sha, unseal_sha)) {
                    c_cons[i] = 1;
                    matched = matched + 1;
                }
            }
        }
        i = i + 1;
    }
    if (matched == 0 && name_hit == 1) return refuse("SEAL_PAYLOAD_MISMATCH", 1);
    if (matched == 0) return refuse("NO_ACTIVE_SLOT_MATCH", 1);

    /* Record durable consumption entry surviving future eviction */
    c_cons_cid[c_cons_n] = cid;
    scopy(c_cons_sha + c_cons_n * 65, store_sha, 65);
    c_cons_n = c_cons_n + 1;
    c_commits = c_commits + 1;

    if (!c_save_pool(pool_dir)) return refuse("WRITE_FAIL", 1);

    pos = 0;
    pos = c_ap(c_logbuf, pos, 1024, "COMMIT cid=");
    pos = c_ap(c_logbuf, pos, 1024, cid8);
    pos = c_ap(c_logbuf, pos, 1024, " batch=");
    pos = c_ap(c_logbuf, pos, 1024, batch);
    pos = c_ap(c_logbuf, pos, 1024, " consumed_slots=");
    pos = c_ap_num(c_logbuf, pos, 1024, matched);
    pos = c_ap(c_logbuf, pos, 1024, " commits=");
    pos = c_ap_num(c_logbuf, pos, 1024, c_commits);
    pos = c_ap(c_logbuf, pos, 1024, " sha256=");
    pos = c_ap(c_logbuf, pos, 1024, store_sha);
    pos = c_ap(c_logbuf, pos, 1024, "\n");
    if (pos > 0 && join_path_checked(pool_dir, "last_commit.txt", c_path)) {
        write_file_checked(c_path, c_logbuf, pos, 0);
    }

    ws("COMMIT_OK batch="); ws(batch);
    ws(" cid="); ws(cid8);
    ws(" consumed_slots="); wdec(matched);
    ws(" commits="); wdec(c_commits);
    ws(" gen="); wdec(c_gen);
    ws(" sha256="); ws(store_sha);
    ws("\n");
    return 0;
}

long do_status(char *pool_dir, char *store_dir)
{
    long vrc;
    long i;
    long pr;
    long au;
    long ac;
    long tb;
    long em;

    if (c_load_pool(pool_dir) != 0) return refuse("POOL_LOAD_FAIL", 1);
    vrc = c_verify_store(store_dir, 0);
    if (vrc == -1) return refuse("CHAIN_READ_FAIL", 1);
    if (vrc == -2) return refuse("CHAIN_CORRUPT", 1);

    pr = 0;
    au = 0;
    ac = 0;
    tb = 0;
    em = 0;
    i = 0;
    while (i < c_max_slots) {
        if (c_st[i] == 1 || c_st[i] == 2) pr = pr + 1;
        else if (c_st[i] == 3 && c_cons[i] == 0) au = au + 1;
        else if (c_st[i] == 3 && c_cons[i] == 1) ac = ac + 1;
        else if (c_st[i] == 4) tb = tb + 1;
        else em = em + 1;
        i = i + 1;
    }

    ws("STATUS_OK cap="); wdec(c_arena_cap);
    ws(" slots="); wdec(c_max_slots);
    ws(" used="); wdec(c_arena_used);
    ws(" res_focus="); wdec(c_res_focus);
    ws(" res_mid="); wdec(c_res_mid);
    ws(" prot="); wdec(pr);
    ws(" act_u="); wdec(au);
    ws(" act_c="); wdec(ac);
    ws(" compact="); wdec(tb);
    ws(" empty="); wdec(em);
    ws(" cycles="); wdec(c_cycles);
    ws(" evictions="); wdec(c_evictions);
    ws(" commits="); wdec(c_commits);
    ws(" consumed_hist="); wdec(c_cons_n);
    ws(" chain_rows="); wdec(c_chain_rows);
    ws(" gen="); wdec(c_gen);
    ws("\n");
    return 0;
}

long main(void)
{
    long ac;
    ac = kct_argc();
    if (ac < 4) return refuse("BAD_ARGC", 2);
    if (get_arg(1, c_cmd, 32) < 0) return refuse("ARG_OVERFLOW", 2);

    if (streq(c_cmd, "status") && ac == 4) {
        if (get_arg(2, c_a1, PATH_CAP) < 0 || get_arg(3, c_a2, PATH_CAP) < 0) return refuse("ARG_OVERFLOW", 2);
        return do_status(c_a1, c_a2);
    }
    if (streq(c_cmd, "commit_verified_actual") && ac == 7) {
        if (get_arg(2, c_a1, PATH_CAP) < 0 || get_arg(3, c_a2, PATH_CAP) < 0 ||
            get_arg(4, c_a3, PATH_CAP) < 0 || get_arg(5, c_a4, 64) < 0 ||
            get_arg(6, c_a5, PATH_CAP) < 0) return refuse("ARG_OVERFLOW", 2);
        return do_commit_verified_actual(c_a1, c_a2, c_a3, c_a4, c_a5);
    }
    return refuse("BAD_ARGC", 2);
}
