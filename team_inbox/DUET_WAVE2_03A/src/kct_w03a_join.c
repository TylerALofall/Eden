/* kct_w03a_join.c - Wave 2 job 03A: one clock, actual readers, one queue, C1 release, consumer.
 * Integration layer only. It calls the S2 R2 clock, the SECTION-E eyes, ears and binary units,
 * the Q core and C1's release gate; it adds the time check (A7.2 late record), the missing
 * record, the consumer copy and the drain. Fixed arrays, whole numbers, no heap, no casts.
 * Return codes of the feed functions: 1 queued, 0 refused by the Q core, 2 no clock position,
 * 3 capture after now, 4 recorded late (not queued), 5 media refused by a reader or the codec.
 */

long sys_open(char *path, long flags, long mode);
long sys_read(long fd, char *buf, long n);
long sys_close(long fd);

char g_j_file[65536];
char g_j_wav[1048576];
char g_j_spill[16];
char g_j_ref[65536];
char g_j_bin[65536];
char g_j_reb[65536];

unsigned long g_j_file_len;
unsigned long g_j_wav_len;
int g_j_eyes_ok;
int g_j_ears_ok;
unsigned long g_j_ref_bytes;
unsigned long g_j_samples;
unsigned long g_j_recorded;
unsigned long g_j_slice_ok;
unsigned long g_j_planes_len;
int g_j_encode_ok;
int g_j_rebuild_ok;
int g_j_rebuilt_same;
unsigned long g_j_first_diff;
unsigned long g_j_hash;
int g_j_flip_on;
unsigned long g_j_flip_at;

unsigned long g_late_count;
unsigned long g_late_lane[16];
unsigned long g_late_capture[16];
unsigned long g_late_arrival[16];
unsigned long g_late_hash[16];

int g_miss_rec[4];
unsigned long g_miss_window[4];
unsigned long g_miss_mask[4];
unsigned long g_miss_at[4];
unsigned long g_miss_count;

unsigned long g_m_beat;
unsigned long g_m_slot;
unsigned long g_m_window;
unsigned long g_m_group;
unsigned long g_m_order;
unsigned long g_m_req;
unsigned long g_m_recv;
unsigned long g_m_missing;
unsigned long g_m_late;
unsigned long g_m_lanes;
unsigned long g_m_verified;
char g_m_src[64];
char g_m_ctx[256];
unsigned long g_m_fmt[3];
unsigned long g_m_pos64[3];
unsigned long g_m_bytes[3];
unsigned long g_m_w[3];
unsigned long g_m_h[3];
unsigned long g_m_ch[3];
unsigned long g_m_sb[3];
unsigned long g_m_rate[3];
unsigned long g_m_hash[3];
unsigned long g_m_ok[3];
int g_m_has[3];
char g_m_payload[3072];

unsigned long g_ms_num[64];
char g_ms_text[3392];

/* read a whole file into buf (capacity cap); returns 1 and sets out_len[0], 0 if unreadable or larger than cap */
int j_read_into(char *path, char *buf, unsigned long cap, unsigned long *out_len)
{
    long fd;
    long k;
    unsigned long total;
    unsigned long room;
    int go;

    fd = sys_open(path, 0, 0);
    if (fd < 0) {
        return 0;
    }
    total = 0;
    go = 1;
    while (go == 1) {
        room = cap - total;
        if (room == 0) {
            k = sys_read(fd, g_j_spill, 16);
            sys_close(fd);
            if (k == 0) {
                out_len[0] = total;
                return 1;
            }
            return 0;
        }
        k = sys_read(fd, buf + total, room);
        if (k < 0) {
            sys_close(fd);
            return 0;
        }
        if (k == 0) {
            go = 0;
        } else {
            total = total + k;
        }
    }
    sys_close(fd);
    out_len[0] = total;
    return 1;
}

/* current clock position through the checked accessor; 1 if out[0] holds it */
int j_now(unsigned long *out)
{
    out[0] = 999;
    if (shakti_clock_pos64(out) != 0) {
        return 0;
    }
    return 1;
}

/* picture: file -> eyes decoder -> g_j_ref */
int j_load_picture(char *path)
{
    unsigned long len_box[2];
    g_j_eyes_ok = 0;
    g_j_file_len = 0;
    if (j_read_into(path, g_j_file, 65536, len_box) == 0) {
        return 0;
    }
    g_j_file_len = len_box[0];
    g_j_eyes_ok = shakti_eyes_pnm(g_j_file, g_j_file_len, g_j_ref, 65536);
    if (g_j_eyes_ok == 0) {
        return 0;
    }
    g_j_ref_bytes = shakti_eyes_bytes;
    g_j_samples = shakti_eyes_width * shakti_eyes_height;
    return 1;
}

/* sound: file -> ears header reader; the file stays in g_j_wav for slicing */
int j_load_wave(char *path)
{
    unsigned long len_box[2];
    g_j_ears_ok = 0;
    g_j_wav_len = 0;
    g_wave_valid = 0;
    if (j_read_into(path, g_j_wav, 1048576, len_box) == 0) {
        return 0;
    }
    g_j_wav_len = len_box[0];
    g_j_ears_ok = shakti_ears_wave(g_j_wav, g_j_wav_len);
    g_wave_valid = g_j_ears_ok;
    return g_j_ears_ok;
}

/* one 1/64 s slice at position pos -> g_j_ref */
int j_slice(unsigned long pos)
{
    unsigned long b_box[2];
    unsigned long r_box[2];
    unsigned long two;
    two = 2;
    g_j_slice_ok = shakti_ears_slice(g_j_wav, pos, g_j_ref, 65536, b_box, r_box);
    if (g_j_slice_ok == 0) {
        return 0;
    }
    g_j_ref_bytes = b_box[0];
    g_j_recorded = r_box[0];
    g_j_samples = g_j_ref_bytes / (g_wave_channels * two);
    return 1;
}

/* bit planes, optional planted flip, rebuild, byte compare, hash of the rebuilt bytes */
int j_planes()
{
    unsigned long i;
    unsigned long n;
    unsigned long one;
    one = 1;
    n = g_j_ref_bytes;
    g_j_planes_len = shakti_binary_capacity(n);
    g_j_encode_ok = shakti_binary_encode(g_j_ref, n, g_j_bin, 65536);
    if (g_j_encode_ok == 0) {
        g_j_rebuild_ok = 0;
        g_j_rebuilt_same = 0;
        return 0;
    }
    if (g_j_flip_on == 1) {
        g_j_bin[g_j_flip_at] = g_j_bin[g_j_flip_at] ^ one;
    }
    g_j_rebuild_ok = shakti_binary_rebuild(g_j_bin, n, g_j_reb, 65536);
    g_j_rebuilt_same = 0;
    if (g_j_rebuild_ok == 0) {
        return 0;
    }
    g_j_rebuilt_same = 1;
    g_j_first_diff = n;
    i = 0;
    while (i < n) {
        if (g_j_reb[i] != g_j_ref[i]) {
            if (g_j_rebuilt_same == 1) {
                g_j_first_diff = i;
            }
            g_j_rebuilt_same = 0;
        }
        i = i + 1;
    }
    g_j_hash = shakti_media_hash(g_j_reb, n);
    return 1;
}

/* stage the decoded, rebuilt media into the Q core's staging frame */
long j_stage(unsigned long lane, char *src, char *ctx, unsigned long req, unsigned long ret, unsigned long capture)
{
    unsigned long i;
    unsigned long n;
    unsigned long c1024;
    c1024 = 1024;
    clear_frame();
    copy_cstr(g_source_id, src);
    copy_cstr(g_context, ctx);
    g_lane = lane;
    g_required_mask = req;
    g_retention = ret;
    g_pos64 = capture;
    if (lane == 0) {
        g_format = 1;
        g_width = shakti_eyes_width;
        g_height = shakti_eyes_height;
        g_channels = 3;
        g_sample_bytes = 1;
        g_sample_rate = 0;
    } else {
        g_format = 3;
        g_width = 0;
        g_height = 0;
        g_channels = g_wave_channels;
        g_sample_bytes = 2;
        g_sample_rate = g_wave_rate;
    }
    g_bytes = g_j_ref_bytes;
    g_has_input = 1;
    g_has_ref = 1;
    g_has_bin = g_j_encode_ok;
    g_has_reb = g_j_rebuilt_same;
    g_ref_cap = 65536;
    g_bin_cap = 65536;
    g_reb_cap = 65536;
    g_expected_hash = g_j_hash;
    n = g_j_ref_bytes;
    if (n > c1024) {
        n = c1024;
    }
    i = 0;
    while (i < n) {
        g_payload[i] = g_j_reb[i];
        i = i + 1;
    }
    return 0;
}

/* A7.2: a frame captured in an earlier window than the clock's is recorded late, never queued */
int j_record_late(unsigned long lane, unsigned long capture, unsigned long now)
{
    unsigned long c16;
    c16 = 16;
    if (g_late_count < c16) {
        g_late_lane[g_late_count] = lane;
        g_late_capture[g_late_count] = capture;
        g_late_arrival[g_late_count] = now;
        g_late_hash[g_late_count] = g_j_hash;
    }
    g_late_count = g_late_count + 1;
    return 4;
}

int j_feed_picture(char *path, char *src, char *ctx, unsigned long req, unsigned long ret)
{
    unsigned long now_box[2];
    if (j_now(now_box) == 0) {
        return 2;
    }
    if (j_load_picture(path) == 0) {
        return 5;
    }
    if (j_planes() == 0) {
        return 5;
    }
    j_stage(0, src, ctx, req, ret, now_box[0]);
    return shakti_media_queue();
}

int j_feed_audio(unsigned long lane, char *src, char *ctx, unsigned long req, unsigned long ret, unsigned long capture)
{
    unsigned long now_box[2];
    unsigned long two;
    two = 2;
    if (j_now(now_box) == 0) {
        return 2;
    }
    if (capture > now_box[0]) {
        return 3;
    }
    if (j_slice(capture) == 0) {
        return 5;
    }
    if (j_planes() == 0) {
        return 5;
    }
    if ((capture / two) < (now_box[0] / two)) {
        return j_record_late(lane, capture, now_box[0]);
    }
    j_stage(lane, src, ctx, req, ret, capture);
    return shakti_media_queue();
}

/* status of one group at the clock's position; records the first missing event (A7.2) */
int j_group_status(unsigned long grp, unsigned long now, unsigned long *out_win, unsigned long *out_closed, unsigned long *out_missing)
{
    unsigned long two;
    unsigned long seven;
    unsigned long win;
    unsigned long miss;
    two = 2;
    seven = 7;
    win = s3_group_window(grp);
    out_win[0] = win;
    out_closed[0] = 0;
    out_missing[0] = 0;
    if ((now / two) > win) {
        out_closed[0] = 1;
        miss = g_grp_req_mask[grp] & (seven ^ g_grp_q_mask[grp]);
        out_missing[0] = miss;
        if (miss != 0) {
            if (g_grp_taken[grp] == 0) {
                if (g_miss_rec[grp] == 0) {
                    g_miss_rec[grp] = 1;
                    g_miss_window[grp] = win;
                    g_miss_mask[grp] = miss;
                    g_miss_at[grp] = now;
                    g_miss_count = g_miss_count + 1;
                }
            }
        }
    }
    return 1;
}

/* consumer: copy a released group out of Q storage and recheck every stored byte and stamp */
unsigned long j_consume(unsigned long grp)
{
    unsigned long lane;
    unsigned long slot;
    unsigned long i;
    unsigned long n;
    unsigned long one;
    unsigned long two;
    unsigned long three;
    unsigned long c64;
    unsigned long c256;
    unsigned long c1024;
    unsigned long bit;
    unsigned long h;
    unsigned long now_box[2];

    one = 1;
    two = 2;
    three = 3;
    c64 = 64;
    c256 = 256;
    c1024 = 1024;
    g_m_verified = 0;
    if (g_grp_taken[grp] != 1) {
        return 0;
    }
    j_now(now_box);
    g_m_beat = shakti_clock_beat;
    g_m_slot = shakti_clock_slot;
    g_m_window = s3_group_window(grp);
    g_m_group = grp;
    g_m_order = g_grp_order[grp];
    g_m_req = g_grp_req_mask[grp];
    g_m_recv = g_grp_q_mask[grp];
    g_m_missing = g_m_req & (7 ^ g_m_recv);
    g_m_late = 0;
    i = 0;
    while (i < g_late_count) {
        if ((g_late_capture[i] / two) == g_m_window) {
            g_m_late = g_m_late + 1;
        }
        i = i + 1;
    }
    g_m_lanes = 0;
    lane = 0;
    while (lane < three) {
        slot = (grp * three) + lane;
        bit = one << lane;
        g_m_has[lane] = 0;
        g_m_ok[lane] = 0;
        if ((g_m_recv & bit) != 0) {
            g_m_has[lane] = 1;
            g_m_lanes = g_m_lanes + 1;
            if (g_m_lanes == 1) {
                i = 0;
                while (i < c64) {
                    g_m_src[i] = g_part_src[(slot * c64) + i];
                    i = i + 1;
                }
                i = 0;
                while (i < c256) {
                    g_m_ctx[i] = g_part_ctx[(slot * c256) + i];
                    i = i + 1;
                }
            }
            g_m_fmt[lane] = g_part_format[slot];
            g_m_pos64[lane] = g_part_pos64[slot];
            g_m_bytes[lane] = g_part_bytes[slot];
            g_m_w[lane] = g_part_width[slot];
            g_m_h[lane] = g_part_height[slot];
            g_m_ch[lane] = g_part_channels[slot];
            g_m_sb[lane] = g_part_sample_bytes[slot];
            g_m_rate[lane] = g_part_sample_rate[slot];
            g_m_hash[lane] = g_part_hash[slot];
            n = g_part_bytes[slot];
            i = 0;
            while (i < n) {
                g_m_payload[(lane * c1024) + i] = g_part_payload[(slot * c1024) + i];
                i = i + 1;
            }
            h = shakti_media_hash(g_m_payload + (lane * c1024), n);
            if (h == g_part_hash[slot]) {
                if ((g_part_pos64[slot] / two) == g_m_window) {
                    g_m_ok[lane] = 1;
                    g_m_verified = g_m_verified + 1;
                }
            }
        }
        lane = lane + 1;
    }
    return g_m_verified;
}

/* drain: a consumed group is cleared by the Q core's own routine */
int j_drain(unsigned long grp)
{
    if (g_grp_taken[grp] != 1) {
        return 0;
    }
    clear_one_group(grp);
    return 1;
}

/* keep a copy of the moment, then compare it later (producer reuse must not change it) */
long j_moment_pack()
{
    unsigned long i;
    unsigned long k;
    g_ms_num[0] = g_m_beat;
    g_ms_num[1] = g_m_slot;
    g_ms_num[2] = g_m_window;
    g_ms_num[3] = g_m_group;
    g_ms_num[4] = g_m_order;
    g_ms_num[5] = g_m_req;
    g_ms_num[6] = g_m_recv;
    g_ms_num[7] = g_m_missing;
    g_ms_num[8] = g_m_late;
    g_ms_num[9] = g_m_lanes;
    g_ms_num[10] = g_m_verified;
    k = 0;
    while (k < 3) {
        g_ms_num[11 + (k * 11)] = g_m_fmt[k];
        g_ms_num[12 + (k * 11)] = g_m_pos64[k];
        g_ms_num[13 + (k * 11)] = g_m_bytes[k];
        g_ms_num[14 + (k * 11)] = g_m_w[k];
        g_ms_num[15 + (k * 11)] = g_m_h[k];
        g_ms_num[16 + (k * 11)] = g_m_ch[k];
        g_ms_num[17 + (k * 11)] = g_m_sb[k];
        g_ms_num[18 + (k * 11)] = g_m_rate[k];
        g_ms_num[19 + (k * 11)] = g_m_hash[k];
        g_ms_num[20 + (k * 11)] = g_m_ok[k];
        g_ms_num[21 + (k * 11)] = g_m_has[k];
        k = k + 1;
    }
    i = 0;
    while (i < 64) {
        g_ms_text[i] = g_m_src[i];
        i = i + 1;
    }
    i = 0;
    while (i < 256) {
        g_ms_text[64 + i] = g_m_ctx[i];
        i = i + 1;
    }
    i = 0;
    while (i < 3072) {
        g_ms_text[320 + i] = g_m_payload[i];
        i = i + 1;
    }
    return 0;
}

unsigned long g_mc_num[64];
char g_mc_text[3392];

int j_moment_save()
{
    unsigned long i;
    j_moment_pack();
    i = 0;
    while (i < 64) {
        g_mc_num[i] = g_ms_num[i];
        i = i + 1;
    }
    i = 0;
    while (i < 3392) {
        g_mc_text[i] = g_ms_text[i];
        i = i + 1;
    }
    return 1;
}

int j_moment_same()
{
    unsigned long i;
    j_moment_pack();
    i = 0;
    while (i < 64) {
        if (g_mc_num[i] != g_ms_num[i]) {
            return 0;
        }
        i = i + 1;
    }
    i = 0;
    while (i < 3392) {
        if (g_mc_text[i] != g_ms_text[i]) {
            return 0;
        }
        i = i + 1;
    }
    return 1;
}
