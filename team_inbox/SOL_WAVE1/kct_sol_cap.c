#include "kct_shakti_queue_core.c"

int attempt(unsigned long n)
{
    unsigned long i;
    int ok;
    clear_frame();
    copy_cstr(g_source_id, "audio");
    g_lane = 1;
    g_required_mask = 6;
    g_channels = 1;
    g_sample_bytes = 1;
    g_sample_rate = n * 64;
    g_bytes = n;
    g_has_input = 1;
    g_has_ref = 1;
    g_has_bin = 1;
    g_has_reb = 1;
    g_ref_cap = 1032;
    g_bin_cap = 1032;
    g_reb_cap = 1032;
    if (n == 1025) {
        copy_cstr(g_source_id, "other");
    }
    i = 0;
    while (i < 1024) {
        g_payload[i] = i % 256;
        i = i + 1;
    }
    ok = shakti_media_queue();
    put_str("bytes=", 6);
    put_ulong_dec(n);
    put_str(" queued=", 8);
    put_ulong_dec(ok);
    put_str(" submitted=", 11);
    put_ulong_dec(g_submitted);
    put_str(" rejected=", 10);
    put_ulong_dec(g_rejected);
    put_char(10);
    return ok;
}

int main()
{
    unsigned long i;
    init_state();
    if (attempt(1024) != 1) { return 1; }
    if (attempt(1025) != 0) { return 2; }
    clear_frame();
    i = 0;
    while (i < 1024) {
        if (g_part_payload[1024 + i] != i % 256) { return 3; }
        i = i + 1;
    }
    put_str("stored=", 7);
    put_ulong_dec(g_part_bytes[1]);
    put_str(" first=", 7);
    put_ulong_dec(g_part_payload[1024]);
    put_str(" last=", 6);
    put_ulong_dec(g_part_payload[2047]);
    put_str(" next_group=", 12);
    put_ulong_dec(g_grp_in_use[1]);
    put_char(10);
    return 0;
}
