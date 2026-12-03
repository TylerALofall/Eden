/* kct_w03a_drive.c - proof driver for Wave 2 job 03A. One case per process: kct_w03a_drive <case> [arg]
 * Cases: clock <epoch> | clockovf | join | wrongwin | mismatch | held | missing | badbyte | consumed
 *        | full | order2 | p48k | inventory <list>
 * Reads the fixtures pic_2x1.ppm, wav128.wav, wav48k.wav from the working folder (kct_w03a_gen).
 * Every line is printed from stored data: the clock's globals, the Q core's storage, the consumer copy.
 */
struct kct_obj { char *base; long cap; };
#include "kct_argc.c"
#include "kct_arg.c"
#include "kct_shakti_queue_core.c"
#include "kct_w03a_clock.c"
#include "kct_w03a_binary.c"
#include "kct_w03a_eyes.c"
#include "kct_w03a_ears.c"
#include "kct_w03a_converge.c"
#include "kct_w03a_join.c"

char g_case[64];
char g_argv2[4096];
char g_list[65536];
char g_path[4096];

long put_cs(char *s)
{
    unsigned long n;
    n = 0;
    while (s[n] != 0) {
        n = n + 1;
    }
    sys_write(1, s, n);
    return 0;
}

long put_cs_at(char *buf, unsigned long off)
{
    unsigned long n;
    n = 0;
    while (buf[off + n] != 0) {
        n = n + 1;
    }
    sys_write(1, buf + off, n);
    return 0;
}

long put_hex16(unsigned long v)
{
    char out[16];
    unsigned long i;
    unsigned long d;
    unsigned long sh;
    i = 0;
    while (i < 16) {
        sh = (15 - i) * 4;
        d = (v >> sh) & 15;
        if (d < 10) {
            out[i] = 48 + d;
        } else {
            out[i] = 87 + d;
        }
        i = i + 1;
    }
    sys_write(1, out, 16);
    return 0;
}

long kv(char *name, unsigned long v)
{
    put_char(32);
    put_cs(name);
    put_char(61);
    put_ulong_dec(v);
    return 0;
}

long ks(char *name, char *s)
{
    put_char(32);
    put_cs(name);
    put_char(61);
    put_cs(s);
    return 0;
}

long kh(char *name, unsigned long v)
{
    put_char(32);
    put_cs(name);
    put_char(61);
    put_hex16(v);
    return 0;
}

long nl()
{
    put_char(10);
    return 0;
}

long bytes_list(char *name, char *buf, unsigned long n)
{
    unsigned long i;
    unsigned long b;
    put_char(32);
    put_cs(name);
    put_char(61);
    i = 0;
    while (i < n) {
        if (i != 0) {
            put_char(32);
        }
        b = buf[i];
        put_ulong_dec(b);
        i = i + 1;
    }
    return 0;
}

int streq(char *a, char *b)
{
    unsigned long i;
    i = 0;
    while (a[i] == b[i]) {
        if (a[i] == 0) {
            return 1;
        }
        i = i + 1;
    }
    return 0;
}

unsigned long parse_ul(char *s)
{
    unsigned long v;
    unsigned long i;
    unsigned long c;
    v = 0;
    i = 0;
    c = s[0];
    while (c != 0) {
        v = (v * 10) + (c - 48);
        i = i + 1;
        c = s[i];
    }
    return v;
}

/* the clock as its checked accessors report it; ticked < 2 prints tick=<ticked> */
long print_clk(char *tag, long ticked)
{
    unsigned long p_box[2];
    unsigned long f_box[2];
    int ps;
    int fs;
    p_box[0] = 999;
    f_box[0] = 999;
    ps = shakti_clock_pos64(p_box);
    fs = shakti_clock_frame(f_box);
    put_cs(tag);
    if (ticked < 2) {
        kv("tick", ticked);
    }
    kv("beat", shakti_clock_beat);
    kv("slot", shakti_clock_slot);
    if (ps == 0) {
        kv("pos", p_box[0]);
    } else {
        ks("pos", "overflow");
        kv("box", p_box[0]);
    }
    if (fs == 0) {
        kv("frame", f_box[0]);
    } else {
        if (fs == 1) {
            ks("frame", "none");
        } else {
            ks("frame", "overflow");
        }
    }
    nl();
    return 0;
}

unsigned long now_pos()
{
    unsigned long b[2];
    j_now(b);
    return b[0];
}

long tick_to(unsigned long pos)
{
    while (now_pos() < pos) {
        shakti_clock_tick();
    }
    return 0;
}

/* release through C1: mode 0 = shakti_converge_group(grp), mode 1 = shakti_converge_next */
int print_release(char *tag, long mode, unsigned long grp)
{
    unsigned long g_box[2];
    unsigned long o_box[2];
    unsigned long m_box[2];
    unsigned long p_box[2];
    int ok;
    g_box[0] = 999;
    o_box[0] = 999;
    m_box[0] = 999;
    p_box[0] = 999;
    if (mode == 0) {
        ok = shakti_converge_group(grp, o_box, m_box, p_box);
        g_box[0] = grp;
    } else {
        ok = shakti_converge_next(g_box, o_box, m_box, p_box);
    }
    put_cs(tag);
    kv("pos", now_pos());
    kv("release", ok);
    kv("group", g_box[0]);
    kv("order", o_box[0]);
    kv("mask", m_box[0]);
    kv("pos64", p_box[0]);
    kv("released", g_released_count);
    kv("refused", g_refused_count);
    nl();
    return ok;
}

long print_feed(unsigned long lane, unsigned long pos, char *src, int q)
{
    put_cs("F");
    kv("lane", lane);
    kv("pos", pos);
    kv("window", pos / 2);
    ks("src", src);
    kv("queue", q);
    kv("submitted", g_submitted);
    kv("rejected", g_rejected);
    if (q == 1) {
        kv("group", g_last_group);
        kv("order", g_grp_order[g_last_group]);
        kv("mask", g_grp_q_mask[g_last_group]);
    }
    nl();
    return 0;
}

long print_j(char *tag, int q)
{
    put_cs(tag);
    kv("lane", g_lane);
    kv("pos", g_pos64);
    kv("window", g_pos64 / 2);
    ks("src", g_source_id);
    ks("ctx", g_context);
    kv("w", g_width);
    kv("h", g_height);
    kv("ch", g_channels);
    kv("sb", g_sample_bytes);
    kv("rate", g_sample_rate);
    kv("samples", g_j_samples);
    kv("bytes", g_bytes);
    kv("ref_cap", g_ref_cap);
    kv("bin_cap", g_bin_cap);
    kv("reb_cap", g_reb_cap);
    kv("queue", q);
    kv("submitted", g_submitted);
    kv("rejected", g_rejected);
    if (q == 1) {
        kv("group", g_last_group);
        kv("order", g_grp_order[g_last_group]);
        kv("mask", g_grp_q_mask[g_last_group]);
    }
    nl();
    return 0;
}

long print_planes()
{
    bytes_list("planes", g_j_bin, g_j_planes_len);
    if (g_j_rebuilt_same == 1) {
        ks("rebuilt", "SAME");
    } else {
        ks("rebuilt", "DIFF");
    }
    kh("hash", g_j_hash);
    return 0;
}

long print_slice(char *tag)
{
    put_cs(tag);
    kv("slice", g_j_slice_ok);
    kv("bytes", g_j_ref_bytes);
    kv("recorded", g_j_recorded);
    bytes_list("pcm", g_j_ref, g_j_ref_bytes);
    print_planes();
    nl();
    return 0;
}

long print_wav()
{
    put_cs("WAV");
    kv("read", g_j_wav_len);
    kv("ears", g_j_ears_ok);
    kv("rate", g_wave_rate);
    kv("ch", g_wave_channels);
    kv("frames", g_wave_frames);
    kv("bytes", g_wave_bytes);
    kv("pcm_at", g_wave_pcm_at);
    nl();
    return 0;
}

long print_group_snap(char *tag, unsigned long grp)
{
    put_cs(tag);
    kv("group", grp);
    kv("in_use", g_grp_in_use[grp]);
    kv("order", g_grp_order[grp]);
    kv("req_mask", g_grp_req_mask[grp]);
    kv("retention", g_grp_retention[grp]);
    kv("taken", g_grp_taken[grp]);
    kv("held", g_grp_held[grp]);
    kv("queued_mask", g_grp_q_mask[grp]);
    nl();
    return 0;
}

long print_slot_snap(char *tag, unsigned long slot)
{
    put_cs(tag);
    kv("slot", slot);
    kv("lane", g_part_lane[slot]);
    put_cs(" src=");
    put_cs_at(g_part_src, slot * 64);
    put_cs(" ctx=");
    put_cs_at(g_part_ctx, slot * 256);
    kv("fmt", g_part_format[slot]);
    kv("pos64", g_part_pos64[slot]);
    kv("bytes", g_part_bytes[slot]);
    kv("w", g_part_width[slot]);
    kv("h", g_part_height[slot]);
    kv("ch", g_part_channels[slot]);
    kv("sb", g_part_sample_bytes[slot]);
    kv("rate", g_part_sample_rate[slot]);
    kh("hash", g_part_hash[slot]);
    bytes_list("payload", g_part_payload + (slot * 1024), g_part_bytes[slot]);
    nl();
    return 0;
}

long print_snap(char *tag)
{
    print_group_snap(tag, 0);
    print_slot_snap(tag, 0);
    print_slot_snap(tag, 1);
    return 0;
}

long print_groups(char *tag)
{
    unsigned long g;
    unsigned long w_box[2];
    unsigned long c_box[2];
    unsigned long m_box[2];
    unsigned long now;
    now = now_pos();
    g = 0;
    while (g < 4) {
        if (g_grp_in_use[g] == 1) {
            j_group_status(g, now, w_box, c_box, m_box);
            put_cs(tag);
            kv("pos", now);
            kv("group", g);
            kv("window", w_box[0]);
            kv("req", g_grp_req_mask[g]);
            kv("recv", g_grp_q_mask[g]);
            kv("missing", m_box[0]);
            kv("closed", c_box[0]);
            nl();
        }
        g = g + 1;
    }
    return 0;
}

long print_moment()
{
    unsigned long lane;
    put_cs("MOMENT");
    kv("beat", g_m_beat);
    kv("slot", g_m_slot);
    kv("window", g_m_window);
    kv("group", g_m_group);
    kv("order", g_m_order);
    kv("req", g_m_req);
    kv("recv", g_m_recv);
    ks("src", g_m_src);
    ks("ctx", g_m_ctx);
    kv("missing", g_m_missing);
    kv("late", g_m_late);
    kv("lanes", g_m_lanes);
    nl();
    lane = 0;
    while (lane < 3) {
        if (g_m_has[lane] == 1) {
            put_cs("ML");
            kv("lane", lane);
            kv("fmt", g_m_fmt[lane]);
            kv("pos64", g_m_pos64[lane]);
            kv("bytes", g_m_bytes[lane]);
            kv("w", g_m_w[lane]);
            kv("h", g_m_h[lane]);
            kv("ch", g_m_ch[lane]);
            kv("sb", g_m_sb[lane]);
            kv("rate", g_m_rate[lane]);
            kh("hash", g_m_hash[lane]);
            kv("verified", g_m_ok[lane]);
            bytes_list("payload", g_m_payload + (lane * 1024), g_m_bytes[lane]);
            nl();
        }
        lane = lane + 1;
    }
    return 0;
}

long start()
{
    shakti_clock_reset();
    init_state();
    return 0;
}

/* lanes 0 and 1 of source cam_mic in window 2 (pos 4); print = 1 prints the SETUP line */
long setup_two(long print)
{
    start();
    tick_to(4);
    j_load_wave("wav128.wav");
    j_feed_picture("pic_2x1.ppm", "cam_mic", "desk", 7, 1);
    j_feed_audio(1, "cam_mic", "desk", 7, 1, 4);
    if (print == 1) {
        put_cs("SETUP");
        kv("pos", now_pos());
        kv("group", 0);
        kv("mask", g_grp_q_mask[0]);
        kv("submitted", g_submitted);
        kv("rejected", g_rejected);
        nl();
    }
    return 0;
}

long setup_three()
{
    setup_two(0);
    tick_to(5);
    j_feed_audio(2, "cam_mic", "desk", 7, 1, 5);
    put_cs("SETUP");
    kv("pos", now_pos());
    kv("group", 0);
    kv("mask", g_grp_q_mask[0]);
    kv("submitted", g_submitted);
    kv("rejected", g_rejected);
    nl();
    return 0;
}

int case_clock(unsigned long epoch)
{
    long t;
    shakti_clock_reset();
    shakti_clock_stamp(epoch);
    print_clk("T0", 2);
    t = shakti_clock_tick();
    print_clk("T1", t);
    t = shakti_clock_tick();
    print_clk("T2", t);
    t = shakti_clock_tick();
    print_clk("T3", t);
    t = shakti_clock_tick();
    print_clk("T4", t);
    put_cs("EPOCH_STORED=");
    if (shakti_clock_epoch == epoch) {
        put_char(49);
    } else {
        put_char(48);
    }
    nl();
    return 0;
}

int case_clockovf()
{
    unsigned long zero;
    unsigned long one;
    unsigned long u64_max;
    long t;
    int r;
    zero = 0;
    one = 1;
    u64_max = zero - one;
    start();
    shakti_clock_beat = u64_max / 64;
    shakti_clock_slot = 62;
    print_clk("O0", 2);
    t = shakti_clock_tick();
    print_clk("O1", t);
    t = shakti_clock_tick();
    print_clk("O2", t);
    r = j_feed_picture("pic_2x1.ppm", "cam_mic", "desk", 1, 1);
    put_cs("O3");
    if (r == 2) {
        ks("feed", "refused");
    } else {
        kv("feed", r);
    }
    kv("submitted", g_submitted);
    kv("rejected", g_rejected);
    nl();
    t = shakti_clock_tick();
    print_clk("O4", t);
    return 0;
}

int case_join()
{
    int q;
    unsigned long i;
    long t;
    start();
    tick_to(4);
    print_clk("C4", 2);
    q = j_feed_picture("pic_2x1.ppm", "cam_mic", "desk", 7, 1);
    put_cs("PIC");
    kv("read", g_j_file_len);
    kv("eyes", g_j_eyes_ok);
    kv("w", shakti_eyes_width);
    kv("h", shakti_eyes_height);
    kv("ch", 3);
    kv("bytes", shakti_eyes_bytes);
    bytes_list("rgb", g_j_ref, shakti_eyes_bytes);
    nl();
    put_cs("PIC");
    print_planes();
    nl();
    print_j("J1", q);
    j_load_wave("wav128.wav");
    print_wav();
    q = j_feed_audio(1, "cam_mic", "desk", 7, 1, 4);
    print_slice("S4");
    print_j("J2", q);

    copy_cstr(g_source_id, "clobbered_src");
    copy_cstr(g_context, "clobbered_ctx");
    i = 0;
    while (i < 1024) {
        g_payload[i] = 170;
        i = i + 1;
    }
    i = 0;
    while (i < 65536) {
        g_j_ref[i] = 170;
        g_j_bin[i] = 170;
        g_j_reb[i] = 170;
        i = i + 1;
    }
    g_has_input = 0;
    g_has_ref = 0;
    g_has_bin = 0;
    g_has_reb = 0;
    g_ref_cap = 0;
    g_bin_cap = 0;
    g_reb_cap = 0;
    g_expected_hash = 0;
    put_cs("CLOBBER");
    ks("src", g_source_id);
    ks("ctx", g_context);
    kv("payload0", g_payload[0]);
    kv("rgb0", g_j_ref[0]);
    kv("planes0", g_j_bin[0]);
    kv("reb0", g_j_reb[0]);
    kv("input", g_has_input);
    kv("ref", g_has_ref);
    kv("bin", g_has_bin);
    kv("reb", g_has_reb);
    kv("caps", g_ref_cap + g_bin_cap + g_reb_cap);
    nl();
    print_snap("SNAP_REUSE");

    j_slice(4);
    j_planes();
    j_stage(1, "cam_mic", "desk", 7, 1, 4);
    put_cs("J3_VALIDATE");
    kv("valid", frame_valid());
    nl();
    q = shakti_media_queue();
    put_cs("J3_ENQUEUE");
    kv("queue", q);
    kv("submitted", g_submitted);
    kv("rejected", g_rejected);
    nl();
    print_snap("SNAP_DUP");

    print_release("R1", 0, 0);
    print_groups("M1");
    t = shakti_clock_tick();
    print_clk("C5", t);
    q = j_feed_audio(2, "cam_mic", "desk", 7, 1, 5);
    print_slice("S5");
    print_j("J4", q);
    print_release("R2", 1, 0);
    j_consume(0);
    j_moment_save();
    print_moment();
    print_release("R3", 0, 0);
    j_drain(0);
    put_cs("D1");
    kv("group", 0);
    kv("in_use", g_grp_in_use[0]);
    nl();
    t = shakti_clock_tick();
    print_clk("C6", t);
    q = j_feed_picture("pic_2x1.ppm", "cam_mic", "desk", 7, 1);
    print_j("J5", q);
    put_cs("CONSUMER_COPY_AFTER_REUSE");
    nl();
    print_moment();
    put_cs("REUSE_SAME=");
    put_ulong_dec(j_moment_same());
    kv("stored_slot0_pos64", g_part_pos64[0]);
    nl();
    return 0;
}

int case_wrongwin()
{
    int q;
    setup_two(1);
    tick_to(7);
    print_clk("C7", 2);
    q = j_feed_audio(2, "cam_mic", "desk", 7, 1, 7);
    print_feed(2, 7, "cam_mic", q);
    print_groups("M");
    print_release("R", 1, 0);
    return 0;
}

int case_mismatch()
{
    int q;
    setup_two(1);
    tick_to(5);
    print_clk("C5", 2);
    q = j_feed_audio(2, "cam_two", "desk", 7, 1, 5);
    print_feed(2, 5, "cam_two", q);
    print_groups("M");
    print_release("R", 1, 0);
    tick_to(6);
    print_clk("C6", 2);
    print_groups("M");
    print_release("R", 1, 0);
    return 0;
}

int case_held()
{
    setup_three();
    g_grp_held[0] = 1;
    put_cs("HOLD");
    kv("group", 0);
    kv("held", g_grp_held[0]);
    nl();
    print_release("R", 0, 0);
    g_grp_held[0] = 0;
    put_cs("HOLD");
    kv("group", 0);
    kv("held", g_grp_held[0]);
    nl();
    print_release("R", 0, 0);
    return 0;
}

int case_missing()
{
    unsigned long p;
    int q;
    char tag[4];
    setup_two(1);
    p = 5;
    while (p < 10) {
        tick_to(p);
        tag[0] = 67;
        tag[1] = 48 + p;
        tag[2] = 0;
        print_clk(tag, 2);
        print_groups("M");
        print_release("R", 1, 0);
        p = p + 1;
    }
    put_cs("MREC");
    kv("group", 0);
    kv("window", g_miss_window[0]);
    kv("missing", g_miss_mask[0]);
    kv("at", g_miss_at[0]);
    kv("count", g_miss_count);
    nl();
    q = j_feed_audio(2, "cam_mic", "desk", 7, 1, 5);
    put_cs("LATE");
    kv("lane", g_late_lane[0]);
    kv("capture", g_late_capture[0]);
    kv("arrival", g_late_arrival[0]);
    kv("capture_window", g_late_capture[0] / 2);
    kv("arrival_window", g_late_arrival[0] / 2);
    kh("hash", g_late_hash[0]);
    if (q == 1) {
        kv("queued", 1);
    } else {
        kv("queued", 0);
    }
    kv("late_count", g_late_count);
    nl();
    print_groups("M");
    put_cs("Q");
    kv("submitted", g_submitted);
    kv("rejected", g_rejected);
    nl();
    return 0;
}

int case_badbyte()
{
    int q;
    setup_two(1);
    tick_to(5);
    print_clk("C5", 2);
    g_j_flip_on = 1;
    g_j_flip_at = 0;
    q = j_feed_audio(2, "cam_mic", "desk", 7, 1, 5);
    put_cs("BAD");
    kv("plane_byte", g_j_flip_at);
    kv("flip", 1);
    if (g_j_rebuilt_same == 1) {
        ks("rebuilt", "SAME");
    } else {
        ks("rebuilt", "DIFF");
    }
    kv("first_diff", g_j_first_diff);
    kv("has_reb", g_has_reb);
    kv("queue", q);
    kv("submitted", g_submitted);
    kv("rejected", g_rejected);
    kv("group", 0);
    kv("mask", g_grp_q_mask[0]);
    nl();
    print_release("R", 1, 0);
    return 0;
}

int case_consumed()
{
    int q;
    setup_three();
    print_release("R", 0, 0);
    j_consume(0);
    j_moment_save();
    put_cs("CONSUMED");
    kv("group", 0);
    kv("lanes", g_m_lanes);
    kv("verified", g_m_verified);
    nl();
    print_release("R", 0, 0);
    print_release("R", 1, 0);
    q = j_feed_audio(2, "cam_mic", "desk", 7, 1, 5);
    print_feed(2, 5, "cam_mic", q);
    put_cs("G");
    kv("group", 0);
    kv("in_use", g_grp_in_use[0]);
    kv("taken", g_grp_taken[0]);
    kv("order", g_grp_order[0]);
    kv("mask", g_grp_q_mask[0]);
    nl();
    put_cs("CONSUMER_SAME=");
    put_ulong_dec(j_moment_same());
    nl();
    return 0;
}

int case_full()
{
    int q;
    unsigned long s;
    char src[8];
    start();
    tick_to(4);
    src[0] = 99;
    src[1] = 97;
    src[2] = 109;
    src[4] = 0;
    s = 0;
    while (s < 5) {
        src[3] = 48 + s;
        q = j_feed_picture("pic_2x1.ppm", src, "desk", 1, 1);
        print_feed(0, 4, src, q);
        s = s + 1;
    }
    s = 0;
    while (s < 4) {
        print_release("R", 1, 0);
        j_drain(s);
        put_cs("D");
        kv("group", s);
        kv("in_use", g_grp_in_use[s]);
        nl();
        s = s + 1;
    }
    print_release("R", 1, 0);
    src[3] = 52;
    q = j_feed_picture("pic_2x1.ppm", src, "desk", 1, 1);
    print_feed(0, 4, src, q);
    return 0;
}

int case_order2()
{
    int q;
    start();
    tick_to(4);
    j_load_wave("wav128.wav");
    q = j_feed_picture("pic_2x1.ppm", "camA", "desk", 7, 1);
    print_feed(0, 4, "camA", q);
    q = j_feed_audio(1, "camA", "desk", 7, 1, 4);
    print_feed(1, 4, "camA", q);
    q = j_feed_picture("pic_2x1.ppm", "camB", "desk", 1, 1);
    print_feed(0, 4, "camB", q);
    print_release("R", 1, 0);
    tick_to(5);
    print_clk("C5", 2);
    q = j_feed_audio(2, "camA", "desk", 7, 1, 5);
    print_feed(2, 5, "camA", q);
    print_release("R", 1, 0);
    return 0;
}

int case_p48k()
{
    int q;
    start();
    j_load_wave("wav48k.wav");
    print_wav();
    j_slice(0);
    put_cs("S0");
    kv("slice", g_j_slice_ok);
    kv("bytes", g_j_ref_bytes);
    kv("recorded", g_j_recorded);
    nl();
    q = j_feed_audio(1, "mic48", "desk", 6, 1, 0);
    print_feed(1, 0, "mic48", q);
    return 0;
}

/* inventory: the real readers over a list of paths (one per line, LF ended) */
unsigned long g_iv_rate[8];
unsigned long g_iv_ch[8];
unsigned long g_iv_files[8];
unsigned long g_iv_max[8];
unsigned long g_iv_kinds;
char g_iv_img_path[4096];
char g_iv_snd_path[4096];

int ends_with3(char *p, unsigned long n, unsigned long a, unsigned long b, unsigned long c)
{
    if (n < 4) {
        return 0;
    }
    if (p[n - 4] != 46) {
        return 0;
    }
    if (p[n - 3] != a) {
        return 0;
    }
    if (p[n - 2] != b) {
        return 0;
    }
    if (p[n - 1] != c) {
        return 0;
    }
    return 1;
}

int case_inventory()
{
    unsigned long len_box[2];
    unsigned long b_box[2];
    unsigned long r_box[2];
    unsigned long at;
    unsigned long k;
    unsigned long n;
    unsigned long i;
    unsigned long p;
    unsigned long smax;
    unsigned long img_files;
    unsigned long img_ok;
    unsigned long img_bad;
    unsigned long img_min;
    unsigned long img_max;
    unsigned long img_fit;
    unsigned long snd_files;
    unsigned long snd_ok;
    unsigned long snd_bad;
    unsigned long snd_max;
    unsigned long snd_fit;
    unsigned long kind;
    int found;

    if (j_read_into(g_argv2, g_list, 65536, len_box) == 0) {
        return 3;
    }
    img_files = 0;
    img_ok = 0;
    img_bad = 0;
    img_min = 0;
    img_max = 0;
    img_fit = 0;
    snd_files = 0;
    snd_ok = 0;
    snd_bad = 0;
    snd_max = 0;
    snd_fit = 0;
    g_iv_kinds = 0;
    at = 0;
    while (at < len_box[0]) {
        n = 0;
        while (g_list[at + n] != 10) {
            g_path[n] = g_list[at + n];
            n = n + 1;
        }
        g_path[n] = 0;
        at = at + n + 1;
        if (ends_with3(g_path, n, 112, 112, 109) == 1) {
            img_files = img_files + 1;
            if (j_load_picture(g_path) == 1) {
                img_ok = img_ok + 1;
                if (img_ok == 1) {
                    img_min = shakti_eyes_bytes;
                }
                if (shakti_eyes_bytes < img_min) {
                    img_min = shakti_eyes_bytes;
                }
                if (shakti_eyes_bytes > img_max) {
                    img_max = shakti_eyes_bytes;
                    copy_cstr(g_iv_img_path, g_path);
                }
                if (shakti_eyes_bytes < 1025) {
                    img_fit = img_fit + 1;
                }
            } else {
                img_bad = img_bad + 1;
            }
        }
        if (ends_with3(g_path, n, 119, 97, 118) == 1) {
            snd_files = snd_files + 1;
            if (j_load_wave(g_path) == 1) {
                snd_ok = snd_ok + 1;
                smax = 0;
                p = 0;
                while (p < 64) {
                    if (shakti_ears_slice(g_j_wav, p, 0, 0, b_box, r_box) == 1) {
                        if (b_box[0] > smax) {
                            smax = b_box[0];
                        }
                    }
                    p = p + 1;
                }
                if (smax > snd_max) {
                    snd_max = smax;
                    copy_cstr(g_iv_snd_path, g_path);
                }
                if (smax < 1025) {
                    snd_fit = snd_fit + 1;
                }
                found = 0;
                k = 0;
                while (k < g_iv_kinds) {
                    if (g_iv_rate[k] == g_wave_rate) {
                        if (g_iv_ch[k] == g_wave_channels) {
                            found = 1;
                            kind = k;
                        }
                    }
                    k = k + 1;
                }
                if (found == 0) {
                    if (g_iv_kinds < 8) {
                        kind = g_iv_kinds;
                        g_iv_rate[kind] = g_wave_rate;
                        g_iv_ch[kind] = g_wave_channels;
                        g_iv_files[kind] = 0;
                        g_iv_max[kind] = 0;
                        g_iv_kinds = g_iv_kinds + 1;
                        found = 1;
                    }
                }
                if (found == 1) {
                    g_iv_files[kind] = g_iv_files[kind] + 1;
                    if (smax > g_iv_max[kind]) {
                        g_iv_max[kind] = smax;
                    }
                }
            } else {
                snd_bad = snd_bad + 1;
            }
        }
    }
    put_cs("INV ppm");
    kv("files", img_files);
    kv("decoded", img_ok);
    kv("refused", img_bad);
    kv("min_bytes", img_min);
    kv("max_bytes", img_max);
    kv("fit_1024", img_fit);
    ks("max_path", g_iv_img_path);
    nl();
    put_cs("INV wav");
    kv("files", snd_files);
    kv("read", snd_ok);
    kv("refused", snd_bad);
    kv("max_slice_bytes", snd_max);
    kv("fit_1024", snd_fit);
    ks("max_path", g_iv_snd_path);
    nl();
    i = 0;
    while (i < g_iv_kinds) {
        put_cs("INV wav_kind");
        kv("rate", g_iv_rate[i]);
        kv("ch", g_iv_ch[i]);
        kv("files", g_iv_files[i]);
        kv("max_slice_bytes", g_iv_max[i]);
        nl();
        i = i + 1;
    }
    return 0;
}

int main()
{
    struct kct_obj o;
    long n;
    if (kct_argc() < 2) {
        return 2;
    }
    o.base = g_case;
    o.cap = 64;
    if (kct_arg(1, &o) <= 0) {
        return 2;
    }
    n = kct_argc();
    if (n > 2) {
        o.base = g_argv2;
        o.cap = 4096;
        if (kct_arg(2, &o) <= 0) {
            return 2;
        }
    }
    if (streq(g_case, "clock") == 1) {
        if (n < 3) {
            return 2;
        }
        return case_clock(parse_ul(g_argv2));
    }
    if (streq(g_case, "clockovf") == 1) {
        return case_clockovf();
    }
    if (streq(g_case, "join") == 1) {
        return case_join();
    }
    if (streq(g_case, "wrongwin") == 1) {
        return case_wrongwin();
    }
    if (streq(g_case, "mismatch") == 1) {
        return case_mismatch();
    }
    if (streq(g_case, "held") == 1) {
        return case_held();
    }
    if (streq(g_case, "missing") == 1) {
        return case_missing();
    }
    if (streq(g_case, "badbyte") == 1) {
        return case_badbyte();
    }
    if (streq(g_case, "consumed") == 1) {
        return case_consumed();
    }
    if (streq(g_case, "full") == 1) {
        return case_full();
    }
    if (streq(g_case, "order2") == 1) {
        return case_order2();
    }
    if (streq(g_case, "p48k") == 1) {
        return case_p48k();
    }
    if (streq(g_case, "inventory") == 1) {
        if (n < 3) {
            return 2;
        }
        return case_inventory();
    }
    return 2;
}
