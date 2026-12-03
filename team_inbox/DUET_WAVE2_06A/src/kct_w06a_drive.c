/* kct_w06a_drive.c - proof driver for Wave 2 job 06A. One case per process:
 *   kct_w06a_drive map | route | edges | clock | calls
 * The inbound text "welcome to Eden" is the Architect's ruled first line (hypervision log 258, 260).
 * The loader event names a real unit, kct_w06a_clock.c. Exit 0 for a known case, 2 otherwise. */
struct kct_obj { char *base; long cap; };
long sys_write(long fd, char *buf, long n);
#include "kct_argc.c"
#include "kct_arg.c"
#include "kct_w06a_clock.c"
#include "kct_w06a_slots.c"

char g_case[64];
char g_big[80];

long same_word(char *a, char *b)
{
    long i;
    i = 0;
    while (a[i] != 0 && b[i] != 0) {
        if (a[i] != b[i]) {
            return 0;
        }
        i = i + 1;
    }
    if (a[i] != b[i]) {
        return 0;
    }
    return 1;
}

/* 16 bytes "welcome to Eden " n times, plus extra bytes of the same phrase */
unsigned long make_big(unsigned long reps, unsigned long extra)
{
    char *w;
    unsigned long r;
    unsigned long i;
    unsigned long n;
    w = "welcome to Eden ";
    n = 0;
    r = 0;
    while (r < reps) {
        i = 0;
        while (i < 16) {
            g_big[n] = w[i];
            n = n + 1;
            i = i + 1;
        }
        r = r + 1;
    }
    i = 0;
    while (i < extra) {
        g_big[n] = w[i];
        n = n + 1;
        i = i + 1;
    }
    return n;
}

long case_map()
{
    w_init(1000);
    p_map();
    return 0;
}

long case_route()
{
    w_init(1000);
    w_tick();
    w_tick();
    w_tick();
    w_submit(8, 1, 1, 1, "welcome to Eden", 15);
    w_submit(8, 2, 2, 0, "kct_w06a_clock.c", 16);
    p_state();
    w_tick();
    w_dispatch();
    w_dispatch();
    w_dispatch();
    p_state();
    w_drain();
    w_drain();
    p_count();
    return 0;
}

long case_edges()
{
    unsigned long n;
    w_init(1000);
    w_submit(0, 10, 1, 1, "welcome to Eden", 15);
    w_submit(10, 11, 1, 1, "welcome to Eden", 15);
    w_submit(7, 12, 1, 1, "welcome to Eden", 15);
    n = make_big(4, 0);
    w_submit(8, 13, 1, 1, g_big, n);
    n = make_big(4, 1);
    w_submit(8, 14, 1, 1, g_big, n);
    w_submit(8, 13, 1, 1, "welcome to Eden", 15);
    p8();
    w_tick();
    w_submit(8, 15, 1, 1, "welcome to Eden", 15);
    w_submit(8, 16, 1, 1, "welcome to Eden", 15);
    w_submit(8, 17, 1, 1, "welcome to Eden", 15);
    w_submit(8, 18, 1, 1, "welcome to Eden", 15);
    p8();
    w_dispatch();
    w_dispatch();
    w_dispatch();
    p7();
    p8();
    p_count();
    w_dispatch();
    p_count();
    w_drain();
    w_dispatch();
    w_drain();
    w_drain();
    w_dispatch();
    w_dispatch();
    w_submit(8, 16, 1, 1, "welcome to Eden", 15);
    w_submit(8, 19, 1, 7, "welcome to Eden", 15);
    w_submit(8, 20, 1, 2, "welcome to Eden", 15);
    w_dispatch();
    w_drain();
    w_dispatch();
    p7();
    p8();
    p_count();
    return 0;
}

long case_clock()
{
    unsigned long i;
    w_init(1000);
    i = 1;
    while (i <= 10) {
        w_submit(8, 30 + i, 1, 1, "welcome to Eden", 15);
        w_dispatch();
        if (i < 10) {
            w_drain();
        }
        i = i + 1;
    }
    i = 0;
    while (i < 61) {
        w_tick();
        i = i + 1;
    }
    p_clock();
    w_tick();
    p_clock();
    w_tick();
    p_clock();
    w_tick();
    p_clock();
    shakti_clock_stamp(2000);
    w_tick();
    p_clock();
    p7();
    p9();
    p_count();
    return 0;
}

void p_call()
{
    o_s("CALL n=");
    o_u(c_calls);
    o_s(" beat=");
    o_u(shakti_clock_beat);
    o_s(" slot=");
    o_u(shakti_clock_slot);
    o_s(" pending9=");
    o_u(g9_n);
    o_nl();
}

long case_calls()
{
    unsigned long i;
    unsigned long n;
    w_init(1000);
    i = 1;
    while (i <= 20) {
        w_tick();
        w_tick();
        if ((i % 5) == 0) {
            w_submit(8, 200 + i, 2, 0, "kct_w06a_clock.c", 16);
            w_dispatch();
        }
        if (i == 15) {
            w_submit(7, 300, 1, 1, "welcome to Eden", 15);
        }
        w_submit(8, 100 + i, 1, 1, "welcome to Eden", 15);
        w_dispatch();
        w_drain();
        n = c_calls;
        if (n == 9 || n == 10 || n == 11 || n == 19 || n == 20) {
            p_call();
        }
        i = i + 1;
    }
    p9();
    p_count();
    return 0;
}

int main()
{
    struct kct_obj o;
    if (kct_argc() != 2) {
        return 2;
    }
    o.base = g_case;
    o.cap = 64;
    if (kct_arg(1, &o) <= 0) {
        return 2;
    }
    if (same_word(g_case, "map") == 1) {
        return case_map();
    }
    if (same_word(g_case, "route") == 1) {
        return case_route();
    }
    if (same_word(g_case, "edges") == 1) {
        return case_edges();
    }
    if (same_word(g_case, "clock") == 1) {
        return case_clock();
    }
    if (same_word(g_case, "calls") == 1) {
        return case_calls();
    }
    return 2;
}
