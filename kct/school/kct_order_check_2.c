/* Ordered step files. Input positions are byte offsets into one frozen
 * buffer. A record can see only earlier IDs. Error counts describe rows,
 * so repeating both an ID and its addition counts as one duplicate.
 */
struct kct_obj {
    char *base;
    long cap;
};
long sys_open(char *path, long flags, long mode);
long sys_read(long fd, char *buf, long n);
long sys_write(long fd, char *buf, long n);
long sys_close(long fd);
#include "kct_argc.c"
#include "kct_arg.c"

#define CAP 1048575
#define ROW_CAP 65536
/* One extra byte distinguishes an exact fit from an oversized file. */
char input[1048576];
char path[4096];
long size;
long pos;
long report_fd;
long write_failed;
long defined;
long references;
long roots;
long out_of_order;
long duplicates;
long adds_not_one;
long malformed;
long ids[ROW_CAP];
long id_lengths[ROW_CAP];
long additions[ROW_CAP];
long add_lengths[ROW_CAP];
long start;
long length;

long read_input(void)
{
    long fd;
    long got;
    fd = sys_open(path, O_RDONLY, 0);
    if (fd < 0) return 0;
    while (size <= CAP) {
        got = sys_read(fd, input + size, CAP + 1 - size);
        if (got <= 0) {
            if (sys_close(fd) < 0) return 0;
            return got == 0;
        }
        size = size + got;
    }
    sys_close(fd);
    return 0;
}

long emit(char *s, long n)
{
    long k;
    while (n > 0 && !write_failed) {
        k = sys_write(report_fd, s, n);
        if (k <= 0) write_failed = 1;
        else {
            s = s + k;
            n = n - k;
        }
    }
    return 0;
}

long word(char *s)
{
    long n;
    n = 0;
    while (s[n]) n++;
    return emit(s, n);
}

long count_line(char *label, long value)
{
    char digits[24];
    long i;
    word(label);
    word(" ");
    i = 24;
    while (1) {
        i--;
        digits[i] = 48 + value % 10;
        value = value / 10;
        if (!value) break;
    }
    emit(digits + i, 24 - i);
    return word("\n");
}

long at(char *s)
{
    long i;
    i = 0;
    while (s[i]) {
        if (pos + i >= size || input[pos + i] != s[i]) return 0;
        i++;
    }
    return i;
}

long take(char *s)
{
    long n;
    n = at(s);
    pos = pos + n;
    return n;
}

long space(long c)
{
    return c == 32 || c == 9 || c == 10 || c == 13;
}

long skip_space(void)
{
    while (pos < size && space(input[pos])) pos++;
    return 0;
}

long entity_start(void)
{
    if (!at("<entity")) return 0;
    return space(input[pos + 7]) || input[pos + 7] == '>';
}

long read_id(void)
{
    long i;
    if (!take("<entity")) return 0;
    skip_space();
    if (!take("id=\"")) return 0;
    start = pos;
    if (input[pos] < 'A' || input[pos] > 'Z') return 0;
    pos++;
    i = pos;
    while (input[pos] >= '0' && input[pos] <= '9') pos++;
    length = pos - start;
    if (pos == i || !take("\"")) return 0;
    skip_space();
    return take(">");
}

/* Decode the five named XML escapes in place, preserving read offsets.
 * Trim field-edge whitespace. The report prints the decoded field.
 */
long field_text(char *end)
{
    long w;
    long ch;
    long ok;
    ok = 1;
    skip_space();
    start = pos;
    w = pos;
    while (pos < size && input[pos] != '<') {
        ch = input[pos];
        if (ch == '&') {
            if (take("&amp;")) ch = 38;
            else if (take("&lt;")) ch = 60;
            else if (take("&gt;")) ch = 62;
            else if (take("&quot;")) ch = 34;
            else if (take("&apos;")) ch = 39;
            else {
                pos++;
                ok = 0;
            }
        } else pos++;
        if ((ch < 32 && !space(ch)) || ch > 126) ok = 0;
        input[w] = ch;
        w++;
    }
    while (w > start && space(input[w - 1])) w--;
    length = w - start;
    if (!take(end)) ok = 0;
    return ok;
}

long seen(long *offsets, long *lengths, long off, long n)
{
    long row;
    long i;
    if (!n) return 0;
    row = 0;
    while (row < defined) {
        if (lengths[row] == n) {
            i = 0;
            while (i < n && input[offsets[row] + i] == input[off + i]) i++;
            if (i == n) return 1;
        }
        row++;
    }
    return 0;
}

long record(void)
{
    long bad;
    long names;
    long parents;
    long parent;
    long parent_length;
    long adds;
    long missing_parent;
    bad = 0;
    names = 0;
    parents = 0;
    parent = 0;
    parent_length = 0;
    adds = 0;
    missing_parent = 0;
    if (read_id()) {
        ids[defined] = start;
        id_lengths[defined] = length;
    } else bad = 1;
    while (pos < size) {
        skip_space();
        if (at("</entity>") || entity_start() || pos == size) break;
        if (take("<name>")) {
            if (names || parents || adds) bad = 1;
            names++;
            if (!field_text("</name>") || !length) bad = 1;
        } else if (take("<from>")) {
            if (!names || parents || adds) bad = 1;
            parents++;
            references++;
            if (!field_text("</from>") || !length) bad = 1;
            parent = start;
            parent_length = length;
            if (!seen(ids, id_lengths, parent, parent_length)) missing_parent++;
        } else if (take("<adds>")) {
            if (!names) bad = 1;
            adds++;
            if (!field_text("</adds>")) bad = 1;
            if (adds == 1) {
                additions[defined] = start;
                add_lengths[defined] = length;
            }
        } else {
            bad = 1;
            pos++;
        }
    }
    if (!take("</entity>") || names != 1) bad = 1;
    if (!parents) roots++;
    out_of_order = out_of_order + missing_parent;
    if (adds != 1 || !add_lengths[defined]) adds_not_one++;
    if (seen(ids, id_lengths, ids[defined], id_lengths[defined]) ||
        seen(additions, add_lengths, additions[defined], add_lengths[defined])) duplicates++;
    malformed = malformed + bad;
    word("id=");
    emit(input + ids[defined], id_lengths[defined]);
    word(" from=");
    if (!parents) word("-");
    else emit(input + parent, parent_length);
    word(" adds=");
    emit(input + additions[defined], add_lengths[defined]);
    word("\n");
    defined++;
    return 0;
}

long check_step(void)
{
    skip_space();
    while (pos < size) {
        if (entity_start()) {
            if (defined == ROW_CAP) {
                return 0;
            }
            record();
        } else {
            malformed++;
            pos++;
            while (pos < size && !entity_start()) pos++;
        }
        skip_space();
    }
    return 1;
}

int main(void)
{
    struct kct_obj arg;
    long status;
    long last;
    long i;
    last = kct_argc() - 1;
    if (last < 2) return 2;
    arg.base = path;
    arg.cap = 4096;
    if (kct_arg(1, &arg) <= 0 || !read_input()) return 2;
    if (kct_arg(last, &arg) <= 0) return 2;
    report_fd = sys_open(path, O_WRONLY | O_CREAT | O_EXCL, 420);
    if (report_fd < 0) return 2;
    i = 1;
    while (1) {
        if (!check_step()) {
            sys_close(report_fd);
            return 2;
        }
        i++;
        if (i == last) break;
        if (kct_arg(i, &arg) <= 0 || !read_input()) {
            sys_close(report_fd);
            return 2;
        }
    }
    count_line("DEFINED", defined);
    count_line("REFERENCES", references);
    count_line("ROOTS", roots);
    count_line("OUT_OF_ORDER", out_of_order);
    count_line("DUPLICATES", duplicates);
    count_line("ADDS_NOT_ONE", adds_not_one);
    count_line("MALFORMED", malformed);
    status = roots != 1 || out_of_order || duplicates || adds_not_one || malformed;
    if (sys_close(report_fd) < 0 || write_failed) return 2;
    return status;
}
