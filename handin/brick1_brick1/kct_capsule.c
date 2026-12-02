/* kct_capsule - brick 1 of kct/team/WO_SHAKTI_LOOP_BRICKS_1.txt (the capsule store).
 * Run from the Eden root. A store is a folder holding capsule files and one
 * chain file, CHAIN.txt. Capsules are never edited and never deleted; this
 * program only makes new files (flags 193) and appends (flags 1089).
 *
 *   kct_capsule seal <store> <draft>
 *       The draft is a one-shape file whose first line is exactly
 *       <item name="capsule">. Walks the whole store first and refuses a
 *       store that does not verify. Writes <store>/capsule_<n>.cml.xml
 *       (n = 8 digits, 00000001 first): the draft's first line, then the one
 *       added child <item name="prev" value="H"/> (two spaces in front; H =
 *       the sha256 of capsule n-1's file, or none), then the rest of the draft
 *       byte for byte. Then appends to <store>/CHAIN.txt the line
 *       "<n> <sha256 of the new capsule file> <sha256 of line n-1, or none>"
 *       and byte 10. The sha256 of a CHAIN line is taken over its text
 *       WITHOUT its ending byte 10 (a reading, PROPOSED). Prints
 *       "sealed <n> <sha256>".
 *   kct_capsule verify <store>
 *       Walks CHAIN.txt from line 1: every line's form and number, every
 *       capsule's fingerprint, every previous-line fingerprint, and in every
 *       capsule its first line, its prev line and its one shape. Prints
 *       "ok <count>" (exit 0), else names the first line that fails (exit 1).
 *       No CHAIN.txt: exit 1. An empty CHAIN.txt: ok 0.
 *   kct_capsule copy <store> <n> <out>
 *       Walks the whole store first (refused if it does not verify), then
 *       copies capsule n to <out> byte for byte (flags 193: refused if <out>
 *       exists). The original never moves.
 *
 * The one shape, as checked here (a draft, and every capsule after its prev
 * line): each line is spaces (byte 32 only) then exactly one of
 *   <item name="N">  <item name="N" value="V">  <item name="N" ref="R">
 *   the same three ending "/>" in place of ">", or </item>
 * N: 1 or more bytes 33-126, none of " & < >. V and R: bytes 32-126, no " and
 * no <, every & starts &amp; &lt; &gt; or &quot;; R starts with /. Sibling
 * names unique under one parent (the root's children include prev). The
 * root closes on the last line; the file is bytes 10 and 32-126 only and
 * ends with byte 10. Depth at most 64. A capsule is at most 1,048,575 bytes.
 *
 * KNOWN LIMIT: taking the last CHAIN line off (and its capsule) leaves a
 * store that still verifies - the tail has no anchor outside the store.
 * Exit codes: 0 ok, 1 refused or a check failed (reason on standard error),
 * 2 usage.
 */
struct kct_obj { char *base; long cap; };
long sys_open(char *path, long flags, long mode);
long sys_read(long fd, char *buf, long n);
long sys_write(long fd, char *buf, long n);
long sys_close(long fd);
#include "kct_argc.c"
#include "kct_arg.c"
#include "kct_sha256.c"

#define BIG 1048576
#define CHUNK 65536
#define PATH_CAP 4096
#define STORE_CAP 3000
#define LINE_CAP 200
#define DEPTH_CAP 64
#define MARK_CAP 66
#define ROOT_LEN 22

char cap_buf[BIG];
char out_buf[BIG];
char names[BIG];
char chunk[CHUNK];
char cl[LINE_CAP];
char prev_line[LINE_CAP];
char prev_cap_hex[72];
char hex[72];
char sha_bin[40];
char cmd[16];
char store[STORE_CAP];
char draft_path[PATH_CAP];
char out_path[PATH_CAP];
char path[PATH_CAP];
char nbuf[32];
char num_text[32];
char num_rev[32];
char eight_text[16];
long mark[MARK_CAP];
long names_end;
long cap_len;
long out_len;
long cl_len;
long prev_line_len;
long chain_count;
long fail_line;
char *why;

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

long tell(char *s)
{
    emit(1, s, length(s));
    return 0;
}

/* v >= 0 written as decimal into num_text, NUL ended */
char *num(long v)
{
    long n;
    long i;
    n = 0;
    if (v == 0) {
        num_rev[0] = '0';
        n = 1;
    }
    while (v > 0) {
        num_rev[n] = '0' + v % 10;
        v = v / 10;
        n++;
    }
    i = 0;
    while (i < n) {
        num_text[i] = num_rev[n - 1 - i];
        i++;
    }
    num_text[n] = 0;
    return num_text;
}

/* 1 <= v <= 99999999 written as exactly 8 digits into eight_text */
char *eight(long v)
{
    long i;
    i = 7;
    while (i >= 0) {
        eight_text[i] = '0' + v % 10;
        v = v / 10;
        i--;
    }
    eight_text[8] = 0;
    return eight_text;
}

long refuse(char *reason)
{
    say("kct_capsule: refused: ");
    say(reason);
    say("\n");
    return 1;
}

long refuse_line(char *what)
{
    say("kct_capsule: refused: ");
    say(what);
    say(": line ");
    say(num(fail_line));
    say(" fails: ");
    say(why);
    say("\n");
    return 1;
}

long usage(void)
{
    say("usage: kct_capsule seal <store> <draft>\n");
    say("       kct_capsule verify <store>\n");
    say("       kct_capsule copy <store> <n> <out>\n");
    return 2;
}

long get_arg(long i, char *dst, long cap)
{
    struct kct_obj a;
    a.base = dst;
    a.cap = cap;
    return kct_arg(i, &a);
}

/* sha256 of p[0..n) as 64 lowercase hex digits into hex, NUL ended */
long sha_hex(char *p, long n)
{
    long i;
    long b;
    kct_sha256(p, n, sha_bin);
    i = 0;
    while (i < 32) {
        b = sha_bin[i];
        if (b / 16 < 10) hex[2 * i] = '0' + b / 16;
        else hex[2 * i] = 'a' + b / 16 - 10;
        if (b % 16 < 10) hex[2 * i + 1] = '0' + b % 16;
        else hex[2 * i + 1] = 'a' + b % 16 - 10;
        i++;
    }
    hex[64] = 0;
    return 0;
}

/* path = store + tail (+ 8 digits of n and ".cml.xml" when n > 0) */
long make_path(long n)
{
    long i;
    long j;
    char *t;
    i = 0;
    while (store[i]) {
        path[i] = store[i];
        i++;
    }
    if (n > 0) t = "/capsule_";
    else t = "/CHAIN.txt";
    j = 0;
    while (t[j]) {
        path[i] = t[j];
        i++;
        j++;
    }
    if (n > 0) {
        t = eight(n);
        j = 0;
        while (j < 8) {
            path[i] = t[j];
            i++;
            j++;
        }
        t = ".cml.xml";
        j = 0;
        while (t[j]) {
            path[i] = t[j];
            i++;
            j++;
        }
    }
    path[i] = 0;
    return 0;
}

/* read the file at p whole into buf; bytes read, -1 missing or unreadable, -2 too big */
long read_whole(char *p, char *buf, long cap)
{
    long fd;
    long n;
    long got;
    fd = sys_open(p, 0, 0);
    if (fd < 0) return -1;
    n = 0;
    while (n < cap) {
        got = sys_read(fd, buf + n, cap - n);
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

/* buf[p..e) begins with the text lit */
long starts(char *buf, long p, long e, char *lit)
{
    long i;
    i = 0;
    while (lit[i]) {
        if (p + i >= e) return 0;
        if (buf[p + i] != lit[i]) return 0;
        i++;
    }
    return 1;
}

/* the whole file is bytes 10 and 32-126 and ends with byte 10 */
long text_ok(char *buf, long n)
{
    long i;
    long c;
    if (n <= 0) return 0;
    if (buf[n - 1] != 10) return 0;
    i = 0;
    while (i < n) {
        c = buf[i];
        if (c != 10 && (c < 32 || c > 126)) return 0;
        i++;
    }
    return 1;
}

/* the name buf[p..p+n) is not among the names in names[from..names_end) */
long name_unused(char *buf, long p, long n, long from)
{
    long q;
    long k;
    long m;
    q = from;
    while (q < names_end) {
        m = 0;
        while (names[q + m]) m++;
        if (m == n) {
            k = 0;
            while (k < n && names[q + k] == buf[p + k]) k++;
            if (k == n) return 0;
        }
        q = q + m + 1;
    }
    return 1;
}

/* a value or ref from p up to its closing quote; returns the quote's place, or -1 */
long scan_value(char *buf, long p, long e)
{
    long c;
    while (p < e) {
        c = buf[p];
        if (c == 34) return p;
        if (c == 60) return -1;
        if (c == 38) {
            if (starts(buf, p, e, "&amp;")) p += 5;
            else if (starts(buf, p, e, "&lt;")) p += 4;
            else if (starts(buf, p, e, "&gt;")) p += 4;
            else if (starts(buf, p, e, "&quot;")) p += 6;
            else return -1;
        } else {
            p++;
        }
    }
    return -1;
}

/* Checks buf[body..n) as the children of an open root, the root's child names
 * starting as the one name prev. Returns 0 if the shape holds, else the line
 * number (first_line counts the line at body) with why set. */
long check_shape(char *buf, long n, long body, long first_line)
{
    long p;
    long e;
    long line_no;
    long depth;
    long ns;
    long nl;
    long c;
    long q;
    long open;
    names[0] = 'p';
    names[1] = 'r';
    names[2] = 'e';
    names[3] = 'v';
    names[4] = 0;
    names_end = 5;
    mark[1] = 0;
    depth = 1;
    p = body;
    line_no = first_line;
    while (p < n) {
        e = p;
        while (e < n && buf[e] != 10) e++;
        if (depth == 0) {
            why = "a line after the root closed";
            return line_no;
        }
        while (p < e && buf[p] == 32) p++;
        if (starts(buf, p, e, "</item>") && p + 7 == e) {
            names_end = mark[depth];
            depth--;
        } else {
            if (!starts(buf, p, e, "<item name=\"")) {
                why = "not one item in the one shape";
                return line_no;
            }
            ns = p + 12;
            q = ns;
            while (q < e && buf[q] != 34) {
                c = buf[q];
                if (c < 33 || c > 126 || c == 38 || c == 60 || c == 62) {
                    why = "a name holds a byte it may not hold";
                    return line_no;
                }
                q++;
            }
            nl = q - ns;
            if (q >= e || nl == 0) {
                why = "a name is empty or not closed";
                return line_no;
            }
            q++;
            if (starts(buf, q, e, " value=\"")) {
                q = scan_value(buf, q + 8, e);
                if (q < 0) {
                    why = "a value holds a byte it may not hold or is not closed";
                    return line_no;
                }
                q++;
            } else if (starts(buf, q, e, " ref=\"")) {
                if (!starts(buf, q + 6, e, "/")) {
                    why = "a ref does not start with /";
                    return line_no;
                }
                q = scan_value(buf, q + 6, e);
                if (q < 0) {
                    why = "a ref holds a byte it may not hold or is not closed";
                    return line_no;
                }
                q++;
            }
            if (starts(buf, q, e, ">") && q + 1 == e) {
                open = 1;
            } else if (starts(buf, q, e, "/>") && q + 2 == e) {
                open = 0;
            } else {
                why = "not one item in the one shape";
                return line_no;
            }
            if (!name_unused(buf, ns, nl, mark[depth])) {
                why = "two siblings with one name";
                return line_no;
            }
            if (names_end + nl + 1 > BIG) {
                why = "too many names";
                return line_no;
            }
            q = 0;
            while (q < nl) {
                names[names_end] = buf[ns + q];
                names_end++;
                q++;
            }
            names[names_end] = 0;
            names_end++;
            if (open) {
                if (depth >= DEPTH_CAP) {
                    why = "deeper than 64";
                    return line_no;
                }
                depth++;
                mark[depth] = names_end;
            }
        }
        p = e + 1;
        line_no++;
    }
    if (depth != 0) {
        why = "the root is not closed";
        return line_no - 1;
    }
    return 0;
}

long is_hex(long c)
{
    if (c >= '0' && c <= '9') return 1;
    if (c >= 'a' && c <= 'f') return 1;
    return 0;
}

/* the prev line for a capsule: two spaces, <item name="prev" value="H"/>, byte 10 */
long prev_text(char *dst)
{
    long i;
    long j;
    char *t;
    t = "  <item name=\"prev\" value=\"";
    i = 0;
    while (t[i]) {
        dst[i] = t[i];
        i++;
    }
    j = 0;
    while (prev_cap_hex[j]) {
        dst[i] = prev_cap_hex[j];
        i++;
        j++;
    }
    t = "\"/>";
    j = 0;
    while (t[j]) {
        dst[i] = t[j];
        i++;
        j++;
    }
    dst[i] = 10;
    i++;
    return i;
}

/* line i of CHAIN.txt is in cl[0..cl_len); 0 if it holds, else 1 with why set */
long check_line(long i)
{
    long k;
    long pl;
    char *t;
    if (cl_len != 78 && cl_len != 138) {
        why = "the CHAIN line is not the right length";
        return 1;
    }
    t = eight(i);
    k = 0;
    while (k < 8) {
        if (cl[k] != t[k]) {
            why = "the CHAIN line's number is not its line number";
            return 1;
        }
        k++;
    }
    if (cl[8] != 32 || cl[73] != 32) {
        why = "the CHAIN line's spaces are not in place";
        return 1;
    }
    k = 9;
    while (k < 73) {
        if (!is_hex(cl[k])) {
            why = "the CHAIN line's capsule fingerprint is not 64 hex digits";
            return 1;
        }
        k++;
    }
    if (i == 1) {
        if (cl_len != 78 || !starts(cl, 74, 78, "none")) {
            why = "line 1's previous-line field is not none";
            return 1;
        }
    } else {
        if (cl_len != 138) {
            why = "the previous-line field is not 64 hex digits";
            return 1;
        }
        sha_hex(prev_line, prev_line_len);
        k = 0;
        while (k < 64) {
            if (cl[74 + k] != hex[k]) {
                why = "the previous-line fingerprint differs";
                return 1;
            }
            k++;
        }
    }
    make_path(i);
    cap_len = read_whole(path, cap_buf, BIG);
    if (cap_len == -1) {
        why = "the capsule file is missing or unreadable";
        return 1;
    }
    if (cap_len == -2) {
        why = "the capsule file is larger than 1,048,575 bytes";
        return 1;
    }
    sha_hex(cap_buf, cap_len);
    k = 0;
    while (k < 64) {
        if (cl[9 + k] != hex[k]) {
            why = "the capsule's fingerprint differs from its CHAIN line";
            return 1;
        }
        k++;
    }
    if (!text_ok(cap_buf, cap_len)) {
        why = "the capsule is not bytes 10 and 32-126 ended by byte 10";
        return 1;
    }
    if (!starts(cap_buf, 0, cap_len, "<item name=\"capsule\">\n")) {
        why = "the capsule's first line is not <item name=\"capsule\">";
        return 1;
    }
    pl = prev_text(out_buf);
    k = 0;
    while (k < pl) {
        if (ROOT_LEN + k >= cap_len || cap_buf[ROOT_LEN + k] != out_buf[k]) {
            why = "the capsule's prev line differs";
            return 1;
        }
        k++;
    }
    if (check_shape(cap_buf, cap_len, ROOT_LEN + pl, 3) != 0) return 1;
    k = 0;
    while (k < cl_len) {
        prev_line[k] = cl[k];
        k++;
    }
    prev_line_len = cl_len;
    k = 0;
    while (k < 64) {
        prev_cap_hex[k] = cl[9 + k];
        k++;
    }
    prev_cap_hex[64] = 0;
    return 0;
}

/* walks the whole store. 0 all holds (chain_count set), 1 a line fails
 * (fail_line, why set), -1 no CHAIN.txt. */
long walk(void)
{
    long fd;
    long got;
    long j;
    long c;
    long line_no;
    prev_cap_hex[0] = 'n';
    prev_cap_hex[1] = 'o';
    prev_cap_hex[2] = 'n';
    prev_cap_hex[3] = 'e';
    prev_cap_hex[4] = 0;
    prev_line_len = 0;
    chain_count = 0;
    make_path(0);
    fd = sys_open(path, 0, 0);
    if (fd < 0) return -1;
    line_no = 0;
    cl_len = 0;
    while (1) {
        got = sys_read(fd, chunk, CHUNK);
        if (got < 0) {
            sys_close(fd);
            fail_line = line_no + 1;
            why = "CHAIN.txt could not be read";
            return 1;
        }
        if (got == 0) break;
        j = 0;
        while (j < got) {
            c = chunk[j];
            if (c == 10) {
                line_no++;
                if (line_no > 99999999 || check_line(line_no)) {
                    if (line_no > 99999999) why = "more than 99,999,999 lines";
                    sys_close(fd);
                    fail_line = line_no;
                    return 1;
                }
                cl_len = 0;
            } else {
                if (cl_len >= LINE_CAP) {
                    sys_close(fd);
                    fail_line = line_no + 1;
                    why = "the CHAIN line is too long";
                    return 1;
                }
                cl[cl_len] = c;
                cl_len++;
            }
            j++;
        }
    }
    sys_close(fd);
    if (cl_len > 0) {
        fail_line = line_no + 1;
        why = "the last CHAIN line is not ended by byte 10";
        return 1;
    }
    chain_count = line_no;
    return 0;
}

long do_verify(void)
{
    long r;
    r = walk();
    if (r == -1) return refuse("the store has no CHAIN.txt");
    if (r == 1) return refuse_line("verify");
    tell("ok ");
    tell(num(chain_count));
    tell("\n");
    return 0;
}

long do_seal(void)
{
    long r;
    long n;
    long pl;
    long k;
    long fd;
    r = walk();
    if (r == 1) return refuse_line("the store does not verify");
    n = chain_count + 1;
    if (n > 99999999) return refuse("the store is full");
    cap_len = read_whole(draft_path, cap_buf, BIG - 256);
    if (cap_len == -1) return refuse("cannot read the draft");
    if (cap_len == -2) return refuse("the draft is larger than 1,048,575 bytes");
    if (!text_ok(cap_buf, cap_len)) return refuse("the draft is not bytes 10 and 32-126 ended by byte 10");
    if (!starts(cap_buf, 0, cap_len, "<item name=\"capsule\">\n")) {
        return refuse("the draft's first line is not <item name=\"capsule\">");
    }
    fail_line = check_shape(cap_buf, cap_len, ROOT_LEN, 2);
    if (fail_line != 0) return refuse_line("the draft is not well-formed one shape");
    pl = prev_text(cap_buf + BIG - 256);
    out_len = ROOT_LEN + pl + cap_len - ROOT_LEN;
    if (out_len > BIG - 1) return refuse("the capsule would be larger than 1,048,575 bytes");
    k = 0;
    while (k < ROOT_LEN) {
        out_buf[k] = cap_buf[k];
        k++;
    }
    k = 0;
    while (k < pl) {
        out_buf[ROOT_LEN + k] = cap_buf[BIG - 256 + k];
        k++;
    }
    k = ROOT_LEN;
    while (k < cap_len) {
        out_buf[pl + k] = cap_buf[k];
        k++;
    }
    /* the CHAIN line, built before anything is written */
    k = 0;
    while (k < 8) {
        cl[k] = eight(n)[k];
        k++;
    }
    cl[8] = 32;
    sha_hex(out_buf, out_len);
    k = 0;
    while (k < 64) {
        cl[9 + k] = hex[k];
        k++;
    }
    cl[73] = 32;
    if (n == 1) {
        cl[74] = 'n';
        cl[75] = 'o';
        cl[76] = 'n';
        cl[77] = 'e';
        cl_len = 78;
    } else {
        sha_hex(prev_line, prev_line_len);
        k = 0;
        while (k < 64) {
            cl[74 + k] = hex[k];
            k++;
        }
        cl_len = 138;
    }
    cl[cl_len] = 10;
    make_path(n);
    fd = sys_open(path, 193, 420);
    if (fd < 0) return refuse("the capsule file exists or cannot be made");
    if (!emit(fd, out_buf, out_len)) {
        sys_close(fd);
        return refuse("the write of the capsule file did not finish");
    }
    if (sys_close(fd) < 0) return refuse("closing the capsule file failed");
    make_path(0);
    fd = sys_open(path, 1089, 420);
    if (fd < 0) return refuse("the capsule file was written but CHAIN.txt cannot be opened");
    if (!emit(fd, cl, cl_len + 1)) {
        sys_close(fd);
        return refuse("the capsule file was written but the CHAIN line did not finish");
    }
    if (sys_close(fd) < 0) return refuse("closing CHAIN.txt failed");
    tell("sealed ");
    k = 0;
    while (k < 73) {
        nbuf[0] = cl[k];
        emit(1, nbuf, 1);
        k++;
    }
    tell("\n");
    return 0;
}

long do_copy(void)
{
    long r;
    long n;
    long k;
    long fd;
    r = walk();
    if (r == -1) return refuse("the store has no CHAIN.txt");
    if (r == 1) return refuse_line("the store does not verify");
    n = 0;
    k = 0;
    while (nbuf[k]) {
        n = n * 10 + nbuf[k] - '0';
        k++;
    }
    if (n > chain_count) return refuse("the store has no capsule with that number");
    make_path(n);
    cap_len = read_whole(path, cap_buf, BIG);
    if (cap_len < 0) return refuse("cannot read the capsule file");
    fd = sys_open(out_path, 193, 420);
    if (fd < 0) return refuse("the output file exists or cannot be made");
    if (!emit(fd, cap_buf, cap_len)) {
        sys_close(fd);
        return refuse("the write of the copy did not finish");
    }
    if (sys_close(fd) < 0) return refuse("closing the copy failed");
    return 0;
}

int main(void)
{
    long argc;
    long n;
    long k;
    long v;
    argc = kct_argc();
    if (argc < 2) return usage();
    if (get_arg(1, cmd, 16) <= 0) return usage();
    if (argc >= 3) {
        n = get_arg(2, store, STORE_CAP);
        if (n == 0) return usage();
        if (n < 0) return refuse("the store path is longer than 2,999 bytes");
    }
    if (same(cmd, "seal")) {
        if (argc != 4) return usage();
        n = get_arg(3, draft_path, PATH_CAP);
        if (n <= 0) return usage();
        return do_seal();
    }
    if (same(cmd, "verify")) {
        if (argc != 3) return usage();
        return do_verify();
    }
    if (same(cmd, "copy")) {
        if (argc != 5) return usage();
        n = get_arg(3, nbuf, 32);
        if (n <= 0 || n > 8) return usage();
        k = 0;
        v = 0;
        while (k < n) {
            if (nbuf[k] < '0' || nbuf[k] > '9') return usage();
            v = v * 10 + nbuf[k] - '0';
            k++;
        }
        if (v == 0) return usage();
        if (get_arg(4, out_path, PATH_CAP) <= 0) return usage();
        return do_copy();
    }
    return usage();
}
