/* kct_counts - brick 3 of kct/team/WO_SHAKTI_LOOP_BRICKS_1.txt (the counts).
 * Run from the Eden root. Facts are stored once, in an append-only sentence
 * log (one sentence a line, bytes 32-126, each line ended by byte 10).
 * Counts are never stored: "next" recomputes them from the log every run.
 *
 *   kct_counts add <log> <sentence>
 *       appends the sentence and byte 10. Refuses (exit 1, log untouched)
 *       an empty sentence or any byte outside 32-126. The log is opened
 *       with flags 1089 (append, created if missing).
 *   kct_counts next <log> <word> <out>
 *       every word that followed <word> in the same sentence anywhere in
 *       the log, with how many times; highest count first; a tie goes to
 *       the word whose first appearance anywhere in the log comes first.
 *       Writes <out> (flags 193: refused if it exists) in the one shape:
 *       <item name="next" value="WORD"> holding <item name="1" value="W">
 *       with child <item name="count" value="C"/>, then "2", ...
 *       A word never seen, or never followed, gives an empty list, exit 0.
 *
 * Words are the maximal runs of non-space bytes inside one sentence; a
 * sentence's last word is followed by nothing (sentences do not run on).
 * The log is read whole: at most 1,048,575 bytes, else refused.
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
#define WORD_CAP 524288
#define OUT_CAP 65536

char log_text[LOG_CAP];
char cmd[16];
char log_path[4096];
char word[4096];
char out_path[4096];
char line[4097];
char out_buf[OUT_CAP];
char digits[24];
char digits_rev[24];
long out_used;
long out_fd;
long first_at[WORD_CAP];
long word_len[WORD_CAP];
long tally[WORD_CAP];
long order[WORD_CAP];
long spare[WORD_CAP];
long kinds;
long log_len;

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

long say(char *s)
{
    long n;
    long k;
    n = length(s);
    while (n > 0) {
        k = sys_write(2, s, n);
        if (k <= 0) return 0;
        n -= k;
        s += k;
    }
    return 0;
}

long refuse(char *why)
{
    say("kct_counts: refused: ");
    say(why);
    say("\n");
    return 1;
}

long usage(void)
{
    say("usage: kct_counts add <log> <sentence>\n");
    say("       kct_counts next <log> <word> <out>\n");
    return 2;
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

long get_arg(long i, char *dst, long cap)
{
    struct kct_obj a;
    a.base = dst;
    a.cap = cap;
    return kct_arg(i, &a);
}

/* returns bytes read, -1 if the file is missing or unreadable, -2 if too big */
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

long do_add(void)
{
    long n;
    long i;
    long fd;
    long c;
    if (get_arg(2, log_path, 4096) <= 0) return usage();
    n = get_arg(3, line, 4096);
    if (n < 0) return refuse("the sentence is longer than 4095 bytes");
    if (n == 0) return refuse("the sentence is empty");
    i = 0;
    while (i < n) {
        c = line[i];
        if (c < 32 || c > 126) return refuse("the sentence has a byte outside 32-126");
        i++;
    }
    line[n] = 10;
    /* F-B3-1: read the log first; refuse, writing nothing, unless it is
       missing, empty, or whole sentences (the same check next uses) */
    log_len = read_log();
    if (log_len == -2) return refuse("the log is larger than 1,048,575 bytes");
    if (log_len > 0) {
        if (!log_ok()) return refuse("the log is not whole sentences of bytes 32-126 each ended by byte 10");
    }
    if (log_len < 0) {
        if (n + 1 >= LOG_CAP) return refuse("appending would make the log larger than 1,048,575 bytes");
    } else {
        if (log_len + n + 1 >= LOG_CAP) return refuse("appending would make the log larger than 1,048,575 bytes");
    }
    fd = sys_open(log_path, 1089, 420);
    if (fd < 0) return refuse("cannot open the log for append");
    if (!emit(fd, line, n + 1)) {
        sys_close(fd);
        return refuse("the write to the log did not finish");
    }
    if (sys_close(fd) < 0) return refuse("closing the log failed");
    return 0;
}

/* the log must be whole sentences: bytes 32-126, every line non-empty and ended by 10 */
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

long is_gap(long c)
{
    return c == 32 || c == 10;
}

/* bytes a[0..an) equal bytes b[0..bn) */
long equal_bytes(char *a, long an, char *b, long bn)
{
    long i;
    if (an != bn) return 0;
    i = 0;
    while (i < an) {
        if (a[i] != b[i]) return 0;
        i++;
    }
    return 1;
}

/* offset of the first word anywhere in the log equal to log_text[at..at+n) */
long first_seen(long at, long n)
{
    long i;
    long s;
    i = 0;
    while (i < log_len) {
        while (i < log_len && is_gap(log_text[i])) i++;
        s = i;
        while (i < log_len && !is_gap(log_text[i])) i++;
        if (i > s && equal_bytes(log_text + s, i - s, log_text + at, n)) return s;
    }
    return at;
}

void count_follower(long at, long n)
{
    long k;
    k = 0;
    while (k < kinds) {
        if (equal_bytes(log_text + first_at[k], word_len[k], log_text + at, n)) {
            tally[k] = tally[k] + 1;
            return;
        }
        k++;
    }
    first_at[kinds] = first_seen(at, n);
    word_len[kinds] = n;
    tally[kinds] = 1;
    kinds++;
}

/* walk every sentence; each word equal to the asked word counts the next word of the same sentence */
void walk(void)
{
    long i;
    long s;
    long e;
    long ns;
    long ne;
    long wn;
    wn = length(word);
    i = 0;
    while (i < log_len) {
        while (i < log_len && log_text[i] == 32) i++;
        if (i < log_len && log_text[i] == 10) {
            i++;
        } else if (i < log_len) {
            s = i;
            while (i < log_len && !is_gap(log_text[i])) i++;
            e = i;
            if (equal_bytes(log_text + s, e - s, word, wn)) {
                ns = e;
                while (ns < log_len && log_text[ns] == 32) ns++;
                if (ns < log_len && log_text[ns] != 10) {
                    ne = ns;
                    while (ne < log_len && !is_gap(log_text[ne])) ne++;
                    count_follower(ns, ne - ns);
                }
            }
        }
    }
}

/* k comes before j: higher count, then earlier first appearance */
long before(long k, long j)
{
    if (tally[k] != tally[j]) return tally[k] > tally[j];
    return first_at[k] < first_at[j];
}

/* bottom-up merge sort of order[0..kinds) */
void sort_kinds(void)
{
    long w;
    long lo;
    long mid;
    long hi;
    long a;
    long b;
    long t;
    long i;
    i = 0;
    while (i < kinds) {
        order[i] = i;
        i++;
    }
    w = 1;
    while (w < kinds) {
        lo = 0;
        while (lo < kinds) {
            mid = lo + w;
            if (mid > kinds) mid = kinds;
            hi = lo + w + w;
            if (hi > kinds) hi = kinds;
            a = lo;
            b = mid;
            t = lo;
            while (a < mid && b < hi) {
                if (before(order[b], order[a])) {
                    spare[t] = order[b];
                    b++;
                } else {
                    spare[t] = order[a];
                    a++;
                }
                t++;
            }
            while (a < mid) {
                spare[t] = order[a];
                a++;
                t++;
            }
            while (b < hi) {
                spare[t] = order[b];
                b++;
                t++;
            }
            lo = hi;
        }
        i = 0;
        while (i < kinds) {
            order[i] = spare[i];
            i++;
        }
        w = w + w;
    }
}

long flush(void)
{
    long ok;
    ok = emit(out_fd, out_buf, out_used);
    out_used = 0;
    return ok;
}

long put(char *s, long n)
{
    long i;
    i = 0;
    while (i < n) {
        if (out_used == OUT_CAP) {
            if (!flush()) return 0;
        }
        out_buf[out_used] = s[i];
        out_used++;
        i++;
    }
    return 1;
}

long put_text(char *s)
{
    return put(s, length(s));
}

/* a value, with & < > " written as &amp; &lt; &gt; &quot; */
long put_value(char *s, long n)
{
    long i;
    long c;
    i = 0;
    while (i < n) {
        c = s[i];
        if (c == 38) {
            if (!put_text("&amp;")) return 0;
        } else if (c == 60) {
            if (!put_text("&lt;")) return 0;
        } else if (c == 62) {
            if (!put_text("&gt;")) return 0;
        } else if (c == 34) {
            if (!put_text("&quot;")) return 0;
        } else if (!put(s + i, 1)) {
            return 0;
        }
        i++;
    }
    return 1;
}

/* v >= 0 here (ranks and counts) */
long put_number(long v)
{
    long n;
    long i;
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
    i = 0;
    while (i < n) {
        digits[i] = digits_rev[n - 1 - i];
        i++;
    }
    return put(digits, n);
}

long write_list(void)
{
    long r;
    long k;
    if (!put_text("<item name=\"next\" value=\"")) return 0;
    if (!put_value(word, length(word))) return 0;
    if (!put_text("\">\n")) return 0;
    r = 0;
    while (r < kinds) {
        k = order[r];
        if (!put_text("<item name=\"")) return 0;
        if (!put_number(r + 1)) return 0;
        if (!put_text("\" value=\"")) return 0;
        if (!put_value(log_text + first_at[k], word_len[k])) return 0;
        if (!put_text("\">\n<item name=\"count\" value=\"")) return 0;
        if (!put_number(tally[k])) return 0;
        if (!put_text("\"/>\n</item>\n")) return 0;
        r++;
    }
    if (!put_text("</item>\n")) return 0;
    return flush();
}

long do_next(void)
{
    long n;
    long i;
    long c;
    if (get_arg(2, log_path, 4096) <= 0) return usage();
    n = get_arg(3, word, 4096);
    if (n <= 0) return usage();
    i = 0;
    while (i < n) {
        c = word[i];
        if (c < 33 || c > 126) return usage();
        i++;
    }
    if (get_arg(4, out_path, 4096) <= 0) return usage();
    log_len = read_log();
    if (log_len == -1) return refuse("cannot read the log");
    if (log_len == -2) return refuse("the log is larger than 1,048,575 bytes");
    if (!log_ok()) return refuse("the log is not whole sentences of bytes 32-126 each ended by byte 10");
    kinds = 0;
    walk();
    sort_kinds();
    out_fd = sys_open(out_path, 193, 420);
    if (out_fd < 0) return refuse("the output file exists or cannot be made");
    out_used = 0;
    if (!write_list()) {
        sys_close(out_fd);
        return refuse("the write to the output did not finish");
    }
    if (sys_close(out_fd) < 0) return refuse("closing the output failed");
    return 0;
}

int main(void)
{
    long argc;
    argc = kct_argc();
    if (argc < 2) return usage();
    if (get_arg(1, cmd, 16) <= 0) return usage();
    if (same(cmd, "add")) {
        if (argc != 4) return usage();
        return do_add();
    }
    if (same(cmd, "next")) {
        if (argc != 5) return usage();
        return do_next();
    }
    return usage();
}
