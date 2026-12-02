/* kct_mathcheck - brick 4 of kct/team/WO_SHAKTI_LOOP_BRICKS_1.txt (the check).
 * Run from the Eden root.
 *
 *   kct_mathcheck <sentence>
 *
 * The sentence is "a op b = c" or "a op b = ?", one space between the parts,
 * op one of + - * /. a and b are whole numbers written as plain digits with
 * no sign and no leading zero ("0" itself is fine), at most 9 digits.
 * c may start with "-" (negative answers are allowed), then plain digits with
 * no leading zero, at most 18 digits; "-0" is not a number here.
 * 9 and 18 digits keep every sum, difference and product inside a long:
 * 999999999 * 999999999 = 999999998000000001 < 9223372036854775807.
 *
 * Division only when exact: b = 0, or a / b with a remainder, is exit 2.
 *
 * Standard output: the computed answer and byte 10, for exits 0, 1 and 3.
 * Exit 2 prints nothing on standard output; the reason goes to standard error.
 * Exit codes: 0 c is right, 1 c is wrong, 2 not such a sentence (or usage),
 * 3 the sentence asked "?" (answer printed).
 * The checker never reads counts: a check stands whatever the counts say.
 */
struct kct_obj { char *base; long cap; };
long sys_write(long fd, char *buf, long n);
#include "kct_argc.c"
#include "kct_arg.c"

char text[4096];
char out[24];
char digits_rev[24];
long pos;
long num;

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

long usage(void)
{
    say("usage: kct_mathcheck \"a op b = c\"   or   kct_mathcheck \"a op b = ?\"\n");
    return 2;
}

long not_such(char *why)
{
    say("kct_mathcheck: not such a sentence: ");
    say(why);
    say("\n");
    return 2;
}

/* copies argument 1 into text; returns its length, or below 0 if too long */
long get_sentence(void)
{
    struct kct_obj t;
    t.base = text;
    t.cap = 4096;
    return kct_arg(1, &t);
}

/* reads plain digits at text[pos]: no leading zero, 1 to most digits.
 * On success sets num, moves pos past them, returns 1; else returns 0. */
long read_digits(long most)
{
    long n;
    long v;
    n = 0;
    v = 0;
    while (text[pos + n] >= '0' && text[pos + n] <= '9') {
        n++;
        if (n > most) return 0;
        v = v * 10 + (text[pos + n - 1] - '0');
    }
    if (n == 0) return 0;
    if (n > 1 && text[pos] == '0') return 0;
    num = v;
    pos += n;
    return 1;
}

long expect(long c)
{
    if (text[pos] != c) return 0;
    pos++;
    return 1;
}

long print_answer(long v)
{
    long n;
    long i;
    long neg;
    neg = 0;
    if (v < 0) {
        neg = 1;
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
    i = 0;
    if (neg) {
        out[0] = '-';
        i = 1;
    }
    while (n > 0) {
        n--;
        out[i] = digits_rev[n];
        i++;
    }
    out[i] = 10;
    i++;
    return emit(1, out, i);
}

int main(void)
{
    long n;
    long a;
    long b;
    long c;
    long op;
    long ask;
    long neg;
    long r;
    if (kct_argc() != 2) return usage();
    n = get_sentence();
    if (n < 0) return not_such("the sentence is 4,096 bytes or longer");
    if (n == 0) return not_such("the sentence is empty");
    pos = 0;
    if (!read_digits(9)) return not_such("a must be plain digits, no leading zero, at most 9");
    a = num;
    if (!expect(' ')) return not_such("one space must follow a");
    op = text[pos];
    if (op != '+' && op != '-' && op != '*' && op != '/') return not_such("op must be + - * or /");
    pos++;
    if (!expect(' ')) return not_such("one space must follow op");
    if (!read_digits(9)) return not_such("b must be plain digits, no leading zero, at most 9");
    b = num;
    if (!expect(' ')) return not_such("one space must follow b");
    if (!expect('=')) return not_such("= must follow b");
    if (!expect(' ')) return not_such("one space must follow =");
    ask = 0;
    c = 0;
    if (text[pos] == '?') {
        ask = 1;
        pos++;
    } else {
        neg = 0;
        if (text[pos] == '-') {
            neg = 1;
            pos++;
        }
        if (!read_digits(18)) return not_such("c must be ? or plain digits, no leading zero, at most 18");
        c = num;
        if (neg) {
            if (c == 0) return not_such("-0 is not a number here");
            c = 0 - c;
        }
    }
    if (text[pos] != 0) return not_such("nothing may follow c");
    if (op == '+') r = a + b;
    if (op == '-') r = a - b;
    if (op == '*') r = a * b;
    if (op == '/') {
        if (b == 0) return not_such("division by 0");
        if (a % b != 0) return not_such("division is only for exact answers");
        r = a / b;
    }
    if (!print_answer(r)) return not_such("the answer could not be written");
    if (ask) return 3;
    if (c == r) return 0;
    return 1;
}
