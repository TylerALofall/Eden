/* kct_w06a_slots.c - Wave 2 job 06A (S6): the nine state slots of Drawing 3, the router 8 -> 7,
 * the tool-call counter and the slot 9 reflection trigger. KCT C: fixed arrays, whole numbers, no heap.
 * Needs before it: sys_write declared, then kct_w06a_clock.c (the S2 R2 clock, unchanged logic).
 * Capacities here are fixture scale and PROPOSED (README contract item 1); the policy choices are named
 * in RESULT.txt. Shell and actuator work stays for S8: slot 6 answers HELD_FOR_S8 and does nothing.
 * Status codes: 0 OK, 1 BAD_SLOT, 2 WRONG_DEST, 3 TOO_BIG, 4 ALREADY_CONSUMED, 5 DUPLICATE, 6 IN_FULL,
 * 7 OUT_FULL, 8 EMPTY, 9 UNSUPPORTED, 10 HELD_FOR_S8, 11 NOTED, 12 LEDGER_FULL */

/* the slot map, filled by w_init and printed back from these arrays */
char *g_map_name[10];
char *g_map_owner[10];
char *g_map_in[10];
char *g_map_out[10];
char *g_map_cap[10];
char *g_map_refuse[10];

/* slot 8: inbound messages and loader events, 4 entries x 64 payload bytes */
unsigned long g8_used[4];
unsigned long g8_id[4];
unsigned long g8_kind[4];
unsigned long g8_act[4];
unsigned long g8_len[4];
unsigned long g8_beat[4];
unsigned long g8_slot[4];
unsigned long g8_seq[4];
unsigned long g8_arr[4];
char g8_pay[256];

/* slot 7: outgoing responses, 2 entries x 64 text bytes */
unsigned long g7_used[2];
unsigned long g7_rid[2];
unsigned long g7_for[2];
unsigned long g7_st[2];
unsigned long g7_len[2];
unsigned long g7_arr[2];
char g7_txt[128];

/* consumed ledger: every consumed inbound id, once */
unsigned long g_done_id[64];
unsigned long g_done_n;

/* slot 9: due reflection groups, 8 groups */
unsigned long g9_from[8];
unsigned long g9_to[8];
unsigned long g9_beat[8];
unsigned long g9_slot[8];
unsigned long g9_n;

/* arrival order and the same-beat sequence */
unsigned long g_arr8;
unsigned long g_arr7;
unsigned long g_rid;
unsigned long g_any8;
unsigned long g_last_beat;
unsigned long g_beat_seq;

/* counters, kept apart */
unsigned long c_ticks;
unsigned long c_att8;
unsigned long c_msgs;
unsigned long c_disp;
unsigned long c_att7;
unsigned long c_consumed;
unsigned long c_calls;
unsigned long c_refused;
unsigned long c_ref9;

/* scratch for building a response text */
char g_tx[64];
unsigned long g_txn;

void o_c(long c)
{
    char b[4];
    b[0] = c;
    sys_write(1, b, 1);
}

void o_s(char *s)
{
    long n;
    n = 0;
    while (s[n] != 0) {
        n = n + 1;
    }
    sys_write(1, s, n);
}

void o_u(unsigned long v)
{
    char rev[24];
    unsigned long n;
    if (v == 0) {
        o_c(48);
        return;
    }
    n = 0;
    while (v > 0) {
        rev[n] = 48 + (v % 10);
        v = v / 10;
        n = n + 1;
    }
    while (n > 0) {
        n = n - 1;
        o_c(rev[n]);
    }
}

void o_nl()
{
    o_c(10);
}

char *st_name(long st)
{
    if (st == 0) { return "OK"; }
    if (st == 1) { return "BAD_SLOT"; }
    if (st == 2) { return "WRONG_DEST"; }
    if (st == 3) { return "TOO_BIG"; }
    if (st == 4) { return "ALREADY_CONSUMED"; }
    if (st == 5) { return "DUPLICATE"; }
    if (st == 6) { return "IN_FULL"; }
    if (st == 7) { return "OUT_FULL"; }
    if (st == 8) { return "EMPTY"; }
    if (st == 9) { return "UNSUPPORTED"; }
    if (st == 10) { return "HELD_FOR_S8"; }
    if (st == 11) { return "NOTED"; }
    if (st == 12) { return "LEDGER_FULL"; }
    return "UNKNOWN";
}

void w_map_set(long i, char *name, char *owner, char *in, char *out, char *cap, char *refuse)
{
    g_map_name[i] = name;
    g_map_owner[i] = owner;
    g_map_in[i] = in;
    g_map_out[i] = out;
    g_map_cap[i] = cap;
    g_map_refuse[i] = refuse;
}

void w_init(unsigned long epoch)
{
    shakti_clock_reset();
    shakti_clock_stamp(epoch);
    w_map_set(1, "epoch", "S2 clock", "wall epoch second, a passive stamp", "the stamp printed on records", "1 number, any value", "never refuses; tick never reads it");
    w_map_set(2, "heartbeat", "S2 clock", "one tick", "beat and slot 0-63", "slot 0-63, beat to 2^64-1", "tick returns 0 at the last beat");
    w_map_set(3, "goals", "S6 turn (06C)", "current goal text", "the goal for the turn", "not built in 06A", "not built in 06A");
    w_map_set(4, "notebook", "S6 turn (06C)", "context text", "context for the turn", "not built in 06A", "not built in 06A");
    w_map_set(5, "menu", "S6 router", "an action number", "the slot that does it", "2 entries: 1 reply->7, 2 shell->6", "other actions: UNSUPPORTED status in 7");
    w_map_set(6, "shell", "S8 (not here)", "shell or actuator action", "nothing in 06A", "0", "HELD_FOR_S8 status in 7");
    w_map_set(7, "out", "S6 router", "a response or status", "text read by the consumer", "2 entries x 64 bytes", "OUT_FULL; request stays in 8, outputs kept");
    w_map_set(8, "in", "S6 router", "message or loader event", "the head entry to dispatch", "4 entries x 64 bytes", "BAD_SLOT WRONG_DEST TOO_BIG ALREADY_CONSUMED DUPLICATE IN_FULL");
    w_map_set(9, "reflection", "S6 reflection", "the tool-call count", "a due group every 10 calls", "8 groups", "full: counted in ref9, clock never stops");
}

void p_map()
{
    long i;
    i = 1;
    while (i <= 9) {
        o_s("MAP slot=");
        o_u(i);
        o_s(" name=");
        o_s(g_map_name[i]);
        o_s(" | owner=");
        o_s(g_map_owner[i]);
        o_s(" | in=");
        o_s(g_map_in[i]);
        o_s(" | out=");
        o_s(g_map_out[i]);
        o_s(" | cap=");
        o_s(g_map_cap[i]);
        o_s(" | refuse=");
        o_s(g_map_refuse[i]);
        o_nl();
        i = i + 1;
    }
}

long w_tick()
{
    int r;
    r = shakti_clock_tick();
    if (r == 1) {
        c_ticks = c_ticks + 1;
        return 1;
    }
    return 0;
}

long w_in_ledger(unsigned long id)
{
    unsigned long i;
    i = 0;
    while (i < g_done_n) {
        if (g_done_id[i] == id) {
            return 1;
        }
        i = i + 1;
    }
    return 0;
}

long w_in_queue(unsigned long id)
{
    long i;
    i = 0;
    while (i < 4) {
        if (g8_used[i] == 1) {
            if (g8_id[i] == id) {
                return 1;
            }
        }
        i = i + 1;
    }
    return 0;
}

long w_free8()
{
    long i;
    i = 0;
    while (i < 4) {
        if (g8_used[i] == 0) {
            return i;
        }
        i = i + 1;
    }
    return 4;
}

long w_free7()
{
    long i;
    i = 0;
    while (i < 2) {
        if (g7_used[i] == 0) {
            return i;
        }
        i = i + 1;
    }
    return 2;
}

void p_submit(unsigned long dest, unsigned long id, unsigned long len, long st)
{
    o_s("SUBMIT dest=");
    o_u(dest);
    o_s(" id=");
    o_u(id);
    o_s(" len=");
    o_u(len);
    o_s(" -> ");
    o_s(st_name(st));
    o_nl();
}

long w_submit(unsigned long dest, unsigned long id, unsigned long kind, unsigned long act, char *pay, unsigned long len)
{
    long st;
    long p;
    unsigned long i;
    unsigned long b;
    c_att8 = c_att8 + 1;
    st = 0;
    if (dest == 0 || dest > 9) {
        st = 1;
    } else if (dest != 8) {
        st = 2;
    } else if (len > 64) {
        st = 3;
    } else if (w_in_ledger(id) == 1) {
        st = 4;
    } else if (w_in_queue(id) == 1) {
        st = 5;
    } else if (w_free8() == 4) {
        st = 6;
    }
    if (st != 0) {
        c_refused = c_refused + 1;
        p_submit(dest, id, len, st);
        return st;
    }
    p = w_free8();
    b = shakti_clock_beat;
    if (g_any8 == 1 && g_last_beat == b) {
        g_beat_seq = g_beat_seq + 1;
    } else {
        g_beat_seq = 0;
    }
    g_any8 = 1;
    g_last_beat = b;
    g8_used[p] = 1;
    g8_id[p] = id;
    g8_kind[p] = kind;
    g8_act[p] = act;
    g8_len[p] = len;
    g8_beat[p] = b;
    g8_slot[p] = shakti_clock_slot;
    g8_seq[p] = g_beat_seq;
    g_arr8 = g_arr8 + 1;
    g8_arr[p] = g_arr8;
    i = 0;
    while (i < len) {
        g8_pay[(p * 64) + i] = pay[i];
        i = i + 1;
    }
    c_msgs = c_msgs + 1;
    p_submit(dest, id, len, 0);
    return 0;
}

long w_head8()
{
    long i;
    long h;
    h = 4;
    i = 0;
    while (i < 4) {
        if (g8_used[i] == 1) {
            if (h == 4) {
                h = i;
            } else if (g8_arr[i] < g8_arr[h]) {
                h = i;
            }
        }
        i = i + 1;
    }
    return h;
}

long w_head7()
{
    long i;
    long h;
    h = 2;
    i = 0;
    while (i < 2) {
        if (g7_used[i] == 1) {
            if (h == 2) {
                h = i;
            } else if (g7_arr[i] < g7_arr[h]) {
                h = i;
            }
        }
        i = i + 1;
    }
    return h;
}

void tx_s(char *s)
{
    long i;
    i = 0;
    while (s[i] != 0) {
        if (g_txn < 64) {
            g_tx[g_txn] = s[i];
            g_txn = g_txn + 1;
        }
        i = i + 1;
    }
}

void tx_u(unsigned long v)
{
    char rev[24];
    unsigned long n;
    if (v == 0) {
        tx_s("0");
        return;
    }
    n = 0;
    while (v > 0) {
        rev[n] = 48 + (v % 10);
        v = v / 10;
        n = n + 1;
    }
    while (n > 0) {
        n = n - 1;
        if (g_txn < 64) {
            g_tx[g_txn] = rev[n];
            g_txn = g_txn + 1;
        }
    }
}

/* put g_tx into slot 7; the caller checked there is room */
unsigned long w_put7(unsigned long for_id, long st)
{
    long p;
    unsigned long i;
    p = w_free7();
    g_rid = g_rid + 1;
    g_arr7 = g_arr7 + 1;
    g7_used[p] = 1;
    g7_rid[p] = g_rid;
    g7_for[p] = for_id;
    g7_st[p] = st;
    g7_len[p] = g_txn;
    g7_arr[p] = g_arr7;
    i = 0;
    while (i < g_txn) {
        g7_txt[(p * 64) + i] = g_tx[i];
        i = i + 1;
    }
    return g_rid;
}

void w_consume(long h)
{
    g_done_id[g_done_n] = g8_id[h];
    g_done_n = g_done_n + 1;
    g8_used[h] = 0;
    c_consumed = c_consumed + 1;
}

void w_reflect_check()
{
    if ((c_calls % 10) != 0) {
        return;
    }
    if (g9_n >= 8) {
        c_ref9 = c_ref9 + 1;
        return;
    }
    g9_from[g9_n] = c_calls - 9;
    g9_to[g9_n] = c_calls;
    g9_beat[g9_n] = shakti_clock_beat;
    g9_slot[g9_n] = shakti_clock_slot;
    g9_n = g9_n + 1;
}

void p_disp(unsigned long id, long st, unsigned long rid)
{
    o_s("DISPATCH id=");
    o_u(id);
    o_s(" -> ");
    o_s(st_name(st));
    if (rid != 0) {
        o_s(" rid=");
        o_u(rid);
    }
    o_nl();
}

long w_dispatch()
{
    long h;
    long st;
    unsigned long id;
    unsigned long rid;
    c_disp = c_disp + 1;
    h = w_head8();
    if (h == 4) {
        p_disp(0, 8, 0);
        return 8;
    }
    id = g8_id[h];
    if (g_done_n >= 64) {
        c_refused = c_refused + 1;
        p_disp(id, 12, 0);
        return 12;
    }
    if (g8_kind[h] == 2) {
        w_consume(h);
        p_disp(id, 11, 0);
        return 11;
    }
    st = 9;
    if (g8_act[h] == 1) {
        st = 0;
    } else if (g8_act[h] == 2) {
        st = 10;
    }
    c_att7 = c_att7 + 1;
    if (w_free7() == 2) {
        c_refused = c_refused + 1;
        p_disp(id, 7, 0);
        return 7;
    }
    g_txn = 0;
    if (st == 0) {
        tx_s("heard ");
        tx_u(g8_len[h]);
        tx_s(" bytes beat ");
        tx_u(g8_beat[h]);
        tx_s(" slot ");
        tx_u(g8_slot[h]);
    } else {
        tx_s("status ");
        tx_s(st_name(st));
    }
    rid = w_put7(id, st);
    w_consume(h);
    if (st == 0) {
        c_calls = c_calls + 1;
        w_reflect_check();
    }
    p_disp(id, st, rid);
    return st;
}

long w_drain()
{
    long h;
    unsigned long i;
    h = w_head7();
    if (h == 2) {
        o_s("DRAIN rid=0 -> EMPTY");
        o_nl();
        return 8;
    }
    o_s("DRAIN rid=");
    o_u(g7_rid[h]);
    o_s(" for=");
    o_u(g7_for[h]);
    o_s(" status=");
    o_s(st_name(g7_st[h]));
    o_s(" text=");
    i = 0;
    while (i < g7_len[h]) {
        o_c(g7_txt[(h * 64) + i]);
        i = i + 1;
    }
    o_nl();
    g7_used[h] = 0;
    return 0;
}

void p_clock()
{
    o_s("CLOCK beat=");
    o_u(shakti_clock_beat);
    o_s(" slot=");
    o_u(shakti_clock_slot);
    o_s(" epoch=");
    o_u(shakti_clock_epoch);
    o_s(" ticks=");
    o_u(c_ticks);
    o_nl();
}

void p8()
{
    long i;
    long n;
    unsigned long k;
    n = 0;
    i = 0;
    while (i < 4) {
        n = n + g8_used[i];
        i = i + 1;
    }
    o_s("S8 used=");
    o_u(n);
    o_nl();
    i = 0;
    while (i < 4) {
        if (g8_used[i] == 1) {
            o_s("S8 pos=");
            o_u(i);
            o_s(" id=");
            o_u(g8_id[i]);
            o_s(" kind=");
            if (g8_kind[i] == 2) {
                o_s("load");
            } else {
                o_s("msg");
            }
            o_s(" act=");
            o_u(g8_act[i]);
            o_s(" len=");
            o_u(g8_len[i]);
            o_s(" beat=");
            o_u(g8_beat[i]);
            o_s(" slot=");
            o_u(g8_slot[i]);
            o_s(" seq=");
            o_u(g8_seq[i]);
            o_s(" arr=");
            o_u(g8_arr[i]);
            o_s(" pay=");
            k = 0;
            while (k < g8_len[i]) {
                o_c(g8_pay[(i * 64) + k]);
                k = k + 1;
            }
            o_nl();
        }
        i = i + 1;
    }
}

void p7()
{
    long i;
    long n;
    unsigned long k;
    n = 0;
    i = 0;
    while (i < 2) {
        n = n + g7_used[i];
        i = i + 1;
    }
    o_s("S7 used=");
    o_u(n);
    o_nl();
    i = 0;
    while (i < 2) {
        if (g7_used[i] == 1) {
            o_s("S7 pos=");
            o_u(i);
            o_s(" rid=");
            o_u(g7_rid[i]);
            o_s(" for=");
            o_u(g7_for[i]);
            o_s(" status=");
            o_s(st_name(g7_st[i]));
            o_s(" len=");
            o_u(g7_len[i]);
            o_s(" text=");
            k = 0;
            while (k < g7_len[i]) {
                o_c(g7_txt[(i * 64) + k]);
                k = k + 1;
            }
            o_nl();
        }
        i = i + 1;
    }
}

void p9()
{
    unsigned long i;
    o_s("S9 pending=");
    o_u(g9_n);
    o_s(" ref9=");
    o_u(c_ref9);
    o_nl();
    i = 0;
    while (i < g9_n) {
        o_s("S9 group=");
        o_u(i + 1);
        o_s(" calls=");
        o_u(g9_from[i]);
        o_s("-");
        o_u(g9_to[i]);
        o_s(" beat=");
        o_u(g9_beat[i]);
        o_s(" slot=");
        o_u(g9_slot[i]);
        o_nl();
        i = i + 1;
    }
}

void p_count()
{
    o_s("COUNT ticks=");
    o_u(c_ticks);
    o_s(" att8=");
    o_u(c_att8);
    o_s(" msgs=");
    o_u(c_msgs);
    o_s(" disp=");
    o_u(c_disp);
    o_s(" att7=");
    o_u(c_att7);
    o_s(" consumed=");
    o_u(c_consumed);
    o_s(" calls=");
    o_u(c_calls);
    o_s(" refused=");
    o_u(c_refused);
    o_s(" ledger=");
    o_u(g_done_n);
    o_nl();
}

/* every slot read back from its own storage */
void p_state()
{
    o_s("SLOT 1 epoch=");
    o_u(shakti_clock_epoch);
    o_nl();
    o_s("SLOT 2 beat=");
    o_u(shakti_clock_beat);
    o_s(" slot=");
    o_u(shakti_clock_slot);
    o_nl();
    o_s("SLOT 3 empty");
    o_nl();
    o_s("SLOT 4 empty");
    o_nl();
    o_s("SLOT 5 entries=2 reply->7 shell->6");
    o_nl();
    o_s("SLOT 6 empty");
    o_nl();
    p7();
    p8();
    p9();
    p_count();
}
