/* kct_recall - brick 2 of kct/team/WO_SHAKTI_LOOP_BRICKS_1.txt (recall by her words).
 * Run from the Eden root.
 *
 *   kct_recall <store> <words file> <N> <out>
 *
 * First reads the words file: one word a line, each line 1-255 bytes, every
 * byte 33-126, every line ended by byte 10, the file at most 65,536 bytes. A
 * word listed twice counts once; at most 1,024 distinct words. An empty file
 * (0 bytes) is 0 words.
 * Then walks the whole store with brick 1's own checks (the walk below is
 * brick 1's code, handin/brick1_brick1/kct_capsule.c): every CHAIN line, every
 * capsule's fingerprint, prev line and one shape. Any failure: refused, no out
 * file. No CHAIN.txt: refused. An empty CHAIN.txt: a store of 0.
 * While it walks, it scores each capsule that has checked out. A capsule's
 * SCORE = the number of distinct listed words that appear as whole words in
 * its values. Values are every value="..." after the prev line (the prev
 * line brick 1 adds is not her words); names and refs never score. A value
 * is decoded (&amp; &lt; &gt; &quot;) and split on byte 32 only; a word
 * matches a piece byte for byte (Red is not red).
 * Then writes <out> (created new, flags 193: refused if it exists):
 *   <item name="recall">
 *     <item name="1" ref="/store/capsule_00000005">
 *       <item name="score" value="4"/>
 *     </item>
 *   </item>
 * the N best capsules, highest score first, a tie to the lower capsule
 * number, score 0 never listed. Prints "listed <k> of <count>".
 * The readings marked PROPOSED in PREDICT.txt are the team's to change.
 *
 * KNOWN LIMIT (brick 1's): a store with its last CHAIN line and last capsule
 * taken off still walks clean; recall lists what is left.
 * Exit codes: 0 ok, 1 refused (reason on standard error), 2 usage.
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
#define WORDS_CAP 65537
#define WORD_MAX 1024
#define SCORE_CAP 1025
#define TOK_CAP 256
#define NODE_CAP 1000000

char cap_buf[BIG];
char out_buf[BIG];
char names[BIG];
char chunk[CHUNK];
char cl[LINE_CAP];
char prev_line[LINE_CAP];
char prev_cap_hex[72];
char hex[72];
char sha_bin[40];
char store[STORE_CAP];
char words_path[PATH_CAP];
char out_path[PATH_CAP];
char path[PATH_CAP];
char nbuf[32];
char num_text[32];
char num_rev[32];
char eight_text[16];
long mark[MARK_CAP];
long names_end;
long cap_len;
long cl_len;
long prev_line_len;
long chain_count;
long fail_line;
char *why;

char wbuf[WORDS_CAP];
long wstart[WORD_MAX];
long wlen[WORD_MAX];
long seen_at[WORD_MAX];
long nwords;
char tok[TOK_CAP];
long tok_len;
long head[SCORE_CAP];
long tail[SCORE_CAP];
long node_cap[NODE_CAP];
long node_next[NODE_CAP];
long node_count;
long over_cap;
long out_ok;

long length(char *s)
{
    long n;
    n = 0;
    while (s[n]) n++;
    return n;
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
    say("kct_recall: refused: ");
    say(reason);
    say("\n");
    return 1;
}

long refuse_line(char *what)
{
    say("kct_recall: refused: ");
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
    say("usage: kct_recall <store> <words file> <N> <out>\n");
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
 * number (first_line counts the line at body) with why set. (brick 1's) */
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

/* tok[0..tok_len) against the words: 1 if it is a listed word not yet seen in capsule i */
long match_token(long i)
{
    long w;
    long k;
    if (tok_len == 0 || tok_len > TOK_CAP - 1) return 0;
    w = 0;
    while (w < nwords) {
        if (wlen[w] == tok_len && wbuf[wstart[w]] == tok[0]) {
            k = 1;
            while (k < tok_len && wbuf[wstart[w] + k] == tok[k]) k++;
            if (k == tok_len) {
                if (seen_at[w] == i) return 0;
                seen_at[w] = i;
                return 1;
            }
        }
        w++;
    }
    return 0;
}

/* the value starting at cap_buf[q], up to its closing quote: decoded, split on
 * byte 32, each piece matched. Returns the new distinct words it adds. */
long score_value(long i, long q, long e)
{
    long sc;
    long c;
    sc = 0;
    tok_len = 0;
    while (q < e) {
        c = cap_buf[q];
        if (c == 34) break;
        if (c == 38) {
            if (starts(cap_buf, q, e, "&amp;")) {
                c = 38;
                q += 5;
            } else if (starts(cap_buf, q, e, "&lt;")) {
                c = 60;
                q += 4;
            } else if (starts(cap_buf, q, e, "&gt;")) {
                c = 62;
                q += 4;
            } else {
                c = 34;
                q += 6;
            }
        } else {
            q++;
        }
        if (c == 32) {
            sc += match_token(i);
            tok_len = 0;
        } else {
            if (tok_len < TOK_CAP) tok[tok_len] = c;
            tok_len++;
        }
    }
    sc += match_token(i);
    return sc;
}

/* capsule i, already checked whole, is in cap_buf; its body starts at body
 * (after the prev line). Scores it and files it under its score. */
long score_cap(long i, long body)
{
    long p;
    long e;
    long q;
    long sc;
    p = body;
    sc = 0;
    while (p < cap_len) {
        e = p;
        while (e < cap_len && cap_buf[e] != 10) e++;
        while (p < e && cap_buf[p] == 32) p++;
        if (starts(cap_buf, p, e, "<item name=\"")) {
            q = p + 12;
            while (q < e && cap_buf[q] != 34) q++;
            q++;
            if (starts(cap_buf, q, e, " value=\"")) sc += score_value(i, q + 8, e);
        }
        p = e + 1;
    }
    if (sc == 0) return 0;
    if (node_count >= NODE_CAP) {
        over_cap = 1;
        return 0;
    }
    node_cap[node_count] = i;
    node_next[node_count] = 0;
    if (tail[sc] == 0) head[sc] = node_count + 1;
    else node_next[tail[sc] - 1] = node_count + 1;
    tail[sc] = node_count + 1;
    node_count++;
    return 0;
}

/* line i of CHAIN.txt is in cl[0..cl_len); 0 if it holds, else 1 with why set.
 * brick 1's check, with the one call to score_cap added at its end. */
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
    score_cap(i, ROOT_LEN + pl);
    return 0;
}

/* walks the whole store. 0 all holds (chain_count set), 1 a line fails
 * (fail_line, why set), -1 no CHAIN.txt. (brick 1's) */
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

long refuse_words(long line, char *reason)
{
    say("kct_recall: refused: the words file, line ");
    say(num(line));
    say(": ");
    say(reason);
    say("\n");
    return 1;
}

/* reads and checks the words file; 0 ok (nwords set), 1 refused */
long load_words(void)
{
    long n;
    long p;
    long e;
    long k;
    long w;
    long line;
    long dup;
    nwords = 0;
    n = read_whole(words_path, wbuf, WORDS_CAP);
    if (n == -1) return refuse("cannot read the words file");
    if (n == -2) return refuse("the words file is larger than 65,536 bytes");
    if (n == 0) return 0;
    if (wbuf[n - 1] != 10) return refuse("the words file does not end with byte 10");
    p = 0;
    line = 1;
    while (p < n) {
        e = p;
        while (wbuf[e] != 10) e++;
        if (e == p) return refuse_words(line, "a blank line");
        if (e - p > TOK_CAP - 1) return refuse_words(line, "longer than 255 bytes");
        k = p;
        while (k < e) {
            if (wbuf[k] < 33 || wbuf[k] > 126) {
                return refuse_words(line, "a byte outside 33-126 (a space, a tab, or not 7-bit)");
            }
            k++;
        }
        dup = 0;
        w = 0;
        while (w < nwords && !dup) {
            if (wlen[w] == e - p) {
                k = 0;
                while (k < e - p && wbuf[wstart[w] + k] == wbuf[p + k]) k++;
                if (k == e - p) dup = 1;
            }
            w++;
        }
        if (!dup) {
            if (nwords >= WORD_MAX) return refuse_words(line, "more than 1,024 distinct words");
            wstart[nwords] = p;
            wlen[nwords] = e - p;
            seen_at[nwords] = 0;
            nwords++;
        }
        p = e + 1;
        line++;
    }
    return 0;
}

long put(long fd, char *s)
{
    if (out_ok && !emit(fd, s, length(s))) out_ok = 0;
    return 0;
}

long do_recall(long want)
{
    long r;
    long fd;
    long s;
    long node;
    long listed;
    if (load_words()) return 1;
    r = walk();
    if (r == -1) return refuse("the store has no CHAIN.txt");
    if (r == 1) return refuse_line("the store does not verify");
    if (over_cap) return refuse("more than 1,000,000 capsules have a score");
    fd = sys_open(out_path, 193, 420);
    if (fd < 0) return refuse("the output file exists or cannot be made");
    out_ok = 1;
    put(fd, "<item name=\"recall\">\n");
    listed = 0;
    s = SCORE_CAP - 1;
    while (s >= 1 && listed < want) {
        node = head[s];
        while (node != 0 && listed < want) {
            listed++;
            put(fd, "  <item name=\"");
            put(fd, num(listed));
            put(fd, "\" ref=\"/store/capsule_");
            put(fd, eight(node_cap[node - 1]));
            put(fd, "\">\n    <item name=\"score\" value=\"");
            put(fd, num(s));
            put(fd, "\"/>\n  </item>\n");
            node = node_next[node - 1];
        }
        s--;
    }
    put(fd, "</item>\n");
    if (!out_ok) {
        sys_close(fd);
        return refuse("the write of the output file did not finish");
    }
    if (sys_close(fd) < 0) return refuse("closing the output file failed");
    tell("listed ");
    tell(num(listed));
    tell(" of ");
    tell(num(chain_count));
    tell("\n");
    return 0;
}

int main(void)
{
    long argc;
    long n;
    long k;
    long v;
    argc = kct_argc();
    if (argc != 5) return usage();
    n = get_arg(1, store, STORE_CAP);
    if (n == 0) return usage();
    if (n < 0) return refuse("the store path is longer than 2,999 bytes");
    if (get_arg(2, words_path, PATH_CAP) <= 0) return usage();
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
    return do_recall(v);
}
