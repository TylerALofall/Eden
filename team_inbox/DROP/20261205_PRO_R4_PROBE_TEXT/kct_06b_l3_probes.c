/* kct_06b_l3_probes.c - Complete Pure-KCT probe & negative-fixture generator for WO 03 (G1-C). */
struct kct_obj { char *base; long cap; };
long sys_open(char *path, long flags, long mode);
long sys_read(long fd, char *buf, long n);
long sys_write(long fd, char *buf, long n);
long sys_close(long fd);
#include "kct_argc.c"
#include "kct_arg.c"
#include "kct_sha256.c"

#define PATH_CAP 2048
#define FILE_CAP 65536

char cmd_s[32];
char arg1_s[PATH_CAP];
char arg2_s[PATH_CAP];
char fbuf[FILE_CAP];
char dbuf[FILE_CAP];
char sha_raw[32];
char sha_hex[65];

long slen(char *s) { long n; n = 0; while (s[n]) n = n + 1; return n; }
long streq(char *a, char *b) { long i; i = 0; while (a[i] && a[i] == b[i]) i = i + 1; return a[i] == b[i]; }
long write_all(long fd, char *p, long n) { long k; while (n > 0) { k = sys_write(fd, p, n); if (k <= 0) return 0; p = p + k; n = n - k; } return 1; }
long wln(long fd, char *s) { if (!write_all(fd, s, slen(s))) return 0; if (!write_all(fd, "\n", 1)) return 0; return 1; }
long read_file(char *path, char *buf, long cap) {
    long fd; long tot; long k;
    fd = sys_open(path, 0, 0); if (fd < 0) return -1;
    tot = 0; while (tot < cap) { k = sys_read(fd, buf + tot, cap - tot); if (k <= 0) break; tot = tot + k; }
    sys_close(fd); return tot;
}
long match_at(char *buf, long len, long pos, char *lit) {
    long i; i = 0; while (lit[i]) { if (pos + i >= len) return 0; if (buf[pos + i] != lit[i]) return 0; i = i + 1; } return 1;
}

long do_make_trailing(char *src, char *dst)
{
    long len; long fd;
    len = read_file(src, fbuf, FILE_CAP); if (len <= 0) return 1;
    fd = sys_open(dst, 193, 420); if (fd < 0) return 1;
    write_all(fd, fbuf, len);
    wln(fd, "SUBMIT dest=8 id=121 len=15 -> OK"); wln(fd, "DISPATCH id=121 -> OK rid=21");
    wln(fd, "DRAIN rid=21 for=121 status=OK text=heard 15 bytes beat 1 slot 2");
    wln(fd, "SUBMIT dest=8 id=122 len=15 -> OK"); wln(fd, "DISPATCH id=122 -> OK rid=22");
    wln(fd, "DRAIN rid=22 for=122 status=OK text=heard 15 bytes beat 1 slot 4");
    sys_close(fd); return 0;
}

long do_make_next8(char *dst)
{
    long fd; fd = sys_open(dst, 193, 420); if (fd < 0) return 1;
    wln(fd, "SUBMIT dest=8 id=123 len=15 -> OK"); wln(fd, "DISPATCH id=123 -> OK rid=23");
    wln(fd, "DRAIN rid=23 for=123 status=OK text=heard 15 bytes beat 1 slot 6");
    wln(fd, "SUBMIT dest=8 id=124 len=15 -> OK"); wln(fd, "DISPATCH id=124 -> OK rid=24");
    wln(fd, "DRAIN rid=24 for=124 status=OK text=heard 15 bytes beat 1 slot 8");
    wln(fd, "SUBMIT dest=8 id=125 len=15 -> OK"); wln(fd, "DISPATCH id=125 -> OK rid=25");
    wln(fd, "DRAIN rid=25 for=125 status=OK text=heard 15 bytes beat 1 slot 10");
    wln(fd, "SUBMIT dest=8 id=126 len=15 -> OK"); wln(fd, "DISPATCH id=126 -> OK rid=26");
    wln(fd, "DRAIN rid=26 for=126 status=OK text=heard 15 bytes beat 1 slot 12");
    wln(fd, "SUBMIT dest=8 id=127 len=15 -> OK"); wln(fd, "DISPATCH id=127 -> OK rid=27");
    wln(fd, "DRAIN rid=27 for=127 status=OK text=heard 15 bytes beat 1 slot 14");
    wln(fd, "SUBMIT dest=8 id=128 len=15 -> OK"); wln(fd, "DISPATCH id=128 -> OK rid=28");
    wln(fd, "DRAIN rid=28 for=128 status=OK text=heard 15 bytes beat 1 slot 16");
    wln(fd, "SUBMIT dest=8 id=129 len=15 -> OK"); wln(fd, "DISPATCH id=129 -> OK rid=29");
    wln(fd, "DRAIN rid=29 for=129 status=OK text=heard 15 bytes beat 1 slot 18");
    wln(fd, "SUBMIT dest=8 id=130 len=15 -> OK"); wln(fd, "DISPATCH id=130 -> OK rid=30");
    wln(fd, "DRAIN rid=30 for=130 status=OK text=heard 15 bytes beat 1 slot 20");
    sys_close(fd); return 0;
}

long do_make_cue(char *tok, char *dst)
{
    long fd; fd = sys_open(dst, 193, 420); if (fd < 0) return 1;
    wln(fd, tok); sys_close(fd); return 0;
}

long do_make_answers_v1(char *dst)
{
    long fd; fd = sys_open(dst, 193, 420); if (fd < 0) return 1;
    wln(fd, "a01_capture_whole_slot9_experience");
    wln(fd, "a02_ingested_ten_ordered_calls");
    wln(fd, "a03_batch_sealed_and_verified");
    wln(fd, "a04_outcome_matched_intent");
    wln(fd, "a05_ordered_capture_and_resume");
    wln(fd, "a06_none_in_valid_path");
    wln(fd, "a07_zero_byte_drift_confirmed");
    wln(fd, "a08_nothing_omitted_from_bundle");
    wln(fd, "a09_preserve_separate_seal_consume");
    wln(fd, "a10_immutable_lt_and_whole_recall");
    wln(fd, "a11_awaiting_independent_replay");
    wln(fd, "slot9 whole_bundle cue_v1_set immediate_lt");
    wln(fd, "/store/capsule_00000001.cml.xml");
    sys_close(fd); return 0;
}

long do_make_answers_v3_xml(char *dst)
{
    long fd; fd = sys_open(dst, 193, 420); if (fd < 0) return 1;
    wln(fd, "v3_q01_check_xml_escape_a&b_<c>_\"d\"");
    wln(fd, "v3_q02_captured_third_established_version");
    wln(fd, "v3_q03_sealed_ref_version_inside_q13");
    wln(fd, "v3_q04_yes_independent_recall_without_ans_file");
    wln(fd, "v3_q05_fixed_ram_pool_compaction_and_reuse");
    wln(fd, "v3_q06_zero_hardcoded_version_limits");
    wln(fd, "v3_q07_resident_lesson_and_pending_protected");
    wln(fd, "v3_q08_no_gaps_in_ordered_record");
    wln(fd, "v3_q09_preflight_all_lines_before_write");
    wln(fd, "v3_q10_immutable_ltm_and_whole_recall");
    wln(fd, "v3_q11_ready_for_sol_wo03_replay");
    wln(fd, "slot9 cue_v3_xml third_anchor");
    wln(fd, "/store/capsule_00000002.cml.xml");
    sys_close(fd); return 0;
}

long do_make_answers_overlen(char *dst)
{
    long fd; long i;
    fd = sys_open(dst, 193, 420); if (fd < 0) return 1;
    i = 0; while (i < 520) { write_all(fd, "A", 1); i = i + 1; }
    write_all(fd, "\n", 1);
    i = 2; while (i <= 12) { wln(fd, "valid_line"); i = i + 1; }
    wln(fd, "/store/capsule_00000001.cml.xml");
    sys_close(fd); return 0;
}

long do_make_resident_lesson(char *dst)
{
    long fd; fd = sys_open(dst, 193, 420); if (fd < 0) return 1;
    wln(fd, "<item name=\"resident_lesson\">");
    wln(fd, "<item name=\"id\" value=\"lesson_01_addition\"/>");
    wln(fd, "<item name=\"rule\" value=\"non_decaying_resident_ram\"/>");
    wln(fd, "</item>");
    sys_close(fd); return 0;
}

long do_make_neg_missing(char *src, char *dst)
{
    long len; long p1; long p2; long fd;
    len = read_file(src, fbuf, FILE_CAP); if (len <= 0) return 1;
    p1 = 0; while (p1 < len && !match_at(fbuf, len, p1, "<item name=\"q07\">\n")) p1 = p1 + 1;
    if (p1 >= len) return 1;
    p2 = p1; while (p2 < len && !match_at(fbuf, len, p2, "</item>\n")) p2 = p2 + 1;
    if (p2 >= len) return 1;
    p2 = p2 + 8;
    fd = sys_open(dst, 193, 420); if (fd < 0) return 1;
    write_all(fd, fbuf, p1); write_all(fd, fbuf + p2, len - p2); sys_close(fd); return 0;
}

long do_make_neg_added(char *src, char *dst)
{
    long len; long p; long fd;
    len = read_file(src, fbuf, FILE_CAP); if (len <= 0) return 1;
    p = 0; while (p < len && !match_at(fbuf, len, p, "<item name=\"q07\">\n")) p = p + 1;
    if (p >= len) return 1;
    fd = sys_open(dst, 193, 420); if (fd < 0) return 1;
    write_all(fd, fbuf, p);
    wln(fd, "<item name=\"extra_injected\" value=\"unverified\"/>");
    write_all(fd, fbuf + p, len - p); sys_close(fd); return 0;
}

long do_make_neg_dup(char *src, char *dst)
{
    long len; long p1; long p2; long fd;
    len = read_file(src, fbuf, FILE_CAP); if (len <= 0) return 1;
    p1 = 0; while (p1 < len && !match_at(fbuf, len, p1, "<item name=\"q07\">\n")) p1 = p1 + 1;
    if (p1 >= len) return 1;
    p2 = p1; while (p2 < len && !match_at(fbuf, len, p2, "</item>\n")) p2 = p2 + 1;
    if (p2 >= len) return 1;
    p2 = p2 + 8;
    fd = sys_open(dst, 193, 420); if (fd < 0) return 1;
    write_all(fd, fbuf, p2); write_all(fd, fbuf + p1, p2 - p1);
    write_all(fd, fbuf + p2, len - p2); sys_close(fd); return 0;
}

long do_make_neg_reordered(char *src, char *dst)
{
    long len; long p1; long e1; long p2; long e2; long fd;
    len = read_file(src, fbuf, FILE_CAP); if (len <= 0) return 1;
    p1 = 0; while (p1 < len && !match_at(fbuf, len, p1, "<item name=\"e1\"")) p1 = p1 + 1;
    if (p1 >= len) return 1;
    e1 = p1; while (e1 < len && fbuf[e1] != 10) e1 = e1 + 1; if (e1 < len) e1 = e1 + 1;
    p2 = e1; e2 = p2; while (e2 < len && fbuf[e2] != 10) e2 = e2 + 1; if (e2 < len) e2 = e2 + 1;
    fd = sys_open(dst, 193, 420); if (fd < 0) return 1;
    write_all(fd, fbuf, p1); write_all(fd, fbuf + p2, e2 - p2);
    write_all(fd, fbuf + p1, e1 - p1); write_all(fd, fbuf + e2, len - e2);
    sys_close(fd); return 0;
}

long do_make_neg_changed_byte(char *src, char *dst)
{
    long len; long p; long fd;
    len = read_file(src, fbuf, FILE_CAP); if (len <= 0) return 1;
    p = 0; while (p < len && !match_at(fbuf, len, p, "heard 15 bytes")) p = p + 1;
    if (p >= len) return 1;
    fbuf[p] = 88;
    fd = sys_open(dst, 193, 420); if (fd < 0) return 1;
    write_all(fd, fbuf, len); sys_close(fd); return 0;
}

long do_make_neg_bad_answer(char *src, char *dst)
{
    long len; long p; long fd;
    len = read_file(src, fbuf, FILE_CAP); if (len <= 0) return 1;
    p = 0; while (p < len && !match_at(fbuf, len, p, "<item name=\"answer\" value=\"")) p = p + 1;
    if (p >= len) return 1;
    fbuf[p + 27] = 88;
    fd = sys_open(dst, 193, 420); if (fd < 0) return 1;
    write_all(fd, fbuf, len); sys_close(fd); return 0;
}

long do_make_neg_cap_plus1(char *dst)
{
    long fd; long i; long j; char ln[65];
    fd = sys_open(dst, 193, 420); if (fd < 0) return 1;
    j = 0; while (j < 63) { ln[j] = 65; j = j + 1; } ln[63] = 10;
    i = 0; while (i < 256) { if (!write_all(fd, ln, 64)) { sys_close(fd); return 1; } i = i + 1; }
    if (!write_all(fd, "Z", 1)) { sys_close(fd); return 1; }
    sys_close(fd); return 0;
}

long do_make_partial_consume(char *dst)
{
    long fd; fd = sys_open(dst, 193, 420); if (fd < 0) return 1;
    write_all(fd, "CONSUMED batch=P1", 17); sys_close(fd); return 0;
}


long do_make_ans300(char *dst)
{
    long fd; long i;
    fd = sys_open(dst, 193, 420); if (fd < 0) return 1;
    i = 1; while (i <= 11) { wln(fd, "valid_ans"); i = i + 1; }
    i = 0; while (i < 300) { write_all(fd, "Q", 1); i = i + 1; } write_all(fd, "\n", 1);
    wln(fd, "/store/capsule_00000001.cml.xml"); sys_close(fd); return 0;
}


/* 511-char Q12 cue containing &, <, >, " (tests max valid 511-char escaped cue compaction). */
long do_make_ans511_escaped(char *dst)
{
    long fd; long i;
    fd = sys_open(dst, 193, 420); if (fd < 0) return 1;
    i = 1; while (i <= 11) { wln(fd, "valid_ans"); i = i + 1; }
    write_all(fd, "A&B<C>\"D\"", 9);
    i = 9; while (i < 511) { write_all(fd, "Q", 1); i = i + 1; }
    write_all(fd, "\n", 1);
    wln(fd, "/store/capsule_00000001.cml.xml"); sys_close(fd); return 0;
}

/* Corrupts stm_pool_desc.txt with wrong img_sha so mixed-generation/corrupt checkpoint is refused. */
long do_make_corrupt_desc(char *src, char *dst)
{
    long len; long p; long fd;
    len = read_file(src, fbuf, FILE_CAP); if (len <= 0) return 1;
    p = 0; while (p < len && !match_at(fbuf, len, p, "img_sha=")) p = p + 1;
    if (p >= len) return 1;
    if (fbuf[p + 8] == 48) fbuf[p + 8] = 49; else fbuf[p + 8] = 48;
    fd = sys_open(dst, 577, 420); if (fd < 0) return 1;
    write_all(fd, fbuf, len); sys_close(fd); return 0;
}


long do_make_overcap_evlog(char *dst)
{
    long fd; long i; char ln[65];
    fd = sys_open(dst, 577, 420); if (fd < 0) return 1;
    i = 0; while (i < 63) { ln[i] = 88; i = i + 1; } ln[63] = 10;
    i = 0; while (i < 1025) { if (!write_all(fd, ln, 64)) { sys_close(fd); return 1; } i = i + 1; }
    sys_close(fd); return 0;
}
long do_flip_first_byte(char *src, char *dst)
{
    long len; long fd;
    len = read_file(src, fbuf, FILE_CAP); if (len <= 0) return 1;
    if (fbuf[0] == 65) fbuf[0] = 66; else fbuf[0] = 65;
    fd = sys_open(dst, 577, 420); if (fd < 0) return 1;
    write_all(fd, fbuf, len); sys_close(fd); return 0;
}

void to_hex64(char *raw, char *out)
{
    char *hx; long i; long b; hx = "0123456789abcdef"; i = 0;
    while (i < 32) { b = raw[i]; if (b < 0) b = b + 256; out[i * 2] = hx[(b / 16) % 16]; out[i * 2 + 1] = hx[b % 16]; i = i + 1; }
    out[64] = 0;
}

long do_make_malformed_evlog(char *dst)
{
    long fd; fd = sys_open(dst, 577, 420); if (fd < 0) return 1;
    if (!write_all(fd, "P1\nBAD LINE", 11)) { sys_close(fd); return 1; }
    sys_close(fd); return 0;
}

long do_make_forged_compact_pair(char *desc_path, char *img_path)
{
    long ilen; long dlen; long p; long dp; long i; long fd;
    ilen = read_file(img_path, fbuf, FILE_CAP); if (ilen <= 0) return 1;
    p = 0; while (p < ilen && !match_at(fbuf, ilen, p, "LTM_PTR cap=")) p = p + 1;
    if (p >= ilen) return 1;
    while (p < ilen && !match_at(fbuf, ilen, p, " cues=")) p = p + 1;
    if (p + 7 >= ilen) return 1;
    if (fbuf[p + 6] == 90) fbuf[p + 6] = 89; else fbuf[p + 6] = 90;
    kct_sha256(fbuf, ilen, sha_raw); to_hex64(sha_raw, sha_hex);

    dlen = read_file(desc_path, dbuf, FILE_CAP); if (dlen <= 0) return 1;
    dp = 0; while (dp < dlen && !match_at(dbuf, dlen, dp, "img_sha=\"")) dp = dp + 1;
    if (dp + 73 > dlen) return 1;
    i = 0; while (i < 64) { dbuf[dp + 9 + i] = sha_hex[i]; i = i + 1; }

    fd = sys_open(img_path, 577, 420); if (fd < 0) return 1;
    if (!write_all(fd, fbuf, ilen)) { sys_close(fd); return 1; }
    sys_close(fd);
    fd = sys_open(desc_path, 577, 420); if (fd < 0) return 1;
    if (!write_all(fd, dbuf, dlen)) { sys_close(fd); return 1; }
    sys_close(fd);
    return 0;
}

long parse_num_p(char *s)
{
    long v; long i; v = 0; i = 0;
    while (s[i] >= 48 && s[i] <= 57) { v = v * 10 + (s[i] - 48); i = i + 1; }
    return v;
}

long do_flip_byte_at(char *path, char *off_s)
{
    long len; long off; long fd;
    len = read_file(path, fbuf, FILE_CAP); if (len <= 0) return 1;
    off = parse_num_p(off_s);
    if (off < 0 || off >= len) return 1;
    if (fbuf[off] == 65) fbuf[off] = 66; else fbuf[off] = 65;
    fd = sys_open(path, 577, 420); if (fd < 0) return 1;
    if (!write_all(fd, fbuf, len)) { sys_close(fd); return 1; }
    sys_close(fd); return 0;
}

long get_arg(long idx, char *buf, long cap) { struct kct_obj o; o.base = buf; o.cap = cap; return kct_arg(idx, &o); }

long main(void)
{
    long ac; ac = kct_argc(); if (ac < 3) return 2;
    get_arg(1, cmd_s, 32); get_arg(2, arg1_s, PATH_CAP);
    if (streq(cmd_s, "make_next8") && ac == 3) return do_make_next8(arg1_s);
    if (streq(cmd_s, "make_answers_v1") && ac == 3) return do_make_answers_v1(arg1_s);
    if (streq(cmd_s, "make_answers_v3_xml") && ac == 3) return do_make_answers_v3_xml(arg1_s);
    if (streq(cmd_s, "make_answers_overlen") && ac == 3) return do_make_answers_overlen(arg1_s);
    if (streq(cmd_s, "make_resident_lesson") && ac == 3) return do_make_resident_lesson(arg1_s);
    if (streq(cmd_s, "make_ans300") && ac == 3) return do_make_ans300(arg1_s);
    if (streq(cmd_s, "make_ans511_escaped") && ac == 3) return do_make_ans511_escaped(arg1_s);
    if (streq(cmd_s, "make_overcap_evlog") && ac == 3) return do_make_overcap_evlog(arg1_s);
    if (streq(cmd_s, "make_malformed_evlog") && ac == 3) return do_make_malformed_evlog(arg1_s);
    if (streq(cmd_s, "make_neg_cap_plus1") && ac == 3) return do_make_neg_cap_plus1(arg1_s);
    if (streq(cmd_s, "make_partial_consume") && ac == 3) return do_make_partial_consume(arg1_s);
    if (ac != 4) return 2;
    get_arg(3, arg2_s, PATH_CAP);
    if (streq(cmd_s, "make_trailing")) return do_make_trailing(arg1_s, arg2_s);
    if (streq(cmd_s, "make_cue")) return do_make_cue(arg1_s, arg2_s);
    if (streq(cmd_s, "make_neg_missing")) return do_make_neg_missing(arg1_s, arg2_s);
    if (streq(cmd_s, "make_neg_added")) return do_make_neg_added(arg1_s, arg2_s);
    if (streq(cmd_s, "make_neg_dup")) return do_make_neg_dup(arg1_s, arg2_s);
    if (streq(cmd_s, "make_neg_reordered")) return do_make_neg_reordered(arg1_s, arg2_s);
    if (streq(cmd_s, "make_neg_changed_byte")) return do_make_neg_changed_byte(arg1_s, arg2_s);
    if (streq(cmd_s, "make_neg_bad_answer")) return do_make_neg_bad_answer(arg1_s, arg2_s);
    if (streq(cmd_s, "make_corrupt_desc")) return do_make_corrupt_desc(arg1_s, arg2_s);
    if (streq(cmd_s, "flip_first_byte")) return do_flip_first_byte(arg1_s, arg2_s);
    if (streq(cmd_s, "make_forged_compact_pair")) return do_make_forged_compact_pair(arg1_s, arg2_s);
    if (streq(cmd_s, "flip_byte_at")) return do_flip_byte_at(arg1_s, arg2_s);
    return 2;
}
