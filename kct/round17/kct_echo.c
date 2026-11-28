/*
TOOL        kct_echo v1 with Astra's ADDENDUM 1
MEANING     GNU coreutils 9.4 echo over atoms - Astra's contract, task 16-C
            (kct/receipts/astra_round17/Astra_R28_16C_Echo_Contract.txt) and her
            ruling on finding E1 (Astra_R29_17C_Echo_E1_Addendum.txt: with escapes
            on, \1 to \7 start an octal byte of up to three digits in all);
            written by the captain after her tables were frozen; judged by those
            tables (kct/round17/ECHO_JUDGE.sh) and by GNU 9.4's own echo
ATOMS       kct_argc, kct_arg (Gemini, round 15, approved); kct_write v2 (Gemini, round 7)
INPUTS      the process arguments from slot 1 on; nothing from stdin
OUTPUT      fd 1: the operands, one space between them, escapes decoded when on,
            then one LF unless -n or \c
STATUS      0 done; 1 a negative argument result, a permanent write error, or a
            write that makes no progress
OPTIONS     each leading token of '-' and one or more of n e E, validated whole
            before any letter applies, letters left to right: n no final LF,
            e escapes on, E escapes off. "", "-", "--" or any other token ends
            the options and is the first operand
WRITES      kept in ECHO_OUT_CAP bytes, drained to fd 1: positive short writes
            advance, raw EINTR (-4) is retried; nothing due - nothing written
*/
#define ECHO_ARG_CAP 131072
#define ECHO_OUT_CAP 65536
char echo_arg[ECHO_ARG_CAP];
char echo_out[ECHO_OUT_CAP];
long echo_outn;

/* drain echo_out[0, echo_outn) to fd 1: 0 done, 1 failed */
long echo_flush(void)
{
    struct kct_obj h;
    unsigned long offset;
    long sent;
    h.base = echo_out;
    h.cap = ECHO_OUT_CAP;
    offset = 0;
    while (offset < (unsigned long)echo_outn) {
        sent = kct_write(1, &h, offset, (unsigned long)echo_outn - offset);
        if (sent == -4) continue;
        if (sent <= 0) return 1;
        offset += (unsigned long)sent;
    }
    echo_outn = 0;
    return 0;
}

/* one byte due: 0 kept, 1 a write failed */
long echo_put(long c)
{
    if (echo_outn == ECHO_OUT_CAP) {
        if (echo_flush() != 0) return 1;
    }
    echo_out[echo_outn] = c;
    echo_outn += 1;
    return 0;
}

/* the value of a hex digit (0-9 a-f A-F), or -1 */
long echo_hex(long c)
{
    if (c >= 48 && c <= 57) return c - 48;
    if (c >= 97 && c <= 102) return c - 87;
    if (c >= 65 && c <= 70) return c - 55;
    return -1;
}

/* the operand echo_arg[0, n) with escapes decoded: 0 done, 1 a write failed,
   2 a backslash-c - all output ends */
long echo_decode(long n)
{
    long j;
    long c;
    long k;
    j = 0;
    while (j < n) {
        c = echo_arg[j] & 255;
        j += 1;
        if (c == 92 && j < n) {
            c = echo_arg[j] & 255;
            j += 1;
            if (c == 99) return 2;
            if (c == 120) {
                if (j < n && echo_hex(echo_arg[j] & 255) >= 0) {
                    c = echo_hex(echo_arg[j] & 255);
                    j += 1;
                    if (j < n && echo_hex(echo_arg[j] & 255) >= 0) {
                        c = c * 16 + echo_hex(echo_arg[j] & 255);
                        j += 1;
                    }
                } else {
                    if (echo_put(92) != 0) return 1;
                }
            } else if (c == 48) {
                c = 0;
                k = 0;
                while (k < 3 && j < n && (echo_arg[j] & 255) >= 48 && (echo_arg[j] & 255) <= 55) {
                    c = c * 8 + (echo_arg[j] & 255) - 48;
                    j += 1;
                    k += 1;
                }
                c = c & 255;
            } else if (c >= 49 && c <= 55) {
                c = c - 48;
                k = 0;
                while (k < 2 && j < n && (echo_arg[j] & 255) >= 48 && (echo_arg[j] & 255) <= 55) {
                    c = c * 8 + (echo_arg[j] & 255) - 48;
                    j += 1;
                    k += 1;
                }
                c = c & 255;
            } else if (c == 97) {
                c = 7;
            } else if (c == 98) {
                c = 8;
            } else if (c == 101) {
                c = 27;
            } else if (c == 102) {
                c = 12;
            } else if (c == 110) {
                c = 10;
            } else if (c == 114) {
                c = 13;
            } else if (c == 116) {
                c = 9;
            } else if (c == 118) {
                c = 11;
            } else if (c != 92) {
                if (echo_put(92) != 0) return 1;
            }
        }
        if (echo_put(c) != 0) return 1;
    }
    return 0;
}

long main(void)
{
    struct kct_obj h;
    long argc;
    long i;
    long first;
    long n;
    long j;
    long c;
    long ok;
    long nl;
    long esc;
    long r;
    h.base = echo_arg;
    h.cap = ECHO_ARG_CAP;
    echo_outn = 0;
    nl = 1;
    esc = 0;
    argc = kct_argc();
    i = 1;
    while (i < argc) {
        n = kct_arg(i, &h);
        if (n < 0) return 1;
        if (n < 2) break;
        if ((echo_arg[0] & 255) != 45) break;
        ok = 1;
        j = 1;
        while (j < n) {
            c = echo_arg[j] & 255;
            if (c != 110 && c != 101 && c != 69) ok = 0;
            j += 1;
        }
        if (ok == 0) break;
        j = 1;
        while (j < n) {
            c = echo_arg[j] & 255;
            if (c == 110) nl = 0;
            if (c == 101) esc = 1;
            if (c == 69) esc = 0;
            j += 1;
        }
        i += 1;
    }
    first = i;
    while (i < argc) {
        n = kct_arg(i, &h);
        if (n < 0) return 1;
        if (i > first) {
            if (echo_put(32) != 0) return 1;
        }
        if (esc == 0) {
            j = 0;
            while (j < n) {
                if (echo_put(echo_arg[j] & 255) != 0) return 1;
                j += 1;
            }
        } else {
            r = echo_decode(n);
            if (r == 1) return 1;
            if (r == 2) return echo_flush();
        }
        i += 1;
    }
    if (nl) {
        if (echo_put(10) != 0) return 1;
    }
    return echo_flush();
}
