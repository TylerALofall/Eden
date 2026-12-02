/* kct_selfplay - brick 5 of kct/team/WO_SHAKTI_LOOP_BRICKS_1.txt (self-play, math).
 * Run from the Eden root.
 *
 *   kct_selfplay <beat> <count> <log>
 *   kct_selfplay <beat> <count> <log> plant      (the test switch, see below)
 *
 * Makes <count> problems from the beat number alone (no randomness, no clock:
 * the same beat and count make the same problems), answers each by computing,
 * CHECKS each answer with the brick 4 rule (kct_mathcheck's rule, written out
 * again inside this program: programs cannot call programs), and appends to
 * the brick 3 log ONLY the sentences that pass, each ended by byte 10, with
 * flags 1089 (append, created if missing). Prints three lines:
 *     made N / passed N / appended N
 * A sentence that fails the check is named on standard error and never written.
 *
 * THE PROBLEMS. Lesson 5 holds 1,600 problems (kct/school/library, 5.2-5.5):
 *     + - *  : a and b each 1 to 20 (400 pairs each)
 *     /      : b 1 to 20 and the answer q 1 to 20, a = q * b (400 pairs)
 * Problem number i (0 to 1599): op = i / 400 (0 +, 1 -, 2 *, 3 /),
 *     p = i % 400, x = p / 20 + 1, y = p % 20 + 1;
 *     + - * : a = x, b = y        / : a = x * y, b = y (answer x).
 * The k-th problem of a run (k = 0, 1, ...) is number
 *     i = (beat mod 1600 + 977 * k) mod 1600.
 * 977 and 1600 share no factor, so a run of 1,600 makes every problem once.
 *
 * THE TEST SWITCH. A fifth argument "plant" adds 1 to the computed answer of
 * the FIRST problem (k = 0) before the check - one wrong answer a run. The
 * check refuses it, so it is never appended (made N, passed N-1).
 *
 * THE LOG. Read first (as brick 3's next reads it): missing or empty is fine;
 * otherwise it must be whole sentences of bytes 32-126 each ended by byte 10,
 * at most 1,048,575 bytes, else refused with nothing written. The append is
 * refused too, nothing written, if the log would pass 1,048,575 bytes.
 * When no sentence passes, the log is not opened (a missing log stays missing).
 *
 * beat: plain digits, no leading zero ("0" is fine), at most 18 digits.
 * count: plain digits, no leading zero, 1 to 1600.
 * Exit codes: 0 ok, 1 refused (reason on standard error), 2 usage.
 */
struct kct_obj { char *base; long cap; };
long sys_open(char *path, long flags, long mode);
long sys_read(long fd, char *buf, long n);
long sys_write(long fd, char *buf, long n);
long sys_close(long fd);
#include "kct_argc.c"
#include "kct_arg.c"

#define LOG_CAP 1048576
#define NEW_CAP 32768
#define PROBLEMS 1600
#define STEP 977

char log_text[LOG_CAP];
char new_text[NEW_CAP];
char log_path[4096];
char arg_text[4096];
char sbuf[64];
char digits_rev[24];
char line_out[64];
long new_used;
long log_len;
long spos;
long snum;
long beat_mod;
long count;

long length(char *s)
{
    long n;
    n = 0;
    while (s[n]) n++;
    return n;
}

long same(char *s, char *t)
{
    long i;
    i = 0;
    while (s[i] && s[i] == t[i]) i++;
    return s[i] == t[i];
}

long emit(long fd, char *buf, long n)
{
    long k;
    while (n > 0) {
        k = sys_write(fd, buf, n);
        if (k <= 0) return 0;
        n -= k;
        buf += k;
    }
    return 1;
}

long say(char *s)
{
    emit(2, s, length(s));
    return 0;
}

long refuse(char *why)
{
    say("kct_selfplay: refused: ");
    say(why);
    say("\n");
    return 1;
}

long usage(void)
{
    say("usage: kct_selfplay <beat> <count> <log> [plant]\n");
    say("       beat: 0 or plain digits, no leading zero, at most 18; count: 1 to 1600\n");
    return 2;
}

long get_arg(long i, char *dst, long cap)
{
    struct kct_obj a;
    a.base = dst;
    a.cap = cap;
    return kct_arg(i, &a);
}

/* the beat: plain digits, no leading zero, 1 to 18 digits; keeps beat mod 1600 */
long read_beat(void)
{
    long n;
    long i;
    long c;
    n = get_arg(1, arg_text, 4096);
    if (n <= 0 || n > 18) return 0;
    if (n > 1 && arg_text[0] == '0') return 0;
    beat_mod = 0;
    i = 0;
    while (i < n) {
        c = arg_text[i];
        if (c < '0' || c > '9') return 0;
        beat_mod = (beat_mod * 10 + (c - '0')) % PROBLEMS;
        i++;
    }
    return 1;
}

/* the count: plain digits, no leading zero, 1 to 1600 */
long read_count(void)
{
    long n;
    long i;
    long c;
    n = get_arg(2, arg_text, 4096);
    if (n <= 0 || n > 4) return 0;
    if (arg_text[0] == '0') return 0;
    count = 0;
    i = 0;
    while (i < n) {
        c = arg_text[i];
        if (c < '0' || c > '9') return 0;
        count = count * 10 + (c - '0');
        i++;
    }
    if (count < 1 || count > PROBLEMS) return 0;
    return 1;
}

/* returns bytes read, -1 if the file is missing or unreadable, -2 if too big
   (the same as brick 3's read_log) */
long read_log(void)
{
    long fd;
    long n;
    long got;
    fd = sys_open(log_path, 0, 0);
    if (fd < 0) return -1;
    n = 0;
    while (n < LOG_CAP) {
        got = sys_read(fd, log_text + n, LOG_CAP - n);
        if (got < 0) {
            sys_close(fd);
            return -1;
        }
        if (got == 0) {
            if (sys_close(fd) < 0) return -1;
            return n;
        }
        n += got;
    }
    sys_close(fd);
    return -2;
}

/* whole sentences: bytes 32-126, every line non-empty and ended by 10
   (the same as brick 3's log_ok) */
long log_ok(void)
{
    long i;
    long c;
    long start;
    i = 0;
    start = 0;
    while (i < log_len) {
        c = log_text[i];
        if (c == 10) {
            if (i == start) return 0;
            start = i + 1;
        } else if (c < 32 || c > 126) {
            return 0;
        }
        i++;
    }
    return start == log_len;
}

/* writes v (may be negative) into sbuf at index at; returns the index after it */
long put_num(long v, long at)
{
    long n;
    if (v < 0) {
        sbuf[at] = '-';
        at++;
        v = 0 - v;
    }
    n = 0;
    if (v == 0) {
        digits_rev[0] = '0';
        n = 1;
    }
    while (v > 0) {
        digits_rev[n] = '0' + v % 10;
        v = v / 10;
        n++;
    }
    while (n > 0) {
        n--;
        sbuf[at] = digits_rev[n];
        at++;
    }
    return at;
}

/* "a op b = c" into sbuf, ended by byte 0; returns its length */
long make_sentence(long a, long op, long b, long c)
{
    long at;
    at = put_num(a, 0);
    sbuf[at] = ' ';
    sbuf[at + 1] = op;
    sbuf[at + 2] = ' ';
    at = put_num(b, at + 3);
    sbuf[at] = ' ';
    sbuf[at + 1] = '=';
    sbuf[at + 2] = ' ';
    at = put_num(c, at + 3);
    sbuf[at] = 0;
    return at;
}

/* ---- THE BRICK 4 RULE (kct/shakti/loop/brick4/kct_mathcheck.c), on sbuf ---- */

/* plain digits at sbuf[spos]: no leading zero, 1 to most digits */
long read_digits(long most)
{
    long n;
    long v;
    n = 0;
    v = 0;
    while (sbuf[spos + n] >= '0' && sbuf[spos + n] <= '9') {
        n++;
        if (n > most) return 0;
        v = v * 10 + (sbuf[spos + n - 1] - '0');
    }
    if (n == 0) return 0;
    if (n > 1 && sbuf[spos] == '0') return 0;
    snum = v;
    spos += n;
    return 1;
}

long expect(long c)
{
    if (sbuf[spos] != c) return 0;
    spos++;
    return 1;
}

/* 0 the answer is right, 1 wrong, 2 not such a sentence, 3 it asks "?" */
long check(void)
{
    long a;
    long b;
    long c;
    long op;
    long ask;
    long neg;
    long r;
    spos = 0;
    if (!read_digits(9)) return 2;
    a = snum;
    if (!expect(' ')) return 2;
    op = sbuf[spos];
    if (op != '+' && op != '-' && op != '*' && op != '/') return 2;
    spos++;
    if (!expect(' ')) return 2;
    if (!read_digits(9)) return 2;
    b = snum;
    if (!expect(' ')) return 2;
    if (!expect('=')) return 2;
    if (!expect(' ')) return 2;
    ask = 0;
    c = 0;
    r = 0;
    if (sbuf[spos] == '?') {
        ask = 1;
        spos++;
    } else {
        neg = 0;
        if (sbuf[spos] == '-') {
            neg = 1;
            spos++;
        }
        if (!read_digits(18)) return 2;
        c = snum;
        if (neg) {
            if (c == 0) return 2;
            c = 0 - c;
        }
    }
    if (sbuf[spos] != 0) return 2;
    if (op == '+') r = a + b;
    if (op == '-') r = a - b;
    if (op == '*') r = a * b;
    if (op == '/') {
        if (b == 0) return 2;
        if (a % b != 0) return 2;
        r = a / b;
    }
    if (ask) return 3;
    if (c == r) return 0;
    return 1;
}

/* ---- end of the brick 4 rule ---- */

long print_count(char *label, long v)
{
    long i;
    long n;
    i = 0;
    while (label[i]) {
        line_out[i] = label[i];
        i++;
    }
    line_out[i] = ' ';
    i++;
    n = 0;
    if (v == 0) {
        digits_rev[0] = '0';
        n = 1;
    }
    while (v > 0) {
        digits_rev[n] = '0' + v % 10;
        v = v / 10;
        n++;
    }
    while (n > 0) {
        n--;
        line_out[i] = digits_rev[n];
        i++;
    }
    line_out[i] = 10;
    i++;
    return emit(1, line_out, i);
}

int main(void)
{
    long argc;
    long plant;
    long k;
    long idx;
    long opi;
    long p;
    long x;
    long y;
    long a;
    long b;
    long r;
    long op;
    long n;
    long i;
    long made;
    long passed;
    long appended;
    long fd;
    argc = kct_argc();
    if (argc != 4 && argc != 5) return usage();
    if (!read_beat()) return usage();
    if (!read_count()) return usage();
    if (get_arg(3, log_path, 4096) <= 0) return usage();
    plant = 0;
    if (argc == 5) {
        if (get_arg(4, arg_text, 4096) <= 0) return usage();
        if (!same(arg_text, "plant")) return usage();
        plant = 1;
    }
    log_len = read_log();
    if (log_len == -2) return refuse("the log is larger than 1,048,575 bytes");
    if (log_len > 0) {
        if (!log_ok()) return refuse("the log is not whole sentences of bytes 32-126 each ended by byte 10");
    }
    if (log_len < 0) log_len = 0;
    made = 0;
    passed = 0;
    new_used = 0;
    idx = beat_mod;
    k = 0;
    while (k < count) {
        opi = idx / 400;
        p = idx % 400;
        x = p / 20 + 1;
        y = p % 20 + 1;
        a = x;
        b = y;
        op = '+';
        r = x + y;
        if (opi == 1) {
            op = '-';
            r = x - y;
        }
        if (opi == 2) {
            op = '*';
            r = x * y;
        }
        if (opi == 3) {
            op = '/';
            a = x * y;
            r = x;
        }
        if (plant && k == 0) r = r + 1;
        n = make_sentence(a, op, b, r);
        made++;
        if (check() == 0) {
            passed++;
            i = 0;
            while (i < n) {
                new_text[new_used] = sbuf[i];
                new_used++;
                i++;
            }
            new_text[new_used] = 10;
            new_used++;
        } else {
            say("kct_selfplay: failed the check, not appended: ");
            say(sbuf);
            say("\n");
        }
        k++;
        idx = idx + STEP;
        if (idx >= PROBLEMS) idx = idx - PROBLEMS;
    }
    if (log_len + new_used > LOG_CAP - 1) return refuse("appending would make the log larger than 1,048,575 bytes");
    appended = 0;
    if (new_used > 0) {
        fd = sys_open(log_path, 1089, 420);
        if (fd < 0) return refuse("cannot open the log for append");
        if (!emit(fd, new_text, new_used)) {
            sys_close(fd);
            return refuse("the write to the log did not finish");
        }
        if (sys_close(fd) < 0) return refuse("closing the log failed");
        appended = passed;
    }
    if (!print_count("made", made)) return refuse("standard output failed");
    if (!print_count("passed", passed)) return refuse("standard output failed");
    if (!print_count("appended", appended)) return refuse("standard output failed");
    return 0;
}
