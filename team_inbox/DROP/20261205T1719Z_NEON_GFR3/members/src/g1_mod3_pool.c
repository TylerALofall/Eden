/*
 * g1_mod3_pool.c -- Stage 3 G1 Module 3: kct_06b_l3_pool (Rev 3)
 * Pure 5-syscall KCT C99. Zero heap, zero float, zero libc.
 * Joined with g1_shared_contract.c via authorized kct_tu_join (A19-02).
 *
 * Authoritative Transaction State (closes GFR2-01..GFR2-04 from Sol a07e9f0):
 *   - Paired A/B checkpoints: pool_state_a.txt + pool_arena_a.bin vs
 *     pool_state_b.txt + pool_arena_b.bin, with arena_sha256 inside signed state.
 *   - Durable CONSUMED ledger embedded in state (survives eviction & A/B recovery).
 *   - Heartbeat decay thresholds:
 *       st=3 && consumed==1 && age >= 10 -> st=4 (<=607B compact summary in arena)
 *       st=4 && age >= 20 -> st=0 (evicted / descriptor reclaimed)
 *       st=3 && consumed==0 -> NEVER compacted or evicted (A01).
 *   - 16 descriptors in pyr64k (0..15), 8 in leg16k (0..7).
 */

#define POOL_MAX_SLOTS 16
#define DECAY_COMPACT_BEATS 10
#define DECAY_EVICT_BEATS 20

char p_cmd[32];
char p_a1[PATH_CAP];
char p_a2[PATH_CAP];
char p_a3[PATH_CAP];
char p_a4[64];
char p_a5[64];
char p_a6[64];
char p_a7[64];

char p_path[PATH_CAP];
char p_arena[ARENA_PYR64K];
char p_arena_b[ARENA_PYR64K];
char p_new_arena[ARENA_PYR64K];
char p_inbuf[FILE_CAP];
char p_stbuf[16384];
char p_stbuf_b[16384];
char p_wbuf[1024];

long p_gen;
long p_arena_cap;
long p_max_slots;
long p_arena_used;
long p_res_focus;
long p_res_mid;
long p_cycles;
long p_evictions;
long p_commits;
long p_cons_n;
char p_arena_sha[65];

long p_st[POOL_MAX_SLOTS];
long p_tier[POOL_MAX_SLOTS];
long p_off[POOL_MAX_SLOTS];
long p_len[POOL_MAX_SLOTS];
long p_cons[POOL_MAX_SLOTS];
long p_age[POOL_MAX_SLOTS];
long p_ep[POOL_MAX_SLOTS];
char p_name[512];
char p_sha[1040];

long p_cons_cid[MAX_TX];
char p_cons_sha[4160];

long p_ap(char *dst, long pos, long cap, char *src)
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

long p_ap_num(char *dst, long pos, long cap, long v)
{
    char nb[32];
    if (pos < 0) return -1;
    fmt_dec(v, nb);
    return p_ap(dst, pos, cap, nb);
}

long p_next_tok(char *buf, long len, long *pos, char *out, long cap)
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

long p_read_tok_u63(char *buf, long len, long *pos, long *out)
{
    char tok[64];
    if (p_next_tok(buf, len, pos, tok, 64) <= 0) return -1;
    return parse_u63_strict(tok, out);
}

long pool_recompute_reserves(void)
{
    long avail_b;
    avail_b = p_arena_cap - p_arena_used;
    if (avail_b < 0) avail_b = 0;
    if (p_arena_cap < ARENA_PYR64K) {
        p_res_focus = 0;
        p_res_mid = 0;
        return 0;
    }
    if (avail_b >= RESERVE_BYTES) {
        p_res_focus = RESERVE_BYTES;
        avail_b = avail_b - RESERVE_BYTES;
    } else {
        p_res_focus = avail_b;
        avail_b = 0;
    }
    if (avail_b >= RESERVE_BYTES) p_res_mid = RESERVE_BYTES;
    else p_res_mid = avail_b;
    return 0;
}

/* Parse signed state + verify paired arena file SHA-256 */
long pool_parse_pair(char *buf, long len, char *dir, char *arena_fn, char *arena_dst, long *out_gen)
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
    if (p_next_tok(buf, body_end, &pos, tok, 128) <= 0 || !streq(tok, "POOL")) return -2;
    if (p_read_tok_u63(buf, body_end, &pos, &v) != 0) return -2; p_gen = v;
    if (p_read_tok_u63(buf, body_end, &pos, &v) != 0) return -2; p_arena_cap = v;
    if (p_read_tok_u63(buf, body_end, &pos, &v) != 0) return -2; p_max_slots = v;
    if (p_max_slots != SLOTS_PYR64K && p_max_slots != SLOTS_LEG16K) return -2;
    if (p_read_tok_u63(buf, body_end, &pos, &v) != 0) return -2; p_arena_used = v;
    if (p_arena_used < 0 || p_arena_used > p_arena_cap) return -2;
    if (p_read_tok_u63(buf, body_end, &pos, &v) != 0) return -2; p_res_focus = v;
    if (p_read_tok_u63(buf, body_end, &pos, &v) != 0) return -2; p_res_mid = v;
    if (p_read_tok_u63(buf, body_end, &pos, &v) != 0) return -2; p_cycles = v;
    if (p_read_tok_u63(buf, body_end, &pos, &v) != 0) return -2; p_evictions = v;
    if (p_read_tok_u63(buf, body_end, &pos, &v) != 0) return -2; p_commits = v;
    if (p_read_tok_u63(buf, body_end, &pos, &v) != 0) return -2; p_cons_n = v;
    if (p_cons_n < 0 || p_cons_n > MAX_TX) return -2;
    if (p_next_tok(buf, body_end, &pos, p_arena_sha, 65) != 64) return -2;

    i = 0;
    while (i < p_max_slots) {
        if (p_next_tok(buf, body_end, &pos, tok, 128) <= 0 || !streq(tok, "SLOT")) return -2;
        if (p_read_tok_u63(buf, body_end, &pos, &idx) != 0 || idx != i) return -2;
        if (p_read_tok_u63(buf, body_end, &pos, &v) != 0) return -2; p_st[i] = v;
        if (p_read_tok_u63(buf, body_end, &pos, &v) != 0) return -2; p_tier[i] = v;
        if (p_read_tok_u63(buf, body_end, &pos, &v) != 0) return -2; p_off[i] = v;
        if (p_read_tok_u63(buf, body_end, &pos, &v) != 0) return -2; p_len[i] = v;
        if (p_read_tok_u63(buf, body_end, &pos, &v) != 0) return -2; p_cons[i] = v;
        if (p_read_tok_u63(buf, body_end, &pos, &v) != 0) return -2; p_age[i] = v;
        if (p_read_tok_u63(buf, body_end, &pos, &v) != 0) return -2; p_ep[i] = v;
        if (p_next_tok(buf, body_end, &pos, p_name + i * 32, 32) <= 0) return -2;
        if (p_next_tok(buf, body_end, &pos, p_sha + i * 65, 65) <= 0) return -2;
        i = i + 1;
    }

    i = 0;
    while (i < p_cons_n) {
        if (p_next_tok(buf, body_end, &pos, tok, 128) <= 0 || !streq(tok, "CONSUMED")) return -2;
        if (p_read_tok_u63(buf, body_end, &pos, &v) != 0) return -2; p_cons_cid[i] = v;
        if (p_next_tok(buf, body_end, &pos, p_cons_sha + i * 65, 65) != 64) return -2;
        i = i + 1;
    }

    /* Verify paired arena file length and SHA-256 */
    if (!join_path_checked(dir, arena_fn, p_path)) return -1;
    alen = read_file_checked(p_path, arena_dst, ARENA_PYR64K);
    if (alen != p_arena_used) return -3;
    sha256_hex(arena_dst, alen, calc_sha);
    if (!streq(calc_sha, p_arena_sha)) return -3;

    *out_gen = p_gen;
    return 0;
}

/* Authoritative paired A/B checkpoint recovery: identical logic in Pool and Commit */
long pool_load_state(char *dir)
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

    if (!join_path_checked(dir, "pool_state_a.txt", p_path)) return -1;
    len_a = read_file_checked(p_path, p_stbuf, 16384);
    if (len_a > 0 && pool_parse_pair(p_stbuf, len_a, dir, "pool_arena_a.bin", p_arena, &gen_a) == 0) ok_a = 1;

    if (!join_path_checked(dir, "pool_state_b.txt", p_path)) return -1;
    len_b = read_file_checked(p_path, p_stbuf_b, 16384);
    if (len_b > 0 && pool_parse_pair(p_stbuf_b, len_b, dir, "pool_arena_b.bin", p_arena_b, &gen_b) == 0) ok_b = 1;

    if (!ok_a && !ok_b) return -2;
    use_b = 0;
    if (ok_b && (!ok_a || gen_b >= gen_a)) use_b = 1;

    if (use_b) {
        if (pool_parse_pair(p_stbuf_b, len_b, dir, "pool_arena_b.bin", p_arena_b, &dummy) != 0) return -2;
        k = 0;
        while (k < p_arena_used) {
            p_arena[k] = p_arena_b[k];
            k = k + 1;
        }
    } else {
        if (pool_parse_pair(p_stbuf, len_a, dir, "pool_arena_a.bin", p_arena, &dummy) != 0) return -2;
    }
    return 0;
}

/* Save paired arena_<side>.bin FIRST, then signed state_<side>.txt with arena_sha256 */
long pool_save_state(char *dir)
{
    long pos;
    long i;
    char sha[65];

    p_gen = p_gen + 1;
    sha256_hex(p_arena, p_arena_used, p_arena_sha);

    if ((p_gen % 2) == 1) {
        if (!join_path_checked(dir, "pool_arena_a.bin", p_path)) return 0;
    } else {
        if (!join_path_checked(dir, "pool_arena_b.bin", p_path)) return 0;
    }
    if (!write_file_checked(p_path, p_arena, p_arena_used, 0)) return 0;

    pos = 0;
    pos = p_ap(p_stbuf, pos, 16000, "POOL ");
    pos = p_ap_num(p_stbuf, pos, 16000, p_gen);
    pos = p_ap(p_stbuf, pos, 16000, " ");
    pos = p_ap_num(p_stbuf, pos, 16000, p_arena_cap);
    pos = p_ap(p_stbuf, pos, 16000, " ");
    pos = p_ap_num(p_stbuf, pos, 16000, p_max_slots);
    pos = p_ap(p_stbuf, pos, 16000, " ");
    pos = p_ap_num(p_stbuf, pos, 16000, p_arena_used);
    pos = p_ap(p_stbuf, pos, 16000, " ");
    pos = p_ap_num(p_stbuf, pos, 16000, p_res_focus);
    pos = p_ap(p_stbuf, pos, 16000, " ");
    pos = p_ap_num(p_stbuf, pos, 16000, p_res_mid);
    pos = p_ap(p_stbuf, pos, 16000, " ");
    pos = p_ap_num(p_stbuf, pos, 16000, p_cycles);
    pos = p_ap(p_stbuf, pos, 16000, " ");
    pos = p_ap_num(p_stbuf, pos, 16000, p_evictions);
    pos = p_ap(p_stbuf, pos, 16000, " ");
    pos = p_ap_num(p_stbuf, pos, 16000, p_commits);
    pos = p_ap(p_stbuf, pos, 16000, " ");
    pos = p_ap_num(p_stbuf, pos, 16000, p_cons_n);
    pos = p_ap(p_stbuf, pos, 16000, " ");
    pos = p_ap(p_stbuf, pos, 16000, p_arena_sha);
    pos = p_ap(p_stbuf, pos, 16000, "\n");

    i = 0;
    while (i < p_max_slots) {
        pos = p_ap(p_stbuf, pos, 16000, "SLOT ");
        pos = p_ap_num(p_stbuf, pos, 16000, i);
        pos = p_ap(p_stbuf, pos, 16000, " ");
        pos = p_ap_num(p_stbuf, pos, 16000, p_st[i]);
        pos = p_ap(p_stbuf, pos, 16000, " ");
        pos = p_ap_num(p_stbuf, pos, 16000, p_tier[i]);
        pos = p_ap(p_stbuf, pos, 16000, " ");
        pos = p_ap_num(p_stbuf, pos, 16000, p_off[i]);
        pos = p_ap(p_stbuf, pos, 16000, " ");
        pos = p_ap_num(p_stbuf, pos, 16000, p_len[i]);
        pos = p_ap(p_stbuf, pos, 16000, " ");
        pos = p_ap_num(p_stbuf, pos, 16000, p_cons[i]);
        pos = p_ap(p_stbuf, pos, 16000, " ");
        pos = p_ap_num(p_stbuf, pos, 16000, p_age[i]);
        pos = p_ap(p_stbuf, pos, 16000, " ");
        pos = p_ap_num(p_stbuf, pos, 16000, p_ep[i]);
        pos = p_ap(p_stbuf, pos, 16000, " ");
        pos = p_ap(p_stbuf, pos, 16000, p_name + i * 32);
        pos = p_ap(p_stbuf, pos, 16000, " ");
        pos = p_ap(p_stbuf, pos, 16000, p_sha + i * 65);
        pos = p_ap(p_stbuf, pos, 16000, "\n");
        i = i + 1;
    }

    i = 0;
    while (i < p_cons_n) {
        pos = p_ap(p_stbuf, pos, 16000, "CONSUMED ");
        pos = p_ap_num(p_stbuf, pos, 16000, p_cons_cid[i]);
        pos = p_ap(p_stbuf, pos, 16000, " ");
        pos = p_ap(p_stbuf, pos, 16000, p_cons_sha + i * 65);
        pos = p_ap(p_stbuf, pos, 16000, "\n");
        i = i + 1;
    }

    if (pos < 0) return 0;
    sha256_hex(p_stbuf, pos, sha);
    pos = p_ap(p_stbuf, pos, 16384, "SHA256 ");
    pos = p_ap(p_stbuf, pos, 16384, sha);
    pos = p_ap(p_stbuf, pos, 16384, "\n");
    if (pos < 0) return 0;

    if ((p_gen % 2) == 1) {
        if (!join_path_checked(dir, "pool_state_a.txt", p_path)) return 0;
    } else {
        if (!join_path_checked(dir, "pool_state_b.txt", p_path)) return 0;
    }
    return write_file_checked(p_path, p_stbuf, pos, 0);
}

long write_witness_b(char *dir, char *phase, long slot, long off, long len, char *sha, long ep, char *name)
{
    long pos;
    pos = 0;
    pos = p_ap(p_wbuf, pos, 1024, "PHASE=");
    pos = p_ap(p_wbuf, pos, 1024, phase);
    pos = p_ap(p_wbuf, pos, 1024, " slot=");
    pos = p_ap_num(p_wbuf, pos, 1024, slot);
    pos = p_ap(p_wbuf, pos, 1024, " off=");
    pos = p_ap_num(p_wbuf, pos, 1024, off);
    pos = p_ap(p_wbuf, pos, 1024, " len=");
    pos = p_ap_num(p_wbuf, pos, 1024, len);
    pos = p_ap(p_wbuf, pos, 1024, " sha=");
    pos = p_ap(p_wbuf, pos, 1024, sha);
    pos = p_ap(p_wbuf, pos, 1024, " epoch=");
    pos = p_ap_num(p_wbuf, pos, 1024, ep);
    pos = p_ap(p_wbuf, pos, 1024, " name=");
    pos = p_ap(p_wbuf, pos, 1024, name);
    pos = p_ap(p_wbuf, pos, 1024, "\n");
    if (pos < 0) return 0;
    if (!join_path_checked(dir, "pool_witness_b.txt", p_path)) return 0;
    return write_file_checked(p_path, p_wbuf, pos, 0);
}

long pool_compact_ascending(void)
{
    long order[POOL_MAX_SLOTS];
    long n_live;
    long i;
    long j;
    long tmp;
    long cur_off;
    long s;
    long k;
    long oj;

    n_live = 0;
    i = 0;
    while (i < p_max_slots) {
        if ((p_st[i] == 1 || p_st[i] == 2 || p_st[i] == 3 || p_st[i] == 4) && p_len[i] > 0) {
            order[n_live] = i;
            n_live = n_live + 1;
        }
        i = i + 1;
    }

    i = 1;
    while (i < n_live) {
        tmp = order[i];
        j = i - 1;
        while (j >= 0) {
            oj = order[j];
            if (p_off[oj] > p_off[tmp]) {
                order[j + 1] = oj;
                j = j - 1;
            } else {
                break;
            }
        }
        order[j + 1] = tmp;
        i = i + 1;
    }

    cur_off = 0;
    i = 0;
    while (i < n_live) {
        s = order[i];
        k = 0;
        while (k < p_len[s]) {
            p_new_arena[cur_off + k] = p_arena[p_off[s] + k];
            k = k + 1;
        }
        p_off[s] = cur_off;
        cur_off = cur_off + p_len[s];
        i = i + 1;
    }
    k = 0;
    while (k < cur_off) {
        p_arena[k] = p_new_arena[k];
        k = k + 1;
    }
    p_arena_used = cur_off;
    pool_recompute_reserves();
    return 0;
}

long do_init_pool(char *dir, char *prof)
{
    long i;
    if (streq(prof, "pyr64k")) {
        p_arena_cap = ARENA_PYR64K;
        p_max_slots = SLOTS_PYR64K;
    } else if (streq(prof, "leg16k")) {
        p_arena_cap = ARENA_LEG16K;
        p_max_slots = SLOTS_LEG16K;
    } else {
        return refuse("BAD_PROFILE", 1);
    }
    p_gen = 0;
    p_arena_used = 0;
    p_cycles = 0;
    p_evictions = 0;
    p_commits = 0;
    p_cons_n = 0;
    i = 0;
    while (i < POOL_MAX_SLOTS) {
        p_st[i] = 0;
        p_tier[i] = 0;
        p_off[i] = 0;
        p_len[i] = 0;
        p_cons[i] = 0;
        p_age[i] = 0;
        p_ep[i] = 0;
        scopy(p_name + i * 32, "none", 32);
        scopy(p_sha + i * 65, "none", 65);
        i = i + 1;
    }
    pool_recompute_reserves();
    if (!pool_save_state(dir)) return refuse("WRITE_FAIL", 1);
    ws("POOL_INIT_OK profile="); ws(prof);
    ws(" cap="); wdec(p_arena_cap);
    ws(" slots="); wdec(p_max_slots);
    ws(" res_focus="); wdec(p_res_focus);
    ws(" res_mid="); wdec(p_res_mid);
    ws(" gen="); wdec(p_gen);
    ws("\n");
    return 0;
}

long do_load_protected_pyr(char *dir, char *slot_s, char *in_p, char *tier_s, char *ures_s, char *ep_s, char *name)
{
    long slot;
    long tier;
    long ures;
    long ep;
    long flen;
    long limit;
    long i;
    long new_st;
    char sha[65];

    if (parse_u63_strict(slot_s, &slot) != 0) return refuse("BAD_SLOT", 1);
    if (parse_u63_strict(tier_s, &tier) != 0 || tier < 1 || tier > 2) return refuse("BAD_TIER", 1);
    if (parse_u63_strict(ures_s, &ures) != 0 || ures < 0 || ures > 1) return refuse("BAD_NUMERIC", 1);
    if (parse_u63_strict(ep_s, &ep) != 0) return refuse("BAD_NUMERIC", 1);
    if (!valid_name(name)) return refuse("INVALID_NAME", 1);
    if (ures == 1) return refuse("RESERVE_DENIED_PROTECTED", 1);

    if (pool_load_state(dir) != 0) return refuse("POOL_LOAD_FAIL", 1);
    if (slot < 0 || slot >= p_max_slots) return refuse("BAD_SLOT", 1);
    if (p_st[slot] != 0) return refuse("SLOT_OCCUPIED", 1);

    flen = read_file_checked(in_p, p_inbuf, FILE_CAP);
    if (flen <= 0) return refuse("INPUT_READ_FAIL", 1);

    if (p_arena_cap == ARENA_PYR64K) limit = p_arena_cap - (2 * RESERVE_BYTES);
    else limit = p_arena_cap;
    if (p_arena_used + flen > limit) return refuse("ARENA_FULL", 1);

    sha256_hex(p_inbuf, flen, sha);
    i = 0;
    while (i < flen) {
        p_arena[p_arena_used + i] = p_inbuf[i];
        i = i + 1;
    }
    if (tier == 1) new_st = 1;
    else new_st = 2;

    p_st[slot] = new_st;
    p_tier[slot] = tier;
    p_off[slot] = p_arena_used;
    p_len[slot] = flen;
    p_cons[slot] = 0;
    p_age[slot] = 0;
    p_ep[slot] = ep;
    scopy(p_name + slot * 32, name, 32);
    scopy(p_sha + slot * 65, sha, 65);
    p_arena_used = p_arena_used + flen;
    pool_recompute_reserves();

    if (!pool_save_state(dir)) return refuse("WRITE_FAIL", 1);
    ws("LOAD_PROT_OK slot="); wdec(slot);
    ws(" st="); wdec(new_st);
    ws(" tier="); wdec(tier);
    ws(" off="); wdec(p_off[slot]);
    ws(" len="); wdec(flen);
    ws(" res_focus="); wdec(p_res_focus);
    ws(" res_mid="); wdec(p_res_mid);
    ws(" gen="); wdec(p_gen);
    ws("\n");
    return 0;
}

long do_grant_slot_view(char *dir, char *slot_s, char *out_p)
{
    long slot;
    char sha[65];

    if (parse_u63_strict(slot_s, &slot) != 0) return refuse("BAD_SLOT", 1);
    if (pool_load_state(dir) != 0) return refuse("POOL_LOAD_FAIL", 1);
    if (slot < 0 || slot >= p_max_slots) return refuse("BAD_SLOT", 1);
    if (p_st[slot] == 0) return refuse("SLOT_EMPTY", 1);
    if (p_off[slot] < 0 || p_len[slot] <= 0 || p_off[slot] + p_len[slot] > p_arena_used) return refuse("ARENA_CORRUPT", 1);

    sha256_hex(p_arena + p_off[slot], p_len[slot], sha);
    if (!streq(sha, p_sha + slot * 65)) return refuse("SLOT_SHA_MISMATCH", 1);
    if (!write_file_checked(out_p, p_arena + p_off[slot], p_len[slot], 0)) return refuse("WRITE_FAIL", 1);

    ws("GRANT_OK slot="); wdec(slot);
    ws(" st="); wdec(p_st[slot]);
    ws(" bytes="); wdec(p_len[slot]);
    ws(" sha256="); ws(sha);
    ws("\n");
    return 0;
}

long do_coupled_admit_pyr(char *dir, char *slot_s, char *in_p, char *tier_s, char *ures_s, char *ep_s, char *name)
{
    long slot;
    long tier;
    long ures;
    long ep;
    long flen;
    long limit;
    long i;
    long new_off;
    char sha[65];

    if (parse_u63_strict(slot_s, &slot) != 0) return refuse("BAD_SLOT", 1);
    if (parse_u63_strict(tier_s, &tier) != 0 || tier < 1 || tier > 3) return refuse("BAD_TIER", 1);
    if (parse_u63_strict(ures_s, &ures) != 0 || ures < 0 || ures > 1) return refuse("BAD_NUMERIC", 1);
    if (parse_u63_strict(ep_s, &ep) != 0) return refuse("BAD_NUMERIC", 1);
    if (!valid_name(name)) return refuse("INVALID_NAME", 1);

    if (pool_load_state(dir) != 0) return refuse("POOL_LOAD_FAIL", 1);
    if (slot < 0 || slot >= p_max_slots) return refuse("BAD_SLOT", 1);
    if (p_max_slots == SLOTS_PYR64K && slot == 9) return refuse("PROTECTED_SLOT_DENIED", 1);
    if (p_st[slot] != 0) return refuse("SLOT_OCCUPIED", 1);

    flen = read_file_checked(in_p, p_inbuf, FILE_CAP);
    if (flen <= 0) return refuse("INPUT_READ_FAIL", 1);

    if (p_arena_cap == ARENA_PYR64K) {
        if (ures == 1) limit = p_arena_cap;
        else limit = p_arena_cap - (2 * RESERVE_BYTES);
    } else {
        limit = p_arena_cap;
    }
    if (p_arena_used + flen > limit) return refuse("ARENA_FULL", 1);

    sha256_hex(p_inbuf, flen, sha);
    new_off = p_arena_used;

    if (!write_witness_b(dir, "ADMT", slot, new_off, flen, sha, ep, name)) return refuse("WRITE_FAIL", 1);

    i = 0;
    while (i < flen) {
        p_arena[new_off + i] = p_inbuf[i];
        i = i + 1;
    }
    p_st[slot] = 3;
    p_tier[slot] = tier;
    p_off[slot] = new_off;
    p_len[slot] = flen;
    p_cons[slot] = 0;
    p_age[slot] = 0;
    p_ep[slot] = ep;
    scopy(p_name + slot * 32, name, 32);
    scopy(p_sha + slot * 65, sha, 65);
    p_arena_used = p_arena_used + flen;
    p_cycles = p_cycles + 1;
    pool_recompute_reserves();

    if (!pool_save_state(dir)) return refuse("WRITE_FAIL", 1);
    if (!write_witness_b(dir, "PUBL", slot, new_off, flen, sha, ep, name)) return refuse("WRITE_FAIL", 1);

    ws("ADMIT_OK slot="); wdec(slot);
    ws(" off="); wdec(new_off);
    ws(" len="); wdec(flen);
    ws(" tier="); wdec(tier);
    ws(" res_focus="); wdec(p_res_focus);
    ws(" res_mid="); wdec(p_res_mid);
    ws(" cycle="); wdec(p_cycles);
    ws(" gen="); wdec(p_gen);
    ws("\n");
    return 0;
}

/* GFR2-04: Heartbeat-threshold staged compaction:
 *   - Advance age by ticks for st=3 and st=4 slots.
 *   - st=3 && consumed==1 && age >= 10 -> st=4 (<=607B compact summary in arena).
 *   - st=4 && age >= 20 -> st=0 (evicted / descriptor reclaimed).
 *   - st=3 && consumed==0 -> NEVER compacted or evicted (A01).
 */
long do_coupled_tick(char *dir, char *ticks_s)
{
    long ticks;
    long i;
    long compacted;
    long evicted;
    long act;
    long pos;
    long k;
    char csha[65];

    if (parse_u63_strict(ticks_s, &ticks) != 0 || ticks < 1) return refuse("BAD_NUMERIC", 1);
    if (pool_load_state(dir) != 0) return refuse("POOL_LOAD_FAIL", 1);

    compacted = 0;
    evicted = 0;
    act = 0;
    i = 0;
    while (i < p_max_slots) {
        if (p_st[i] == 4) {
            p_age[i] = p_age[i] + ticks;
            if (p_age[i] >= DECAY_EVICT_BEATS) {
                p_st[i] = 0;
                p_tier[i] = 0;
                p_off[i] = 0;
                p_len[i] = 0;
                p_cons[i] = 0;
                p_age[i] = 0;
                p_ep[i] = 0;
                scopy(p_name + i * 32, "none", 32);
                scopy(p_sha + i * 65, "none", 65);
                p_evictions = p_evictions + 1;
                evicted = evicted + 1;
            }
        } else if (p_st[i] == 3) {
            p_age[i] = p_age[i] + ticks;
            if (p_cons[i] == 1 && p_age[i] >= DECAY_COMPACT_BEATS) {
                pos = 0;
                pos = p_ap(p_wbuf, pos, COMPACT_CAP, "COMPACT slot=");
                pos = p_ap_num(p_wbuf, pos, COMPACT_CAP, i);
                pos = p_ap(p_wbuf, pos, COMPACT_CAP, " name=");
                pos = p_ap(p_wbuf, pos, COMPACT_CAP, p_name + i * 32);
                pos = p_ap(p_wbuf, pos, COMPACT_CAP, " epoch=");
                pos = p_ap_num(p_wbuf, pos, COMPACT_CAP, p_ep[i]);
                pos = p_ap(p_wbuf, pos, COMPACT_CAP, " orig_bytes=");
                pos = p_ap_num(p_wbuf, pos, COMPACT_CAP, p_len[i]);
                pos = p_ap(p_wbuf, pos, COMPACT_CAP, " sha=");
                pos = p_ap(p_wbuf, pos, COMPACT_CAP, p_sha + i * 65);
                pos = p_ap(p_wbuf, pos, COMPACT_CAP, "\n");
                if (pos < 0 || pos > COMPACT_CAP) return refuse("COMPACT_CAP_EXCEEDED", 1);
                sha256_hex(p_wbuf, pos, csha);

                if (pos <= p_len[i]) {
                    k = 0;
                    while (k < pos) {
                        p_arena[p_off[i] + k] = p_wbuf[k];
                        k = k + 1;
                    }
                    p_len[i] = pos;
                } else {
                    if (p_arena_used + pos > p_arena_cap) return refuse("ARENA_FULL", 1);
                    k = 0;
                    while (k < pos) {
                        p_arena[p_arena_used + k] = p_wbuf[k];
                        k = k + 1;
                    }
                    p_off[i] = p_arena_used;
                    p_len[i] = pos;
                    p_arena_used = p_arena_used + pos;
                }
                scopy(p_sha + i * 65, csha, 65);
                p_st[i] = 4;
                compacted = compacted + 1;
            } else {
                act = act + 1;
            }
        }
        i = i + 1;
    }

    if (compacted > 0 || evicted > 0) pool_compact_ascending();
    else pool_recompute_reserves();

    if (!pool_save_state(dir)) return refuse("WRITE_FAIL", 1);
    ws("TICK_OK ticks="); wdec(ticks);
    ws(" compacted="); wdec(compacted);
    ws(" evicted="); wdec(evicted);
    ws(" active="); wdec(act);
    ws(" arena_used="); wdec(p_arena_used);
    ws(" res_focus="); wdec(p_res_focus);
    ws(" res_mid="); wdec(p_res_mid);
    ws(" gen="); wdec(p_gen);
    ws("\n");
    return 0;
}

long do_inspect_slot(char *dir, char *slot_s)
{
    long slot;
    if (parse_u63_strict(slot_s, &slot) != 0) return refuse("BAD_SLOT", 1);
    if (pool_load_state(dir) != 0) return refuse("POOL_LOAD_FAIL", 1);
    if (slot < 0 || slot >= p_max_slots) return refuse("BAD_SLOT", 1);
    ws("SLOT_INFO slot="); wdec(slot);
    ws(" st="); wdec(p_st[slot]);
    ws(" tier="); wdec(p_tier[slot]);
    ws(" off="); wdec(p_off[slot]);
    ws(" len="); wdec(p_len[slot]);
    ws(" consumed="); wdec(p_cons[slot]);
    ws(" age="); wdec(p_age[slot]);
    ws(" epoch="); wdec(p_ep[slot]);
    ws(" name="); ws(p_name + slot * 32);
    ws(" gen="); wdec(p_gen);
    ws("\n");
    return 0;
}

long main(void)
{
    long ac;
    ac = kct_argc();
    if (ac < 4) return refuse("BAD_ARGC", 2);
    if (get_arg(1, p_cmd, 32) < 0) return refuse("ARG_OVERFLOW", 2);

    if (streq(p_cmd, "init_pool") && ac == 4) {
        if (get_arg(2, p_a1, PATH_CAP) < 0 || get_arg(3, p_a2, PATH_CAP) < 0) return refuse("ARG_OVERFLOW", 2);
        return do_init_pool(p_a1, p_a2);
    }
    if (streq(p_cmd, "coupled_tick") && ac == 4) {
        if (get_arg(2, p_a1, PATH_CAP) < 0 || get_arg(3, p_a2, PATH_CAP) < 0) return refuse("ARG_OVERFLOW", 2);
        return do_coupled_tick(p_a1, p_a2);
    }
    if (streq(p_cmd, "inspect_slot") && ac == 4) {
        if (get_arg(2, p_a1, PATH_CAP) < 0 || get_arg(3, p_a2, PATH_CAP) < 0) return refuse("ARG_OVERFLOW", 2);
        return do_inspect_slot(p_a1, p_a2);
    }
    if (streq(p_cmd, "grant_slot_view") && ac == 5) {
        if (get_arg(2, p_a1, PATH_CAP) < 0 || get_arg(3, p_a2, PATH_CAP) < 0 || get_arg(4, p_a3, PATH_CAP) < 0) return refuse("ARG_OVERFLOW", 2);
        return do_grant_slot_view(p_a1, p_a2, p_a3);
    }
    if (streq(p_cmd, "load_protected_pyr") && ac == 9) {
        if (get_arg(2, p_a1, PATH_CAP) < 0 || get_arg(3, p_a2, PATH_CAP) < 0 || get_arg(4, p_a3, PATH_CAP) < 0 ||
            get_arg(5, p_a4, 64) < 0 || get_arg(6, p_a5, 64) < 0 || get_arg(7, p_a6, 64) < 0 || get_arg(8, p_a7, 64) < 0) return refuse("ARG_OVERFLOW", 2);
        return do_load_protected_pyr(p_a1, p_a2, p_a3, p_a4, p_a5, p_a6, p_a7);
    }
    if (streq(p_cmd, "coupled_admit_pyr") && ac == 9) {
        if (get_arg(2, p_a1, PATH_CAP) < 0 || get_arg(3, p_a2, PATH_CAP) < 0 || get_arg(4, p_a3, PATH_CAP) < 0 ||
            get_arg(5, p_a4, 64) < 0 || get_arg(6, p_a5, 64) < 0 || get_arg(7, p_a6, 64) < 0 || get_arg(8, p_a7, 64) < 0) return refuse("ARG_OVERFLOW", 2);
        return do_coupled_admit_pyr(p_a1, p_a2, p_a3, p_a4, p_a5, p_a6, p_a7);
    }
    return refuse("BAD_ARGC", 2);
}
