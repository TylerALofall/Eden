/*
TOOL        kct_split v1 - the gauntlet's cutter (plan step P3, the first cut)
MEANING     kct/gauntlet/GAUNTLET_DESIGN_NOTE_1.txt sections 2 and 3.6: cut one C
            file into records that tile it byte for byte - the pieces (FUNC,
            MACRO, TYPE, DECL, DATA, MCALL, OPEN) and the text between them (SPACE,
            COND, INCLUDE, DIRECTIVE, GARBAGE, STRAY). It decides nothing about
            any piece: KCT does.
READS       fd 0 only - the file as it is
WRITES      fd 1 only - one line per record, then one TOTAL line
LINES       <n> <KIND> <offset> <length> <first line> <last line>
            a piece adds: | name <name> | defines <names> | uses <names>
            | gate <words> | cond <L<line>.<branch> ...>     ("-" when empty)
STATUS      0 written, its last line TOTAL; 1 the input is SP_IN_MAX bytes or
            more, or could not be read; 2 the conditional lines do not balance;
            3 a table is full; 4 a write failed. A reader takes the index only
            with its TOTAL line and exit 0.
RUN         kct_split < file.c > index.txt
BUILT FROM  kct/receipts/astra_round5/tools/head.c, kct/slice2/part_a_v2/kct_read.c,
            kct/slice2/part_a_v2/kct_write.c and this file, joined, through
            kct_cc stage 1.5, m0 and hex2 - the A-21 subset: no switch, no ?:,
            no do, no static, no recursion (A-8).
*/

#define SP_IN_CAP 1048576
#define SP_IN_MAX 1048560
#define SP_TK_CAP 262144
#define SP_GR_CAP 65536
#define SP_NEST 1024
#define SP_PC_CAP 131072
#define SP_OUT_CAP 1048576
#define SP_OUT_HIGH 1040000
#define SP_HS 16384
#define SP_HS_MASK 16383
#define SP_LIST 16384

#define CH_TAB 9
#define CH_NL 10
#define CH_VT 11
#define CH_FF 12
#define CH_CR 13
#define CH_SP 32
#define CH_BANG 33
#define CH_DQ 34
#define CH_HASH 35
#define CH_DOLLAR 36
#define CH_PCT 37
#define CH_AMP 38
#define CH_SQ 39
#define CH_LP 40
#define CH_RP 41
#define CH_STAR 42
#define CH_PLUS 43
#define CH_COMMA 44
#define CH_MINUS 45
#define CH_DOT 46
#define CH_SLASH 47
#define CH_COLON 58
#define CH_SEMI 59
#define CH_LT 60
#define CH_EQ 61
#define CH_GT 62
#define CH_QM 63
#define CH_LB 91
#define CH_BSL 92
#define CH_RB 93
#define CH_CARET 94
#define CH_US 95
#define CH_LC 123
#define CH_BAR 124
#define CH_RC 125

#define TK_IDENT 1
#define TK_NUM 2
#define TK_STR 3
#define TK_CHR 4
#define TK_PUNCT 5
#define TK_DIR 6

#define DR_IF 1
#define DR_ELIF 2
#define DR_ELSE 3
#define DR_ENDIF 4
#define DR_DEFINE 5
#define DR_INCLUDE 6
#define DR_OTHER 7

#define PU_OP2 300
#define PU_CMPD 301
#define PU_ARROW 302

#define KD_FUNC 1
#define KD_MACRO 2
#define KD_TYPE 3
#define KD_DECL 4
#define KD_DATA 5
#define KD_OPEN 6
#define KD_STRAY 7
#define KD_CODE 8
#define KD_MCALL 9
#define RK_SPACE 11
#define RK_COND 12
#define RK_INCLUDE 13
#define RK_DIRECTIVE 14
#define RK_GARBAGE 15

#define GT_N 19

char sp_src[SP_IN_CAP];
long sp_n;
char sp_out[SP_OUT_CAP];
long sp_outn;
long sp_err;

long tk_kind[SP_TK_CAP];
long tk_beg[SP_TK_CAP];
long tk_end[SP_TK_CAP];
long tk_sub[SP_TK_CAP];
long tk_aux1[SP_TK_CAP];
long tk_aux2[SP_TK_CAP];
long tk_ex[SP_TK_CAP];
long tk_grp[SP_TK_CAP];
long tk_br[SP_TK_CAP];
long tk_nextdir[SP_TK_CAP];
long tk_pc[SP_TK_CAP];
long tk_line[SP_TK_CAP];
long sp_ntk;

long gr_if[SP_GR_CAP];
long gr_end[SP_GR_CAP];
long gr_hasel[SP_GR_CAP];
long gr_first[SP_GR_CAP];
long gr_fb[SP_GR_CAP];
long gr_fp[SP_GR_CAP];
long gr_fk[SP_GR_CAP];
long gr_uneven[SP_GR_CAP];
long gr_last[SP_GR_CAP];
long gr_nbr[SP_GR_CAP];
long sp_ngr;

long gs_g[SP_NEST];
long gs_cb[SP_NEST];
long gs_cp[SP_NEST];
long gs_ck[SP_NEST];
long gs_br[SP_NEST];

long cs_b[SP_NEST];
long cs_p[SP_NEST];
long cs_k[SP_NEST];
long ce_b[SP_NEST];
long ce_p[SP_NEST];
long ce_k[SP_NEST];
long ce_set[SP_NEST];
long cs_n;
long cv_b;
long cv_p;
long cv_k;

long pc_bt[SP_PC_CAP];
long pc_et[SP_PC_CAP];
long pc_kind[SP_PC_CAP];
long sp_npc;

long hs_on[SP_HS];
long hs_b[SP_HS];
long hs_e[SP_HS];
long hs_tag[SP_HS];
long hs_slots[SP_HS];
long sp_nhs;

long dl_beg[SP_LIST];
long dl_end[SP_LIST];
long dl_tag[SP_LIST];
long sp_ndl;
long ul_beg[SP_LIST];
long ul_end[SP_LIST];
long ul_tag[SP_LIST];
long sp_nul;

long ps_kind;
long ps_bodyt;
long ps_aggt;
long ps_tagkw;
long ps_tagname;
long ps_typedef;
long ps_extern;
long ps_haseq;
long ps_hasp0;
long ps_lastct;
long ps_ncode;
long ps_macro;
long ps_nameb;
long ps_namee;
long ps_nametag;
long ps_gate[GT_N];

long sp_pos;
long sp_lnpos;
long sp_lnnum;
long sp_recno;
long sp_cnt[16];

/* ---------- the first failure is the one reported ---------- */
long sp_fail(long code)
{
    if (sp_err == 0) sp_err = code;
    return code;
}

long sp_at(long i)
{
    if (i < 0) return 0;
    if (i >= sp_n) return 0;
    return sp_src[i] & 255;
}

long sp_isdig(long c)
{
    if (c >= 48) {
        if (c <= 57) return 1;
    }
    return 0;
}

long sp_isid0(long c)
{
    if (c >= 97) {
        if (c <= 122) return 1;
    }
    if (c >= 65) {
        if (c <= 90) return 1;
    }
    if (c == CH_US) return 1;
    if (c == CH_DOLLAR) return 1;
    return 0;
}

long sp_isidc(long c)
{
    if (sp_isid0(c)) return 1;
    return sp_isdig(c);
}

long sp_isspc(long c)
{
    if (c == CH_SP) return 1;
    if (c == CH_TAB) return 1;
    if (c == CH_VT) return 1;
    if (c == CH_FF) return 1;
    if (c == CH_CR) return 1;
    return 0;
}

/* ---------- output: fd 1, through kct_write ---------- */
long sp_flush(void)
{
    struct kct_obj o;
    long k;
    long w;
    o.base = sp_out;
    o.cap = SP_OUT_CAP;
    k = 0;
    while (k < sp_outn) {
        w = kct_write(1, &o, k, sp_outn - k);
        if (w <= 0) {
            sp_outn = 0;
            return sp_fail(4);
        }
        k += w;
    }
    sp_outn = 0;
    return 0;
}

long sp_c(long c)
{
    if (sp_outn >= SP_OUT_HIGH) sp_flush();
    sp_out[sp_outn] = c;
    sp_outn += 1;
    return 0;
}

long sp_s(char *s)
{
    long i;
    i = 0;
    while (s[i] != 0) {
        sp_c(s[i] & 255);
        i += 1;
    }
    return 0;
}

long sp_r(long a, long b)
{
    while (a < b) {
        sp_c(sp_at(a));
        a += 1;
    }
    return 0;
}

long sp_num(long v)
{
    char t[24];
    long k;
    k = 0;
    if (v < 0) {
        sp_c(CH_MINUS);
        v = 0 - v;
    }
    if (v == 0) return sp_c(48);
    while (v > 0) {
        t[k] = 48 + v % 10;
        v = v / 10;
        k += 1;
    }
    while (k > 0) {
        k -= 1;
        sp_c(t[k] & 255);
    }
    return 0;
}

/* ---------- input: fd 0, through kct_read ---------- */
long sp_input(void)
{
    struct kct_obj o;
    long r;
    o.base = sp_src;
    o.cap = SP_IN_CAP;
    sp_n = 0;
    while (1) {
        if (sp_n >= SP_IN_MAX) return sp_fail(1);
        r = kct_read(0, &o, sp_n, SP_IN_MAX - sp_n);
        if (r < 0) return sp_fail(1);
        if (r == 0) return 0;
        sp_n += r;
    }
    return 0;
}

/* ---------- comparing source text ---------- */
long sp_eqs(long b, long e, char *s)
{
    long k;
    k = 0;
    while (s[k] != 0) {
        if (b + k >= e) return 0;
        if (sp_at(b + k) != (s[k] & 255)) return 0;
        k += 1;
    }
    if (b + k != e) return 0;
    return 1;
}

long sp_eqr(long a, long ae, long b, long be)
{
    if (ae - a != be - b) return 0;
    while (a < ae) {
        if (sp_at(a) != sp_at(b)) return 0;
        a += 1;
        b += 1;
    }
    return 1;
}

/* C's 37 keywords (WG14 N1256 6.4.1) */
long sp_kwr(long b, long e)
{
    long n;
    n = e - b;
    if (n < 2) return 0;
    if (n > 10) return 0;
    if (sp_eqs(b, e, "auto")) return 1;
    if (sp_eqs(b, e, "break")) return 1;
    if (sp_eqs(b, e, "case")) return 1;
    if (sp_eqs(b, e, "char")) return 1;
    if (sp_eqs(b, e, "const")) return 1;
    if (sp_eqs(b, e, "continue")) return 1;
    if (sp_eqs(b, e, "default")) return 1;
    if (sp_eqs(b, e, "do")) return 1;
    if (sp_eqs(b, e, "double")) return 1;
    if (sp_eqs(b, e, "else")) return 1;
    if (sp_eqs(b, e, "enum")) return 1;
    if (sp_eqs(b, e, "extern")) return 1;
    if (sp_eqs(b, e, "float")) return 1;
    if (sp_eqs(b, e, "for")) return 1;
    if (sp_eqs(b, e, "goto")) return 1;
    if (sp_eqs(b, e, "if")) return 1;
    if (sp_eqs(b, e, "inline")) return 1;
    if (sp_eqs(b, e, "int")) return 1;
    if (sp_eqs(b, e, "long")) return 1;
    if (sp_eqs(b, e, "register")) return 1;
    if (sp_eqs(b, e, "restrict")) return 1;
    if (sp_eqs(b, e, "return")) return 1;
    if (sp_eqs(b, e, "short")) return 1;
    if (sp_eqs(b, e, "signed")) return 1;
    if (sp_eqs(b, e, "sizeof")) return 1;
    if (sp_eqs(b, e, "static")) return 1;
    if (sp_eqs(b, e, "struct")) return 1;
    if (sp_eqs(b, e, "switch")) return 1;
    if (sp_eqs(b, e, "typedef")) return 1;
    if (sp_eqs(b, e, "union")) return 1;
    if (sp_eqs(b, e, "unsigned")) return 1;
    if (sp_eqs(b, e, "void")) return 1;
    if (sp_eqs(b, e, "volatile")) return 1;
    if (sp_eqs(b, e, "while")) return 1;
    if (sp_eqs(b, e, "_Bool")) return 1;
    if (sp_eqs(b, e, "_Complex")) return 1;
    if (sp_eqs(b, e, "_Imaginary")) return 1;
    return 0;
}

long sp_kwt(long t)
{
    if (t < 0) return 0;
    if (tk_kind[t] != TK_IDENT) return 0;
    return sp_kwr(tk_beg[t], tk_end[t]);
}

/* struct 1, union 2, enum 3 */
long sp_tagt(long t)
{
    if (t < 0) return 0;
    if (tk_kind[t] != TK_IDENT) return 0;
    if (sp_eqs(tk_beg[t], tk_end[t], "struct")) return 1;
    if (sp_eqs(tk_beg[t], tk_end[t], "union")) return 2;
    if (sp_eqs(tk_beg[t], tk_end[t], "enum")) return 3;
    return 0;
}

/* words that take a parenthesis but never name a function */
long sp_attrt(long t)
{
    if (t < 0) return 0;
    if (tk_kind[t] != TK_IDENT) return 0;
    if (sp_eqs(tk_beg[t], tk_end[t], "__attribute__")) return 1;
    if (sp_eqs(tk_beg[t], tk_end[t], "__attribute")) return 1;
    if (sp_eqs(tk_beg[t], tk_end[t], "__asm__")) return 1;
    if (sp_eqs(tk_beg[t], tk_end[t], "__asm")) return 1;
    if (sp_eqs(tk_beg[t], tk_end[t], "asm")) return 1;
    if (sp_eqs(tk_beg[t], tk_end[t], "__declspec")) return 1;
    return 0;
}

long sp_isp(long t, long c)
{
    if (t < 0) return 0;
    if (tk_kind[t] != TK_PUNCT) return 0;
    if (tk_sub[t] == c) return 1;
    return 0;
}

/* ---------- the lexer ---------- */
long sp_skip_block(long i)
{
    long j;
    j = i + 2;
    while (j < sp_n) {
        if (sp_at(j) == CH_STAR) {
            if (sp_at(j + 1) == CH_SLASH) return j + 2;
        }
        j += 1;
    }
    return sp_n;
}

/* to the newline that ends a // comment (not consumed); a spliced newline does not end it */
long sp_skip_line(long i)
{
    long j;
    j = i + 2;
    while (j < sp_n) {
        if (sp_at(j) == CH_NL) return j;
        if (sp_at(j) == CH_BSL) {
            if (sp_at(j + 1) == CH_NL) {
                j += 2;
                continue;
            }
        }
        j += 1;
    }
    return sp_n;
}

/* past the closing quote q; an unclosed one stops at its newline */
long sp_skip_quoted(long i, long q)
{
    long j;
    long c;
    j = i + 1;
    while (j < sp_n) {
        c = sp_at(j);
        if (c == CH_BSL) {
            j += 2;
            continue;
        }
        if (c == q) return j + 1;
        if (c == CH_NL) return j;
        j += 1;
    }
    return sp_n;
}

/* spaces, tabs, block comments and splices inside a directive line */
long sp_skip_hspace(long j)
{
    long c;
    while (j < sp_n) {
        c = sp_at(j);
        if (c == CH_NL) return j;
        if (sp_isspc(c)) {
            j += 1;
            continue;
        }
        if (c == CH_BSL) {
            if (sp_at(j + 1) == CH_NL) {
                j += 2;
                continue;
            }
        }
        if (c == CH_SLASH) {
            if (sp_at(j + 1) == CH_STAR) {
                j = sp_skip_block(j);
                continue;
            }
        }
        return j;
    }
    return j;
}

long sp_ident_end(long j)
{
    while (sp_isidc(sp_at(j))) j += 1;
    return j;
}

/* a pp-number: digits, letters, '_', '.', and e E p P with a sign */
long sp_num_end(long i)
{
    long j;
    long c;
    long d;
    j = i + 1;
    while (j < sp_n) {
        c = sp_at(j);
        if (c == 101 || c == 69 || c == 112 || c == 80) {
            d = sp_at(j + 1);
            if (d == CH_PLUS || d == CH_MINUS) {
                j += 2;
                continue;
            }
        }
        if (sp_isidc(c)) {
            j += 1;
            continue;
        }
        if (c == CH_DOT) {
            j += 1;
            continue;
        }
        return j;
    }
    return j;
}

/* to the newline that ends a directive (not consumed) */
long sp_dir_end(long j)
{
    long c;
    while (j < sp_n) {
        c = sp_at(j);
        if (c == CH_NL) return j;
        if (c == CH_BSL) {
            if (sp_at(j + 1) == CH_NL) {
                j += 2;
                continue;
            }
            j += 1;
            continue;
        }
        if (c == CH_SLASH) {
            if (sp_at(j + 1) == CH_STAR) {
                j = sp_skip_block(j);
                continue;
            }
            if (sp_at(j + 1) == CH_SLASH) return sp_skip_line(j);
        }
        if (c == CH_DQ) {
            j = sp_skip_quoted(j, CH_DQ);
            continue;
        }
        if (c == CH_SQ) {
            j = sp_skip_quoted(j, CH_SQ);
            continue;
        }
        j += 1;
    }
    return sp_n;
}

long sp_dirsub(long b, long e)
{
    if (sp_eqs(b, e, "if")) return DR_IF;
    if (sp_eqs(b, e, "ifdef")) return DR_IF;
    if (sp_eqs(b, e, "ifndef")) return DR_IF;
    if (sp_eqs(b, e, "elif")) return DR_ELIF;
    if (sp_eqs(b, e, "elifdef")) return DR_ELIF;
    if (sp_eqs(b, e, "elifndef")) return DR_ELIF;
    if (sp_eqs(b, e, "else")) return DR_ELSE;
    if (sp_eqs(b, e, "endif")) return DR_ENDIF;
    if (sp_eqs(b, e, "define")) return DR_DEFINE;
    if (sp_eqs(b, e, "include")) return DR_INCLUDE;
    if (sp_eqs(b, e, "include_next")) return DR_INCLUDE;
    if (sp_eqs(b, e, "import")) return DR_INCLUDE;
    return DR_OTHER;
}

long sp_addtok(long kind, long b, long e, long sub)
{
    long t;
    if (sp_ntk >= SP_TK_CAP) {
        sp_fail(3);
        return -1;
    }
    t = sp_ntk;
    sp_ntk += 1;
    tk_kind[t] = kind;
    tk_beg[t] = b;
    tk_end[t] = e;
    tk_sub[t] = sub;
    tk_aux1[t] = -1;
    tk_aux2[t] = -1;
    return t;
}

long sp_lex(void)
{
    long i;
    long c;
    long c2;
    long c3;
    long bol;
    long j;
    long b;
    long e;
    long sub;
    long t;
    i = 0;
    bol = 1;
    sp_ntk = 0;
    while (i < sp_n) {
        if (sp_err != 0) return sp_err;
        c = sp_at(i);
        if (c == CH_NL) {
            i += 1;
            bol = 1;
            continue;
        }
        if (sp_isspc(c)) {
            i += 1;
            continue;
        }
        if (c == CH_BSL) {
            if (sp_at(i + 1) == CH_NL) {
                i += 2;
                continue;
            }
        }
        if (c == CH_SLASH) {
            if (sp_at(i + 1) == CH_STAR) {
                i = sp_skip_block(i);
                continue;
            }
            if (sp_at(i + 1) == CH_SLASH) {
                i = sp_skip_line(i);
                continue;
            }
        }
        if (c == CH_HASH) {
            if (bol) {
                j = sp_skip_hspace(i + 1);
                b = j;
                e = sp_ident_end(j);
                sub = DR_OTHER;
                if (e > b) sub = sp_dirsub(b, e);
                t = sp_addtok(TK_DIR, i, i + 1, sub);
                if (t < 0) return sp_err;
                tk_aux1[t] = e;
                if (sub == DR_DEFINE) {
                    j = sp_skip_hspace(e);
                    if (sp_isid0(sp_at(j))) {
                        tk_aux1[t] = j;
                        tk_aux2[t] = sp_ident_end(j);
                    }
                }
                i = sp_dir_end(e);
                tk_end[t] = i;
                bol = 0;
                continue;
            }
        }
        bol = 0;
        if (sp_isid0(c)) {
            e = sp_ident_end(i);
            sp_addtok(TK_IDENT, i, e, 0);
            i = e;
            continue;
        }
        c2 = sp_at(i + 1);
        if (sp_isdig(c) || (c == CH_DOT && sp_isdig(c2))) {
            e = sp_num_end(i);
            sp_addtok(TK_NUM, i, e, 0);
            i = e;
            continue;
        }
        if (c == CH_DQ) {
            e = sp_skip_quoted(i, CH_DQ);
            sp_addtok(TK_STR, i, e, 0);
            i = e;
            continue;
        }
        if (c == CH_SQ) {
            e = sp_skip_quoted(i, CH_SQ);
            sp_addtok(TK_CHR, i, e, 0);
            i = e;
            continue;
        }
        c3 = sp_at(i + 2);
        e = i + 1;
        sub = c;
        if (c2 == c && c3 == CH_EQ && (c == CH_LT || c == CH_GT)) {
            e = i + 3;
            sub = PU_CMPD;
        } else if (c == CH_DOT && c2 == CH_DOT && c3 == CH_DOT) {
            e = i + 3;
            sub = PU_OP2;
        } else if (c2 == CH_EQ && (c == CH_STAR || c == CH_SLASH || c == CH_PCT || c == CH_AMP || c == CH_CARET || c == CH_BAR)) {
            e = i + 2;
            sub = PU_CMPD;
        } else if (c2 == CH_EQ && (c == CH_PLUS || c == CH_MINUS || c == CH_EQ || c == CH_BANG || c == CH_LT || c == CH_GT)) {
            e = i + 2;
            sub = PU_OP2;
        } else if (c == CH_MINUS && c2 == CH_GT) {
            e = i + 2;
            sub = PU_ARROW;
        } else if (c2 == c && (c == CH_PLUS || c == CH_MINUS || c == CH_LT || c == CH_GT || c == CH_AMP || c == CH_BAR || c == CH_HASH)) {
            e = i + 2;
            sub = PU_OP2;
        }
        sp_addtok(TK_PUNCT, i, e, sub);
        i = e;
    }
    return sp_err;
}

/* the line each token starts on */
long sp_lines(void)
{
    long t;
    long pos;
    long line;
    pos = 0;
    line = 1;
    t = 0;
    while (t < sp_ntk) {
        while (pos < tk_beg[t]) {
            if (sp_at(pos) == CH_NL) line += 1;
            pos += 1;
        }
        tk_line[t] = line;
        t += 1;
    }
    return 0;
}

/* ---------- conditional groups (design note 2.4) ---------- */
long sp_brend(long g, long b, long p, long k)
{
    if (gr_first[g] == 0) {
        gr_first[g] = 1;
        gr_fb[g] = b;
        gr_fp[g] = p;
        gr_fk[g] = k;
        return 0;
    }
    if (b != gr_fb[g]) gr_uneven[g] = 1;
    if (p != gr_fp[g]) gr_uneven[g] = 1;
    if (k != gr_fk[g]) gr_uneven[g] = 1;
    return 0;
}

long sp_groups(void)
{
    long t;
    long sp;
    long g;
    long c;
    long top;
    long s;
    sp = 0;
    sp_ngr = 0;
    t = 0;
    while (t < sp_ntk) {
        tk_grp[t] = -1;
        tk_nextdir[t] = -1;
        tk_br[t] = 0;
        s = tk_sub[t];
        if (tk_kind[t] == TK_DIR) {
            if (s == DR_IF) {
                if (sp_ngr >= SP_GR_CAP) return sp_fail(3);
                if (sp >= SP_NEST) return sp_fail(3);
                g = sp_ngr;
                sp_ngr += 1;
                gr_if[g] = t;
                gr_end[g] = -1;
                gr_hasel[g] = 0;
                gr_first[g] = 0;
                gr_uneven[g] = 0;
                gr_last[g] = t;
                gr_nbr[g] = 0;
                tk_grp[t] = g;
                gs_g[sp] = g;
                gs_cb[sp] = 0;
                gs_cp[sp] = 0;
                gs_ck[sp] = 0;
                sp += 1;
            }
            if (s == DR_ELIF || s == DR_ELSE) {
                if (sp == 0) return sp_fail(2);
                top = sp - 1;
                g = gs_g[top];
                sp_brend(g, gs_cb[top], gs_cp[top], gs_ck[top]);
                gs_cb[top] = 0;
                gs_cp[top] = 0;
                gs_ck[top] = 0;
                gr_nbr[g] = gr_nbr[g] + 1;
                tk_grp[t] = g;
                tk_br[t] = gr_nbr[g];
                tk_nextdir[gr_last[g]] = t;
                gr_last[g] = t;
                if (s == DR_ELSE) gr_hasel[g] = 1;
            }
            if (s == DR_ENDIF) {
                if (sp == 0) return sp_fail(2);
                top = sp - 1;
                g = gs_g[top];
                sp_brend(g, gs_cb[top], gs_cp[top], gs_ck[top]);
                if (gr_hasel[g] == 0) sp_brend(g, 0, 0, 0);
                gr_end[g] = t;
                tk_grp[t] = g;
                tk_nextdir[gr_last[g]] = t;
                gr_last[g] = t;
                sp -= 1;
                if (sp > 0) {
                    if (gr_uneven[g] == 0) {
                        gs_cb[sp - 1] = gs_cb[sp - 1] + gr_fb[g];
                        gs_cp[sp - 1] = gs_cp[sp - 1] + gr_fp[g];
                        gs_ck[sp - 1] = gs_ck[sp - 1] + gr_fk[g];
                    }
                }
            }
        }
        if (tk_kind[t] == TK_PUNCT) {
            if (sp > 0) {
                top = sp - 1;
                c = s;
                if (c == CH_LC) gs_cb[top] = gs_cb[top] + 1;
                if (c == CH_RC) gs_cb[top] = gs_cb[top] - 1;
                if (c == CH_LP) gs_cp[top] = gs_cp[top] + 1;
                if (c == CH_RP) gs_cp[top] = gs_cp[top] - 1;
                if (c == CH_LB) gs_ck[top] = gs_ck[top] + 1;
                if (c == CH_RB) gs_ck[top] = gs_ck[top] - 1;
            }
        }
        t += 1;
    }
    if (sp != 0) return sp_fail(2);
    return 0;
}

/* code inside an UNEVEN group is not counted (design note 2.4d) */
long sp_exclude(void)
{
    long t;
    long sp;
    long un;
    long g;
    sp = 0;
    un = 0;
    t = 0;
    while (t < sp_ntk) {
        tk_ex[t] = 0;
        if (tk_kind[t] == TK_DIR) {
            if (tk_sub[t] == DR_IF) {
                g = tk_grp[t];
                gs_g[sp] = g;
                sp += 1;
                if (gr_uneven[g]) un += 1;
            }
            if (tk_sub[t] == DR_ENDIF) {
                sp -= 1;
                g = gs_g[sp];
                if (gr_uneven[g]) un -= 1;
            }
        } else {
            if (un > 0) tk_ex[t] = 1;
        }
        t += 1;
    }
    return 0;
}

/* ---------- cutting (design note 2.1, 2.2) ---------- */
long sp_addpc(long bt, long et, long kind)
{
    long p;
    if (sp_npc >= SP_PC_CAP) return sp_fail(3);
    p = sp_npc;
    sp_npc += 1;
    pc_bt[p] = bt;
    pc_et[p] = et;
    pc_kind[p] = kind;
    return 0;
}

/* a '{' at depth 0 opens a function body, or a struct, union, enum or initializer */
long sp_isbody(long prevt, long prev2, long haseq, long hasp0)
{
    if (prevt < 0) return 0;
    if (haseq) return 0;
    if (tk_kind[prevt] == TK_PUNCT) {
        if (tk_sub[prevt] == CH_RP) return 1;
        return 0;
    }
    if (tk_kind[prevt] == TK_IDENT) {
        if (sp_tagt(prevt)) return 0;
        if (sp_tagt(prev2)) return 0;
        if (hasp0) return 1;
        return 0;
    }
    return 0;
}

long sp_depth0(long bd, long pd, long kd)
{
    if (bd != 0) return 0;
    if (pd != 0) return 0;
    if (kd != 0) return 0;
    return 1;
}

/* every branch of a conditional group starts from the count the group started with,
   and after the group the count is the first branch's (design note 2.4): the depths
   travel in cv_b, cv_p, cv_k; a directive token t moves them */
long sp_branch(long t)
{
    long top;
    if (tk_kind[t] != TK_DIR) return 0;
    if (tk_sub[t] == DR_IF) {
        if (cs_n >= SP_NEST) return sp_fail(3);
        cs_b[cs_n] = cv_b;
        cs_p[cs_n] = cv_p;
        cs_k[cs_n] = cv_k;
        ce_set[cs_n] = 0;
        cs_n += 1;
        return 0;
    }
    if (cs_n == 0) return 0;
    top = cs_n - 1;
    if (tk_sub[t] == DR_ELIF || tk_sub[t] == DR_ELSE) {
        if (ce_set[top] == 0) {
            ce_b[top] = cv_b;
            ce_p[top] = cv_p;
            ce_k[top] = cv_k;
            ce_set[top] = 1;
        }
        cv_b = cs_b[top];
        cv_p = cs_p[top];
        cv_k = cs_k[top];
        return 0;
    }
    if (tk_sub[t] == DR_ENDIF) {
        if (ce_set[top]) {
            cv_b = ce_b[top];
            cv_p = ce_p[top];
            cv_k = ce_k[top];
        }
        cs_n -= 1;
    }
    return 0;
}

/* only capital letters, digits and underscores, with at least one capital */
long sp_allcaps(long t)
{
    long b;
    long c;
    long cap;
    b = tk_beg[t];
    cap = 0;
    while (b < tk_end[t]) {
        c = sp_at(b);
        if (c >= 97) {
            if (c <= 122) return 0;
        }
        if (c >= 65) {
            if (c <= 90) cap = 1;
        }
        b += 1;
    }
    return cap;
}

/* a keyword that names a type, or is part of one */
long sp_istypekw(long t)
{
    long b;
    long e;
    if (t < 0) return 0;
    if (tk_kind[t] != TK_IDENT) return 0;
    b = tk_beg[t];
    e = tk_end[t];
    if (sp_eqs(b, e, "char")) return 1;
    if (sp_eqs(b, e, "short")) return 1;
    if (sp_eqs(b, e, "int")) return 1;
    if (sp_eqs(b, e, "long")) return 1;
    if (sp_eqs(b, e, "unsigned")) return 1;
    if (sp_eqs(b, e, "signed")) return 1;
    if (sp_eqs(b, e, "const")) return 1;
    if (sp_eqs(b, e, "void")) return 1;
    if (sp_eqs(b, e, "struct")) return 1;
    if (sp_eqs(b, e, "union")) return 1;
    if (sp_eqs(b, e, "enum")) return 1;
    if (sp_eqs(b, e, "float")) return 1;
    if (sp_eqs(b, e, "double")) return 1;
    if (sp_eqs(b, e, "_Bool")) return 1;
    return 0;
}

/* a keyword that begins a declaration */
long sp_declkw(long t)
{
    long b;
    long e;
    if (sp_istypekw(t)) return 1;
    if (tk_kind[t] != TK_IDENT) return 0;
    b = tk_beg[t];
    e = tk_end[t];
    if (sp_eqs(b, e, "typedef")) return 1;
    if (sp_eqs(b, e, "static")) return 1;
    if (sp_eqs(b, e, "extern")) return 1;
    if (sp_eqs(b, e, "inline")) return 1;
    if (sp_eqs(b, e, "volatile")) return 1;
    if (sp_eqs(b, e, "register")) return 1;
    if (sp_eqs(b, e, "auto")) return 1;
    return 0;
}

/* a line that is only a macro call, with no semicolon: NAME (args) alone on its lines, or a
   capitalised NAME alone on its line before a directive or a declaration (__BEGIN_DECLS).
   Returns its last token, or -1. */
long sp_mcall(long t)
{
    long n;
    long m;
    long depth;
    if (tk_kind[t] != TK_IDENT) return -1;
    if (sp_kwt(t)) return -1;
    if (sp_attrt(t)) return -1;
    if (t > 0) {
        if (tk_line[t - 1] >= tk_line[t]) return -1;
    }
    n = t + 1;
    if (n >= sp_ntk) {
        if (sp_allcaps(t)) return t;
        return -1;
    }
    if (sp_isp(n, CH_LP)) {
        if (tk_line[n] != tk_line[t]) return -1;
        depth = 0;
        m = n;
        while (m < sp_ntk) {
            if (tk_kind[m] != TK_DIR) {
                if (sp_isp(m, CH_LP)) depth += 1;
                if (sp_isp(m, CH_RP)) {
                    depth -= 1;
                    if (depth == 0) break;
                }
            }
            m += 1;
        }
        if (m >= sp_ntk) return -1;
        n = m + 1;
        if (n >= sp_ntk) return m;
        if (tk_line[n] <= tk_line[m]) return -1;
        if (sp_isp(n, CH_LC) || sp_isp(n, CH_SEMI) || sp_isp(n, CH_COMMA) || sp_isp(n, CH_EQ)) return -1;
        if (sp_isp(n, CH_LP) || sp_isp(n, CH_LB) || sp_attrt(n)) return -1;
        return m;
    }
    if (sp_allcaps(t) == 0) return -1;
    if (tk_line[n] <= tk_line[t]) return -1;
    if (tk_kind[n] == TK_DIR) return t;
    if (sp_declkw(n)) return t;
    return -1;
}

long sp_cut(void)
{
    long t;
    long open;
    long bd;
    long pd;
    long kd;
    long prevt;
    long prev2;
    long haseq;
    long hasp0;
    long body;
    long bt;
    long c;
    long last;
    long d0;
    long done;
    long m;
    open = 0;
    sp_npc = 0;
    t = 0;
    last = -1;
    bd = 0;
    pd = 0;
    kd = 0;
    prevt = -1;
    prev2 = -1;
    haseq = 0;
    hasp0 = 0;
    body = -1;
    bt = -1;
    cs_n = 0;
    while (t < sp_ntk) {
        if (sp_err != 0) return sp_err;
        if (tk_kind[t] == TK_DIR) {
            if (open == 0) {
                if (tk_sub[t] == DR_DEFINE) sp_addpc(t, t, KD_MACRO);
            }
            cv_b = bd;
            cv_p = pd;
            cv_k = kd;
            sp_branch(t);
            bd = cv_b;
            pd = cv_p;
            kd = cv_k;
            t += 1;
            continue;
        }
        if (tk_ex[t]) {
            t += 1;
            continue;
        }
        if (open == 0) {
            if (sp_isp(t, CH_SEMI)) {
                sp_addpc(t, t, KD_STRAY);
                t += 1;
                continue;
            }
            m = sp_mcall(t);
            if (m >= 0) {
                sp_addpc(t, m, KD_MCALL);
                while (t <= m) {
                    if (tk_kind[t] == TK_DIR) {
                        cv_b = 0;
                        cv_p = 0;
                        cv_k = 0;
                        sp_branch(t);
                    }
                    t += 1;
                }
                continue;
            }
            open = 1;
            bt = t;
            bd = 0;
            pd = 0;
            kd = 0;
            prevt = -1;
            prev2 = -1;
            haseq = 0;
            hasp0 = 0;
            body = -1;
        }
        last = t;
        done = 0;
        if (tk_kind[t] == TK_PUNCT) {
            c = tk_sub[t];
            d0 = sp_depth0(bd, pd, kd);
            if (c == CH_LP) {
                if (d0) hasp0 = 1;
                pd += 1;
            }
            if (c == CH_RP) {
                pd -= 1;
                if (pd < 0) pd = 0;
            }
            if (c == CH_LB) kd += 1;
            if (c == CH_RB) {
                kd -= 1;
                if (kd < 0) kd = 0;
            }
            if (c == CH_LC) {
                if (d0) {
                    if (body < 0) {
                        if (sp_isbody(prevt, prev2, haseq, hasp0)) body = t;
                    }
                }
                bd += 1;
            }
            if (c == CH_RC) {
                bd -= 1;
                if (bd < 0) bd = 0;
                if (body >= 0) {
                    if (sp_depth0(bd, pd, kd)) {
                        sp_addpc(bt, t, KD_FUNC);
                        open = 0;
                        done = 1;
                    }
                }
            }
            if (c == CH_SEMI) {
                if (d0) {
                    sp_addpc(bt, t, KD_CODE);
                    open = 0;
                    done = 1;
                }
            }
            if (c == CH_EQ) {
                if (d0) haseq = 1;
            }
        }
        if (done == 0) {
            prev2 = prevt;
            prevt = t;
        }
        t += 1;
    }
    if (open) sp_addpc(bt, last, KD_OPEN);
    return sp_err;
}

/* ---------- a group with a line inside a piece belongs to that piece (2.4c) ---------- */
long sp_fillpc(void)
{
    long t;
    long p;
    t = 0;
    while (t < sp_ntk) {
        tk_pc[t] = -1;
        t += 1;
    }
    p = 0;
    while (p < sp_npc) {
        t = pc_bt[p];
        while (t <= pc_et[p]) {
            tk_pc[t] = p;
            t += 1;
        }
        p += 1;
    }
    return 0;
}

/* overlapping pieces become one; the list stays in order */
long sp_merge(void)
{
    long p;
    long k;
    long bt;
    long et;
    long kind;
    k = 0;
    p = 0;
    while (p < sp_npc) {
        bt = pc_bt[p];
        et = pc_et[p];
        kind = pc_kind[p];
        while (k > 0) {
            if (pc_et[k - 1] < bt) break;
            if (pc_bt[k - 1] < bt) bt = pc_bt[k - 1];
            if (pc_et[k - 1] > et) et = pc_et[k - 1];
            kind = KD_CODE;
            k -= 1;
        }
        pc_bt[k] = bt;
        pc_et[k] = et;
        pc_kind[k] = kind;
        k += 1;
        p += 1;
    }
    sp_npc = k;
    return 0;
}

long sp_extend(void)
{
    long changed;
    long g;
    long d;
    long p;
    changed = 1;
    while (changed) {
        changed = 0;
        sp_fillpc();
        g = 0;
        while (g < sp_ngr) {
            d = gr_if[g];
            while (d >= 0) {
                p = tk_pc[d];
                if (p >= 0) {
                    if (gr_if[g] < pc_bt[p]) {
                        pc_bt[p] = gr_if[g];
                        changed = 1;
                    }
                    if (gr_end[g] > pc_et[p]) {
                        pc_et[p] = gr_end[g];
                        changed = 1;
                    }
                    d = -1;
                } else {
                    d = tk_nextdir[d];
                }
            }
            g += 1;
        }
        if (changed) sp_merge();
    }
    return 0;
}

/* ---------- names (design note 2.6) ---------- */
long sp_hash(long b, long e, long tag)
{
    long h;
    h = 5381 + tag;
    while (b < e) {
        h = (h * 33 + sp_at(b)) & 1048575;
        b += 1;
    }
    return h & SP_HS_MASK;
}

/* 1 when (text, tag) is already in the set, 0 when it was added now */
long sp_seen(long b, long e, long tag)
{
    long h;
    long n;
    h = sp_hash(b, e, tag);
    n = 0;
    while (n < SP_HS) {
        if (hs_on[h] == 0) {
            if (sp_nhs >= SP_HS - 1) {
                sp_fail(3);
                return 1;
            }
            hs_on[h] = 1;
            hs_b[h] = b;
            hs_e[h] = e;
            hs_tag[h] = tag;
            hs_slots[sp_nhs] = h;
            sp_nhs += 1;
            return 0;
        }
        if (hs_tag[h] == tag) {
            if (sp_eqr(hs_b[h], hs_e[h], b, e)) return 1;
        }
        h = (h + 1) & SP_HS_MASK;
        n += 1;
    }
    sp_fail(3);
    return 1;
}

long sp_clear(void)
{
    long k;
    k = 0;
    while (k < sp_nhs) {
        hs_on[hs_slots[k]] = 0;
        k += 1;
    }
    sp_nhs = 0;
    sp_ndl = 0;
    sp_nul = 0;
    return 0;
}

long sp_def(long b, long e, long tag)
{
    if (e <= b) return 0;
    if (sp_seen(b, e, tag)) return 0;
    if (sp_ndl >= SP_LIST) return sp_fail(3);
    dl_beg[sp_ndl] = b;
    dl_end[sp_ndl] = e;
    dl_tag[sp_ndl] = tag;
    sp_ndl += 1;
    return 0;
}

long sp_deft(long t, long tag)
{
    if (t < 0) return 0;
    return sp_def(tk_beg[t], tk_end[t], tag);
}

long sp_use(long b, long e, long tag)
{
    if (e <= b) return 0;
    if (sp_kwr(b, e)) return 0;
    if (tag == 0) {
        if (sp_eqs(b, e, "defined")) return 0;
        if (sp_eqs(b, e, "__VA_ARGS__")) return 0;
    }
    if (sp_seen(b, e, tag)) return 0;
    if (sp_nul >= SP_LIST) return sp_fail(3);
    ul_beg[sp_nul] = b;
    ul_end[sp_nul] = e;
    ul_tag[sp_nul] = tag;
    sp_nul += 1;
    return 0;
}

/* the identifiers in directive text src[b, e): numbers, strings and comments skipped */
long sp_use_text(long b, long e)
{
    long c;
    long j;
    while (b < e) {
        c = sp_at(b);
        if (c == CH_DQ || c == CH_SQ) {
            b = sp_skip_quoted(b, c);
            continue;
        }
        if (c == CH_SLASH) {
            if (sp_at(b + 1) == CH_STAR) {
                b = sp_skip_block(b);
                continue;
            }
        }
        if (sp_isdig(c)) {
            b = sp_num_end(b);
            continue;
        }
        if (sp_isid0(c)) {
            j = sp_ident_end(b);
            if (j > e) j = e;
            sp_use(b, j, 0);
            b = j;
            continue;
        }
        b += 1;
    }
    return 0;
}

/* the name a function definition defines: before the last parenthesis at depth 0 of its head */
long sp_funcname(long bt, long bodyt)
{
    long t;
    long pd;
    long kd;
    long prevt;
    long cand;
    pd = 0;
    kd = 0;
    prevt = -1;
    cand = -1;
    t = bt;
    while (t < bodyt) {
        if (tk_kind[t] == TK_DIR || tk_ex[t]) {
            t += 1;
            continue;
        }
        if (sp_isp(t, CH_LP)) {
            if (pd == 0) {
                if (kd == 0) {
                    if (prevt >= 0) {
                        if (tk_kind[prevt] == TK_IDENT) {
                            if (sp_kwt(prevt) == 0) {
                                if (sp_attrt(prevt) == 0) cand = prevt;
                            }
                        }
                    }
                }
            }
            pd += 1;
        }
        if (sp_isp(t, CH_RP)) {
            pd -= 1;
            if (pd < 0) pd = 0;
        }
        if (sp_isp(t, CH_LB)) kd += 1;
        if (sp_isp(t, CH_RB)) {
            kd -= 1;
            if (kd < 0) kd = 0;
        }
        prevt = t;
        t += 1;
    }
    return cand;
}

/* the first name before a parenthesis at depth 0 - a prototype's function */
long sp_protoname(long bt, long et)
{
    long t;
    long prevt;
    long bd;
    long pd;
    long kd;
    prevt = -1;
    bd = 0;
    pd = 0;
    kd = 0;
    t = bt;
    while (t <= et) {
        if (tk_kind[t] == TK_DIR || tk_ex[t]) {
            t += 1;
            continue;
        }
        if (sp_isp(t, CH_EQ)) {
            if (sp_depth0(bd, pd, kd)) return -1;
        }
        if (sp_isp(t, CH_LP)) {
            if (sp_depth0(bd, pd, kd)) {
                if (prevt >= 0) {
                    if (tk_kind[prevt] == TK_IDENT) {
                        if (sp_kwt(prevt) == 0) {
                            if (sp_attrt(prevt) == 0) return prevt;
                        }
                    }
                }
            }
            pd += 1;
        }
        if (sp_isp(t, CH_RP)) pd -= 1;
        if (sp_isp(t, CH_LC)) bd += 1;
        if (sp_isp(t, CH_RC)) bd -= 1;
        if (sp_isp(t, CH_LB)) kd += 1;
        if (sp_isp(t, CH_RB)) kd -= 1;
        prevt = t;
        t += 1;
    }
    return -1;
}

/* names at depth 0 followed by ; , [ or = : the declarators (a name right after ) or ] is an attribute word) */
long sp_declarators(long bt, long et)
{
    long t;
    long pend;
    long bd;
    long pd;
    long kd;
    long c;
    long pv;
    pend = -1;
    pv = -1;
    bd = 0;
    pd = 0;
    kd = 0;
    t = bt;
    while (t <= et) {
        if (tk_kind[t] == TK_DIR || tk_ex[t]) {
            t += 1;
            continue;
        }
        if (pend >= 0) {
            if (tk_kind[t] == TK_PUNCT) {
                c = tk_sub[t];
                if (c == CH_SEMI || c == CH_COMMA || c == CH_LB || c == CH_EQ) sp_deft(pend, 0);
            }
            pend = -1;
        }
        if (tk_kind[t] == TK_IDENT) {
            if (sp_depth0(bd, pd, kd)) {
                if (sp_kwt(t) == 0) {
                    if (sp_attrt(t) == 0) {
                        if (sp_isp(pv, CH_RP) == 0) {
                            if (sp_isp(pv, CH_RB) == 0) pend = t;
                        }
                    }
                }
            }
        }
        pv = t;
        if (sp_isp(t, CH_LP)) pd += 1;
        if (sp_isp(t, CH_RP)) pd -= 1;
        if (sp_isp(t, CH_LC)) bd += 1;
        if (sp_isp(t, CH_RC)) bd -= 1;
        if (sp_isp(t, CH_LB)) kd += 1;
        if (sp_isp(t, CH_RB)) kd -= 1;
        t += 1;
    }
    return 0;
}

/* typedef int (*name) (...): the name after the first "(*" at depth 0 */
long sp_fnptrname(long bt, long et)
{
    long t;
    long n1;
    long n2;
    t = bt;
    while (t <= et) {
        if (sp_isp(t, CH_LP)) {
            n1 = t + 1;
            while (n1 <= et) {
                if (tk_kind[n1] != TK_DIR) break;
                n1 += 1;
            }
            if (sp_isp(n1, CH_STAR)) {
                n2 = n1 + 1;
                while (n2 <= et) {
                    if (tk_kind[n2] != TK_DIR) break;
                    n2 += 1;
                }
                if (n2 <= et) {
                    if (tk_kind[n2] == TK_IDENT) return n2;
                }
            }
        }
        t += 1;
    }
    return -1;
}

/* an enum's constants: the first name of each item inside its braces */
long sp_enumerators(long aggt, long et)
{
    long t;
    long depth;
    long start;
    depth = 0;
    start = 1;
    t = aggt + 1;
    while (t <= et) {
        if (tk_kind[t] == TK_DIR || tk_ex[t]) {
            t += 1;
            continue;
        }
        if (sp_isp(t, CH_LC) || sp_isp(t, CH_LP) || sp_isp(t, CH_LB)) depth += 1;
        if (sp_isp(t, CH_RP) || sp_isp(t, CH_RB)) depth -= 1;
        if (sp_isp(t, CH_RC)) {
            if (depth == 0) return 0;
            depth -= 1;
        }
        if (depth == 0) {
            if (sp_isp(t, CH_COMMA)) {
                start = 1;
            } else {
                if (start) {
                    if (tk_kind[t] == TK_IDENT) sp_deft(t, 0);
                }
                start = 0;
            }
        }
        t += 1;
    }
    return 0;
}

/* a struct's or union's members are its own, not uses: names inside its braces followed by ; , [ or : */
long sp_members(long aggt, long et)
{
    long t;
    long depth;
    long pend;
    long pv;
    long c;
    depth = 0;
    pend = -1;
    pv = -1;
    t = aggt + 1;
    while (t <= et) {
        if (tk_kind[t] == TK_DIR || tk_ex[t]) {
            t += 1;
            continue;
        }
        if (pend >= 0) {
            if (tk_kind[t] == TK_PUNCT) {
                c = tk_sub[t];
                if (c == CH_SEMI || c == CH_COMMA || c == CH_LB || c == CH_COLON) sp_seen(tk_beg[pend], tk_end[pend], 0);
            }
            pend = -1;
        }
        if (sp_isp(t, CH_RC)) {
            if (depth == 0) return 0;
            depth -= 1;
        } else if (sp_isp(t, CH_LC) || sp_isp(t, CH_LP) || sp_isp(t, CH_LB)) {
            depth += 1;
        } else if (sp_isp(t, CH_RP) || sp_isp(t, CH_RB)) {
            depth -= 1;
        } else if (tk_kind[t] == TK_IDENT) {
            if (depth == 0) {
                if (sp_kwt(t) == 0) {
                    if (sp_isp(pv, CH_RP) == 0) pend = t;
                }
            }
        }
        pv = t;
        t += 1;
    }
    return 0;
}

/* ---------- the gate: A-21 words a piece holds (kct/gauntlet/subset_probes) ---------- */
long sp_numgate(long t)
{
    long b;
    long e;
    long c;
    long hex;
    long fl;
    b = tk_beg[t];
    e = tk_end[t];
    hex = 0;
    fl = 0;
    if (sp_at(b) == 48) {
        c = sp_at(b + 1);
        if (c == 120 || c == 88) hex = 1;
    }
    while (b < e) {
        c = sp_at(b);
        if (c == CH_DOT) fl = 1;
        if (hex == 0) {
            if (c == 101 || c == 69) fl = 1;
        }
        if (hex) {
            if (c == 112 || c == 80) fl = 1;
        }
        b += 1;
    }
    if (fl) ps_gate[12] = 1;
    c = sp_at(e - 1);
    if (fl == 0) {
        if (c == 117 || c == 85 || c == 108 || c == 76) ps_gate[17] = 1;
    }
    return 0;
}

long sp_gatetok(long t, long prevt, long prev2)
{
    long b;
    long e;
    if (tk_kind[t] == TK_NUM) return sp_numgate(t);
    if (tk_kind[t] == TK_PUNCT) {
        if (tk_sub[t] == CH_QM) ps_gate[15] = 1;
        if (tk_sub[t] == PU_CMPD) ps_gate[16] = 1;
        return 0;
    }
    if (tk_kind[t] != TK_IDENT) return 0;
    b = tk_beg[t];
    e = tk_end[t];
    if (sp_eqs(b, e, "static")) ps_gate[0] = 1;
    if (sp_eqs(b, e, "switch")) ps_gate[1] = 1;
    if (sp_eqs(b, e, "enum")) ps_gate[2] = 1;
    if (sp_eqs(b, e, "typedef")) ps_gate[3] = 1;
    if (sp_eqs(b, e, "union")) ps_gate[4] = 1;
    if (sp_eqs(b, e, "extern")) ps_gate[5] = 1;
    if (sp_eqs(b, e, "do")) ps_gate[6] = 1;
    if (sp_eqs(b, e, "goto")) ps_gate[7] = 1;
    if (sp_eqs(b, e, "signed")) ps_gate[8] = 1;
    if (sp_eqs(b, e, "volatile")) ps_gate[9] = 1;
    if (sp_eqs(b, e, "register")) ps_gate[10] = 1;
    if (sp_eqs(b, e, "auto")) ps_gate[11] = 1;
    if (sp_eqs(b, e, "float")) ps_gate[12] = 1;
    if (sp_eqs(b, e, "double")) ps_gate[12] = 1;
    if (sp_eqs(b, e, "_Bool")) ps_gate[13] = 1;
    if (sp_eqs(b, e, "_Complex")) ps_gate[14] = 1;
    if (sp_eqs(b, e, "_Imaginary")) ps_gate[14] = 1;
    if (sp_istypekw(t)) {
        if (sp_isp(prevt, CH_LP)) {
            if (prev2 >= 0) {
                if (sp_eqs(tk_beg[prev2], tk_end[prev2], "for")) ps_gate[18] = 1;
            }
        }
    }
    return 0;
}

long sp_gatename(long k)
{
    if (k == 0) return sp_s("static");
    if (k == 1) return sp_s("switch");
    if (k == 2) return sp_s("enum");
    if (k == 3) return sp_s("typedef");
    if (k == 4) return sp_s("union");
    if (k == 5) return sp_s("extern");
    if (k == 6) return sp_s("do");
    if (k == 7) return sp_s("goto");
    if (k == 8) return sp_s("signed");
    if (k == 9) return sp_s("volatile");
    if (k == 10) return sp_s("register");
    if (k == 11) return sp_s("auto");
    if (k == 12) return sp_s("float");
    if (k == 13) return sp_s("bool");
    if (k == 14) return sp_s("complex");
    if (k == 15) return sp_s("ternary");
    if (k == 16) return sp_s("compound");
    if (k == 17) return sp_s("suffix");
    return sp_s("for_decl");
}

/* ---------- one piece: kind, name, defines, uses, gate ---------- */
long sp_aggtag(long prevt, long prev2)
{
    if (sp_tagt(prevt)) {
        ps_tagkw = prevt;
        return 0;
    }
    if (tk_kind[prevt] == TK_IDENT) {
        if (sp_tagt(prev2)) {
            ps_tagkw = prev2;
            ps_tagname = prevt;
        }
    }
    return 0;
}

long sp_scan(long p)
{
    long t;
    long et;
    long c;
    long bd;
    long pd;
    long kd;
    long d0;
    long prevt;
    long prev2;
    long k;
    t = pc_bt[p];
    et = pc_et[p];
    k = 0;
    while (k < GT_N) {
        ps_gate[k] = 0;
        k += 1;
    }
    ps_bodyt = -1;
    ps_aggt = -1;
    ps_tagkw = -1;
    ps_tagname = -1;
    ps_typedef = 0;
    ps_extern = 0;
    ps_haseq = 0;
    ps_hasp0 = 0;
    ps_lastct = -1;
    ps_ncode = 0;
    ps_macro = -1;
    bd = 0;
    pd = 0;
    kd = 0;
    prevt = -1;
    prev2 = -1;
    cs_n = 0;
    while (t <= et) {
        if (tk_kind[t] == TK_DIR) {
            if (tk_sub[t] == DR_DEFINE) {
                if (ps_macro < 0) ps_macro = t;
            }
            cv_b = bd;
            cv_p = pd;
            cv_k = kd;
            sp_branch(t);
            bd = cv_b;
            pd = cv_p;
            kd = cv_k;
            t += 1;
            continue;
        }
        if (tk_ex[t]) {
            t += 1;
            continue;
        }
        ps_ncode += 1;
        ps_lastct = t;
        sp_gatetok(t, prevt, prev2);
        d0 = sp_depth0(bd, pd, kd);
        if (tk_kind[t] == TK_IDENT) {
            if (d0) {
                if (sp_eqs(tk_beg[t], tk_end[t], "typedef")) ps_typedef = 1;
                if (sp_eqs(tk_beg[t], tk_end[t], "extern")) ps_extern = 1;
            }
        }
        if (tk_kind[t] == TK_PUNCT) {
            c = tk_sub[t];
            if (c == CH_LP) {
                if (d0) ps_hasp0 = 1;
                pd += 1;
            }
            if (c == CH_RP) {
                pd -= 1;
                if (pd < 0) pd = 0;
            }
            if (c == CH_LB) kd += 1;
            if (c == CH_RB) {
                kd -= 1;
                if (kd < 0) kd = 0;
            }
            if (c == CH_LC) {
                if (d0) {
                    if (ps_bodyt < 0) {
                        if (ps_aggt < 0) {
                            if (sp_isbody(prevt, prev2, ps_haseq, ps_hasp0)) {
                                ps_bodyt = t;
                            } else {
                                ps_aggt = t;
                                if (prevt >= 0) sp_aggtag(prevt, prev2);
                            }
                        }
                    }
                }
                bd += 1;
            }
            if (c == CH_RC) {
                bd -= 1;
                if (bd < 0) bd = 0;
            }
            if (c == CH_EQ) {
                if (d0) ps_haseq = 1;
            }
        }
        prev2 = prevt;
        prevt = t;
        t += 1;
    }
    return 0;
}

long sp_kindof(long p)
{
    if (ps_ncode == 0) return KD_MACRO;
    if (pc_kind[p] == KD_MCALL) return KD_MCALL;
    if (pc_kind[p] == KD_OPEN) return KD_OPEN;
    if (ps_bodyt >= 0) {
        if (sp_isp(ps_lastct, CH_RC)) return KD_FUNC;
        return KD_OPEN;
    }
    if (ps_typedef) return KD_TYPE;
    if (ps_aggt >= 0) {
        if (ps_tagkw >= 0) return KD_TYPE;
    }
    if (sp_isp(ps_lastct, CH_SEMI) == 0) return KD_OPEN;
    if (ps_haseq) return KD_DATA;
    if (ps_hasp0) return KD_DECL;
    if (ps_extern) return KD_DECL;
    return KD_DATA;
}

/* a macro's parameters are its own, not uses */
long sp_macroparams(long t)
{
    long j;
    long e;
    long c;
    j = tk_aux2[t];
    if (sp_at(j) != CH_LP) return j;
    j += 1;
    while (j < tk_end[t]) {
        c = sp_at(j);
        if (c == CH_RP) return j + 1;
        if (sp_isid0(c)) {
            e = sp_ident_end(j);
            sp_seen(j, e, 0);
            j = e;
            continue;
        }
        j += 1;
    }
    return j;
}

long sp_names(long p)
{
    long bt;
    long et;
    long t;
    long tag;
    long n;
    bt = pc_bt[p];
    et = pc_et[p];
    sp_clear();
    ps_nameb = -1;
    ps_namee = -1;
    ps_nametag = 0;
    if (ps_kind == KD_MACRO) {
        if (ps_macro >= 0) {
            if (tk_aux2[ps_macro] > tk_aux1[ps_macro]) sp_def(tk_aux1[ps_macro], tk_aux2[ps_macro], 0);
        }
    }
    if (ps_kind == KD_FUNC) sp_deft(sp_funcname(bt, ps_bodyt), 0);
    if (ps_kind == KD_TYPE) {
        if (ps_typedef) {
            sp_declarators(bt, et);
            if (sp_ndl == 0) sp_deft(sp_fnptrname(bt, et), 0);
            if (ps_tagname >= 0) sp_deft(ps_tagname, sp_tagt(ps_tagkw));
        } else {
            if (ps_tagname >= 0) sp_deft(ps_tagname, sp_tagt(ps_tagkw));
            sp_declarators(bt, et);
        }
        if (ps_aggt >= 0) {
            if (sp_tagt(ps_tagkw) == 3) sp_enumerators(ps_aggt, et);
        }
    }
    if (ps_kind == KD_DATA) {
        sp_declarators(bt, et);
        if (ps_hasp0) sp_deft(sp_protoname(bt, et), 0);
    }
    if (ps_kind == KD_DECL) {
        if (ps_hasp0) sp_deft(sp_protoname(bt, et), 0);
        sp_declarators(bt, et);
    }
    if (sp_ndl > 0) {
        ps_nameb = dl_beg[0];
        ps_namee = dl_end[0];
        ps_nametag = dl_tag[0];
    }
    if (ps_kind == KD_MCALL) {
        ps_nameb = tk_beg[bt];
        ps_namee = tk_end[bt];
    }
    if (ps_kind == KD_OPEN) {
        t = bt;
        while (t <= et) {
            if (tk_kind[t] == TK_IDENT) {
                if (sp_kwt(t) == 0) {
                    ps_nameb = tk_beg[t];
                    ps_namee = tk_end[t];
                    t = et;
                }
            }
            t += 1;
        }
    }
    if (ps_kind == KD_TYPE) {
        if (ps_aggt >= 0) {
            if (sp_tagt(ps_tagkw) != 3) sp_members(ps_aggt, et);
        }
    }
    /* uses: every name in the piece, less keywords, its defines, its members, names after . and -> */
    n = -1;
    t = bt;
    while (t <= et) {
        if (tk_kind[t] == TK_DIR) {
            if (tk_sub[t] == DR_IF || tk_sub[t] == DR_ELIF) sp_use_text(tk_aux1[t], tk_end[t]);
            if (tk_sub[t] == DR_DEFINE) {
                if (tk_aux2[t] > tk_aux1[t]) {
                    if (t == ps_macro) {
                        if (ps_kind == KD_MACRO) sp_use_text(sp_macroparams(t), tk_end[t]);
                        if (ps_kind != KD_MACRO) sp_use_text(tk_aux2[t], tk_end[t]);
                    } else {
                        sp_use_text(tk_aux2[t], tk_end[t]);
                    }
                }
            }
            t += 1;
            continue;
        }
        if (tk_kind[t] == TK_IDENT) {
            tag = 0;
            if (n >= 0) tag = sp_tagt(n);
            if (sp_isp(n, CH_DOT) == 0) {
                if (sp_isp(n, PU_ARROW) == 0) sp_use(tk_beg[t], tk_end[t], tag);
            }
        }
        n = t;
        t += 1;
    }
    return 0;
}

long sp_tagword(long tag)
{
    if (tag == 1) return sp_s("struct.");
    if (tag == 2) return sp_s("union.");
    if (tag == 3) return sp_s("enum.");
    return 0;
}

/* ---------- records ---------- */
long sp_lineat(long x)
{
    while (sp_lnpos < x) {
        if (sp_at(sp_lnpos) == CH_NL) sp_lnnum += 1;
        sp_lnpos += 1;
    }
    return sp_lnnum;
}

long sp_kindname(long k)
{
    if (k == KD_FUNC) return sp_s("FUNC");
    if (k == KD_MACRO) return sp_s("MACRO");
    if (k == KD_TYPE) return sp_s("TYPE");
    if (k == KD_DECL) return sp_s("DECL");
    if (k == KD_DATA) return sp_s("DATA");
    if (k == KD_OPEN) return sp_s("OPEN");
    if (k == KD_STRAY) return sp_s("STRAY");
    if (k == KD_MCALL) return sp_s("MCALL");
    if (k == RK_SPACE) return sp_s("SPACE");
    if (k == RK_COND) return sp_s("COND");
    if (k == RK_INCLUDE) return sp_s("INCLUDE");
    if (k == RK_DIRECTIVE) return sp_s("DIRECTIVE");
    return sp_s("GARBAGE");
}

long sp_rechead(long kind, long b, long e)
{
    long lf;
    long ll;
    lf = sp_lineat(b);
    ll = lf;
    if (e - 1 > b) ll = sp_lineat(e - 1);
    sp_num(sp_recno);
    sp_c(CH_SP);
    sp_kindname(kind);
    sp_c(CH_SP);
    sp_num(b);
    sp_c(CH_SP);
    sp_num(e - b);
    sp_c(CH_SP);
    sp_num(lf);
    sp_c(CH_SP);
    sp_num(ll);
    sp_recno += 1;
    sp_cnt[kind] = sp_cnt[kind] + 1;
    return lf;
}

long sp_gaprec(long kind, long b, long e)
{
    if (e <= b) return 0;
    sp_rechead(kind, b, e);
    sp_c(CH_NL);
    return 0;
}

long sp_piecerec(long p, long b, long e, long csp)
{
    long lf;
    long k;
    long any;
    sp_scan(p);
    ps_kind = sp_kindof(p);
    sp_names(p);
    lf = sp_rechead(ps_kind, b, e);
    sp_s(" | name ");
    if (ps_namee > ps_nameb) {
        sp_tagword(ps_nametag);
        sp_r(ps_nameb, ps_namee);
    } else {
        sp_c(76);
        sp_num(lf);
    }
    sp_s(" | defines");
    if (sp_ndl == 0) sp_s(" -");
    k = 0;
    while (k < sp_ndl) {
        sp_c(CH_SP);
        sp_tagword(dl_tag[k]);
        sp_r(dl_beg[k], dl_end[k]);
        k += 1;
    }
    sp_s(" | uses");
    if (sp_nul == 0) sp_s(" -");
    k = 0;
    while (k < sp_nul) {
        sp_c(CH_SP);
        sp_tagword(ul_tag[k]);
        sp_r(ul_beg[k], ul_end[k]);
        k += 1;
    }
    sp_s(" | gate");
    any = 0;
    k = 0;
    while (k < GT_N) {
        if (ps_gate[k]) {
            sp_c(CH_SP);
            sp_gatename(k);
            any = 1;
        }
        k += 1;
    }
    if (any == 0) sp_s(" -");
    sp_s(" | cond");
    if (csp == 0) sp_s(" -");
    k = 0;
    while (k < csp) {
        sp_c(CH_SP);
        sp_c(76);
        sp_num(tk_line[gr_if[gs_g[k]]]);
        sp_c(CH_DOT);
        sp_num(gs_br[k]);
        k += 1;
    }
    sp_c(CH_NL);
    return 0;
}

/* the stack of conditional groups a token stands in */
long sp_condstep(long t, long csp)
{
    if (tk_sub[t] == DR_IF) {
        gs_g[csp] = tk_grp[t];
        gs_br[csp] = 0;
        return csp + 1;
    }
    if (tk_sub[t] == DR_ELIF || tk_sub[t] == DR_ELSE) {
        if (csp > 0) gs_br[csp - 1] = tk_br[t];
        return csp;
    }
    if (tk_sub[t] == DR_ENDIF) {
        if (csp > 0) return csp - 1;
    }
    return csp;
}

long sp_emit(void)
{
    long p;
    long tc;
    long t;
    long lim;
    long rb;
    long re;
    long b;
    long e;
    long csp;
    long kind;
    long s;
    sp_lnpos = 0;
    sp_lnnum = 1;
    sp_recno = 1;
    sp_pos = 0;
    tc = 0;
    csp = 0;
    p = 0;
    while (p <= sp_npc) {
        if (sp_err != 0) return sp_err;
        lim = sp_ntk;
        if (p < sp_npc) lim = pc_bt[p];
        while (tc < lim) {
            t = tc;
            if (tk_kind[t] == TK_DIR) {
                sp_gaprec(RK_SPACE, sp_pos, tk_beg[t]);
                s = tk_sub[t];
                kind = RK_DIRECTIVE;
                if (s == DR_IF || s == DR_ELIF || s == DR_ELSE || s == DR_ENDIF) kind = RK_COND;
                if (s == DR_INCLUDE) kind = RK_INCLUDE;
                sp_gaprec(kind, tk_beg[t], tk_end[t]);
                sp_pos = tk_end[t];
                csp = sp_condstep(t, csp);
                tc += 1;
            } else {
                rb = tk_beg[t];
                re = tk_end[t];
                tc += 1;
                while (tc < lim) {
                    if (tk_kind[tc] == TK_DIR) break;
                    re = tk_end[tc];
                    tc += 1;
                }
                sp_gaprec(RK_SPACE, sp_pos, rb);
                sp_gaprec(RK_GARBAGE, rb, re);
                sp_pos = re;
            }
        }
        if (p < sp_npc) {
            b = tk_beg[pc_bt[p]];
            e = tk_end[pc_et[p]];
            sp_gaprec(RK_SPACE, sp_pos, b);
            if (pc_kind[p] == KD_STRAY) {
                sp_gaprec(KD_STRAY, b, e);
            } else {
                sp_piecerec(p, b, e, csp);
            }
            sp_pos = e;
            while (tc <= pc_et[p]) {
                if (tk_kind[tc] == TK_DIR) csp = sp_condstep(tc, csp);
                tc += 1;
            }
        }
        p += 1;
    }
    sp_gaprec(RK_SPACE, sp_pos, sp_n);
    return sp_err;
}

long sp_total(void)
{
    long u;
    long g;
    u = 0;
    g = 0;
    while (g < sp_ngr) {
        if (gr_uneven[g]) u += 1;
        g += 1;
    }
    sp_s("TOTAL | bytes ");
    sp_num(sp_n);
    sp_s(" | records ");
    sp_num(sp_recno - 1);
    sp_s(" | pieces ");
    sp_num(sp_cnt[KD_FUNC] + sp_cnt[KD_MACRO] + sp_cnt[KD_TYPE] + sp_cnt[KD_DECL] + sp_cnt[KD_DATA] + sp_cnt[KD_OPEN] + sp_cnt[KD_MCALL]);
    sp_s(" | func ");
    sp_num(sp_cnt[KD_FUNC]);
    sp_s(" | macro ");
    sp_num(sp_cnt[KD_MACRO]);
    sp_s(" | type ");
    sp_num(sp_cnt[KD_TYPE]);
    sp_s(" | decl ");
    sp_num(sp_cnt[KD_DECL]);
    sp_s(" | data ");
    sp_num(sp_cnt[KD_DATA]);
    sp_s(" | open ");
    sp_num(sp_cnt[KD_OPEN]);
    sp_s(" | mcall ");
    sp_num(sp_cnt[KD_MCALL]);
    sp_s(" | stray ");
    sp_num(sp_cnt[KD_STRAY]);
    sp_s(" | garbage ");
    sp_num(sp_cnt[RK_GARBAGE]);
    sp_s(" | groups ");
    sp_num(sp_ngr);
    sp_s(" | uneven ");
    sp_num(u);
    sp_s(" | tokens ");
    sp_num(sp_ntk);
    sp_c(CH_NL);
    return 0;
}

long main(void)
{
    long k;
    sp_err = 0;
    sp_outn = 0;
    sp_nhs = 0;
    k = 0;
    while (k < 16) {
        sp_cnt[k] = 0;
        k += 1;
    }
    sp_input();
    if (sp_err != 0) return sp_err;
    sp_lex();
    if (sp_err != 0) return sp_err;
    sp_lines();
    sp_groups();
    if (sp_err != 0) return sp_err;
    sp_exclude();
    sp_cut();
    if (sp_err != 0) return sp_err;
    sp_extend();
    sp_emit();
    if (sp_err != 0) {
        sp_flush();
        return sp_err;
    }
    sp_total();
    sp_flush();
    return sp_err;
}
