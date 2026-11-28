/* NOTE 101 - THE TUNNEL MAP v1.2 | KCT | kct_cc stage 2A: stage 1.5 (kct/cc/stage1_5/kct_cc.c - the door table, no dead code) plus function-like macros INSIDE #if, by C99 6.10.3 (kct/cc/stage2a/STAGE2A_DESIGN_NOTE.txt); a function-like macro USED in code text is still refused 41, so the NEVER rows stand. Lines 3-2253 are layer6_m2/M2.c lines 1-2251 verbatim. */

/* NOTE 101 - THE TUNNEL MAP v1.2 | LAYER 6 STEP 6.2a | M2.c: the real compiler, written in C0 (A-20, A-33). v0 reproduces cc0's output byte for byte (A-32). */

/*
 * Reads C0 on stdin, writes M0 text on stdout (CALLING_CONVENTION.txt).
 * Pipeline:  m2 < prog.c | m0 | hex2 > prog
 * Version 0 (step 6.2a) was cc0's language and cc0's exact code choices.
 * Each later step adds one feature (M2C_DESIGN.txt section 4) and keeps
 * cc0(X) and m2(X) byte-identical for every C0 program X.
 * 6.2b: hex literals 0x / 0X with digits 0-9 a-f A-F (same limits as decimals).
 * 6.2c: for (A; B; C) S with any part empty, break, continue.
 * 6.2d: short and unsigned types; C's conversions; large literals; fixes
 *       cc0 defects D-1 (assignment value) and D-2 (return value) (A-42).
 *       A type is a code: size (1 2 4 8) plus 16 if unsigned (char is 1).
 * 6.2e: bitwise & | ^ ~ and shifts << >>; a conversion is skipped when the
 *       value is a plain number that already fits (identity).
 * 6.2f: += -= and ++ -- (prefix and postfix).
 * 6.2g: void functions, "return;", (void) parameter lists; a void value
 *       may not be used (error 20). void variables and void * wait for casts.
 * 6.2h: casts (type) expr; void * (no arithmetic or * on it without a cast).
 * 6.2i: sizeof(type), of type unsigned long (A-21: sizeof(type) only).
 * 6.2j: struct (System V layout), . and ->, & on any lvalue; no struct by
 *       value (A-35). A struct type code is 32 + its table index.
 * Errors: nothing on stdout; "m2: error E at byte P" on stderr; exit E,
 * with cc0's codes (1 3 4 5 9 10 20 21 22 23 24 25 26 27 28).
 * Written in C0 only (A-33): no structs, no for, no unsigned, no casts,
 * one table of locals per function, arrays of at most 1048576 elements.
 * Because of that last limit the 16 MiB output buffer is sixteen 1 MiB
 * arrays behind put_out and get_out.
 * Valid strict C too (gcc -std=c99 -pedantic -funsigned-char), for DDC (A-36).
 */

long sys_read(long fd, char *buf, long n);
long sys_write(long fd, char *buf, long n);
long sys_exit(long code);
long die(long e);
long to_digits(long v);
long put_out(long p, long c);
long get_out(long p);
long emit_byte(long c);
long emit_s(char *s);
long emit_dec(long v);
long emit_m(char *name, long len);
long emit_mn(char *name, long len, long v);
long emit_ml(char *name, long len, long n);
long emit_lbl(long n);
long new_label();
long put10(long v, long p);
long skip_line();
long skip_block();
long skip_space();
long lit_char();
long lex_char();
long lex_string();
long lex_number();
long hex_digit(long c);
long lex_hex();
long lex_ident();
long is_single(long c);
long lex_punct(long c);
long next_token();
long is_kw(char *s);
long expect(long c);
long tok_to_name();
long find_local();
long find_global();
long parse_type();
long elsize_t();
long bytes_t();
long slots_for();
long add_local();
long add_global();
long array_count();
long parse_toplevel();
long parse_stmt();
long parse_block();
long parse_if();
long parse_while();
long parse_for();
long parse_jump(long isbrk);
long parse_decl();
long emit_epi();
long ty_long();
long expr();
long assign();
long emit_store(long w);
long emit_load_ty();
long emit_bool();
long logor();
long logand();
long emit_cmp(char *set, char *uset, long lb, long lp);
long equality();
long relational();
long term();
long esize(long b, long p);
long emit_scale(long es);
long emit_op(long op);
long additive();
long unary();
long postfix();
long primary();
long peek_paren();
long prim_name();
long call();
long emit_hex(long d);
long emit_strings();
long emit_front();
long ty_int();
long promote(long b);
long common(long lb, long lp, long rb, long rp);
long emit_opconv(long ct, long lb, long lp);
long emit_conv(long b);
long emit_fit(long lb, long lp, long rb, long rp, long islit);
long bit_or();
long bit_xor();
long bit_and();
long shift_expr();
long bin_tail(long lb, long lp, char *op);
long incdec(long d, long post);
long void_stmt();
long void_value();
long kw_at(long p, long n, char *s);
long peek_type();
long cast_expr();
long size_of();
long tsize(long b);
long talign(long b);
long find_struct();
long add_struct();
long struct_body(long k);
long find_member(long k);
long member(long arrow);
long find_fn();
long add_fn(long rb, long rp);

char src[1048576];
long srclen;
long pos;
long tok;
long tval;
long tstart;
long tlen;
char o0[1048576];
char o1[1048576];
char o2[1048576];
char o3[1048576];
char o4[1048576];
char o5[1048576];
char o6[1048576];
char o7[1048576];
char o8[1048576];
char o9[1048576];
char o10[1048576];
char o11[1048576];
char o12[1048576];
char o13[1048576];
char o14[1048576];
char o15[1048576];
long outlen;
long code;
long pa;
long pb;
long pc;
long nstart;
long nlen;
char lnames[8192];
long lsize[256];
long lptr[256];
long lcnt[256];
long loff[256];
long nlocals;
long nslots;
long nparams;
char gnames[32768];
long gsize[1024];
long gptr[1024];
long gcnt[1024];
long gaddr[1024];
long ngl;
long gnext;
char pool[262144];
long starts[1024];
long lens[1024];
long nstr;
long poolen;
char namebuf[32];
long tbase;
long tptr;
long tcnt;
long tybase;
long typtr;
long ldpos;
long ldend;
long ldstore;
long labelno;
long framepos;
long brk_label;
long cont_label;
long ldlen;
long stmt_expr;
long fn_rbase;
long fn_rptr;
long litend;
long litval;
long voidseen;
long voidend;
long arrend;
char snames[8192];
long ssize[256];
long salign[256];
long sfirst[256];
long scount[256];
long sdone[256];
long nst;
char mnames[131072];
long mbase[4096];
long mptr[4096];
long mcnt[4096];
long moff[4096];
long nmem;
char fnames[131072];
long frt[4096];
long frp[4096];
long nfn;
char digits[32];

/* ---- errors ---- */
long die(long e) {
    long n;
    sys_write(2, "m2: error ", 10);
    n = to_digits(e);
    sys_write(2, digits + 32 - n, n);
    sys_write(2, " at byte ", 9);
    n = to_digits(pos);
    sys_write(2, digits + 32 - n, n);
    sys_write(2, "\n", 1);
    sys_exit(e);
    return 0;
}

/* v (not negative) as decimal digits ending at digits[31]; returns the count */
long to_digits(long v) {
    long n;
    n = 0;
    if (v == 0) {
        digits[31] = '0';
        return 1;
    }
    while (v > 0) {
        n = n + 1;
        digits[32 - n] = '0' + v % 10;
        v = v / 10;
    }
    return n;
}

/* ---- the output buffer: sixteen 1 MiB arrays (C0 arrays stop at 1048576) ---- */
long put_out(long p, long c) {
    long k;
    long r;
    k = p / 1048576;
    r = p % 1048576;
    if (k == 0) o0[r] = c;
    if (k == 1) o1[r] = c;
    if (k == 2) o2[r] = c;
    if (k == 3) o3[r] = c;
    if (k == 4) o4[r] = c;
    if (k == 5) o5[r] = c;
    if (k == 6) o6[r] = c;
    if (k == 7) o7[r] = c;
    if (k == 8) o8[r] = c;
    if (k == 9) o9[r] = c;
    if (k == 10) o10[r] = c;
    if (k == 11) o11[r] = c;
    if (k == 12) o12[r] = c;
    if (k == 13) o13[r] = c;
    if (k == 14) o14[r] = c;
    if (k == 15) o15[r] = c;
    return 0;
}

long get_out(long p) {
    long k;
    long r;
    k = p / 1048576;
    r = p % 1048576;
    if (k == 0) return o0[r];
    if (k == 1) return o1[r];
    if (k == 2) return o2[r];
    if (k == 3) return o3[r];
    if (k == 4) return o4[r];
    if (k == 5) return o5[r];
    if (k == 6) return o6[r];
    if (k == 7) return o7[r];
    if (k == 8) return o8[r];
    if (k == 9) return o9[r];
    if (k == 10) return o10[r];
    if (k == 11) return o11[r];
    if (k == 12) return o12[r];
    if (k == 13) return o13[r];
    if (k == 14) return o14[r];
    return o15[r];
}

/* ---- emitting text, counting code bytes ---- */
long emit_byte(long c) {
    if (outlen >= 16777216) die(10);
    put_out(outlen, c);
    outlen = outlen + 1;
    return 0;
}

long emit_s(char *s) {
    while (*s) {
        emit_byte(*s);
        s = s + 1;
    }
    return 0;
}

long emit_dec(long v) {
    long n;
    long i;
    if (v < 0) {
        emit_byte('-');
        v = -v;
    }
    n = to_digits(v);
    i = 32 - n;
    while (i < 32) {
        emit_byte(digits[i]);
        i = i + 1;
    }
    return 0;
}

long emit_m(char *name, long len) {
    emit_s(name);
    emit_byte('\n');
    code = code + len;
    return 0;
}

long emit_mn(char *name, long len, long v) {
    emit_s(name);
    emit_s(" %");
    emit_dec(v);
    emit_byte('\n');
    code = code + len + 4;
    return 0;
}

long emit_ml(char *name, long len, long n) {
    emit_s(name);
    emit_s(" @l_");
    emit_dec(n);
    emit_byte('\n');
    code = code + len + 4;
    return 0;
}

long emit_lbl(long n) {
    emit_s(":l_");
    emit_dec(n);
    emit_byte('\n');
    return 0;
}

long new_label() {
    labelno = labelno + 1;
    return labelno;
}

/* writes v as 10 digits after the '%' at output position p */
long put10(long v, long p) {
    long i;
    i = 10;
    while (i > 0) {
        put_out(p + i, '0' + v % 10);
        v = v / 10;
        i = i - 1;
    }
    return 0;
}

/* ---- the character reader (lexer) ---- */
long skip_line() {
    long c;
    c = 0;
    while (pos < srclen && c != '\n') {
        c = src[pos];
        pos = pos + 1;
    }
    return 0;
}

long skip_block() {
    long done;
    pos = pos + 2;
    done = 0;
    while (!done) {
        if (pos >= srclen) die(21);
        if (src[pos] == '*') {
            pos = pos + 1;
            if (pos >= srclen) die(21);
            if (src[pos] == '/') {
                pos = pos + 1;
                done = 1;
            }
        } else {
            pos = pos + 1;
        }
    }
    return 0;
}

long skip_space() {
    long go;
    long c;
    go = 1;
    while (go) {
        go = 0;
        if (pos < srclen) {
            c = src[pos];
            if (c == ' ' || c == '\t' || c == '\n' || c == 13) {
                pos = pos + 1;
                go = 1;
            } else {
                if (c == '/') {
                    if (src[pos + 1] == '/') {
                        skip_line();
                        go = 1;
                    } else {
                        if (src[pos + 1] == '*') {
                            skip_block();
                            go = 1;
                        }
                    }
                }
            }
        }
    }
    return 0;
}

long lit_char() {
    long c;
    if (pos >= srclen) die(26);
    c = src[pos];
    pos = pos + 1;
    if (c == '\n') die(26);
    if (c != '\\') return c;
    if (pos >= srclen) die(26);
    c = src[pos];
    pos = pos + 1;
    if (c == 'n') return 10;
    if (c == 't') return 9;
    if (c == '0') return 0;
    if (c == '\\' || c == '\'' || c == '"') return c;
    die(26);
    return 0;
}

long lex_char() {
    pos = pos + 1;
    tval = lit_char();
    if (src[pos] != '\'') die(26);
    pos = pos + 1;
    tok = 1;
    return 0;
}

long lex_string() {
    long go;
    long b;
    pos = pos + 1;
    if (nstr >= 1024) die(27);
    starts[nstr] = poolen;
    go = 1;
    while (go) {
        if (pos >= srclen) die(26);
        if (src[pos] == '"') {
            go = 0;
        } else {
            b = lit_char();
            if (poolen >= 262144) die(27);
            pool[poolen] = b;
            poolen = poolen + 1;
        }
    }
    pos = pos + 1;
    lens[nstr] = poolen - starts[nstr];
    tval = nstr;
    nstr = nstr + 1;
    tok = 4;
    return 0;
}

long lex_number() {
    long c;
    if (src[pos] == '0' && (src[pos + 1] == 'x' || src[pos + 1] == 'X')) return lex_hex();
    tok = 1;
    tval = 0;
    c = src[pos];
    while (c >= '0' && c <= '9') {
        if (pos - tstart < 18) tval = tval * 10 + c - '0';
        pos = pos + 1;
        c = src[pos];
    }
    if (pos - tstart > 18) die(22);
    return 0;
}

/* 6.2b: the value of one hex digit, or -1 */
long hex_digit(long c) {
    if (c >= '0' && c <= '9') return c - '0';
    if (c >= 'a' && c <= 'f') return c - 'a' + 10;
    if (c >= 'A' && c <= 'F') return c - 'A' + 10;
    return -1;
}

/* 6.2b: 0x or 0X, then 1 to 15 hex digits (15 cannot overflow a long).
   The value limits are the decimal ones, checked where the number is used. */
long lex_hex() {
    long d;
    long nd;
    tok = 1;
    tval = 0;
    nd = 0;
    pos = pos + 2;
    d = hex_digit(src[pos]);
    while (d >= 0) {
        if (nd < 15) tval = tval * 16 + d;
        nd = nd + 1;
        pos = pos + 1;
        d = hex_digit(src[pos]);
    }
    if (nd == 0) die(22);
    if (nd > 15) die(22);
    return 0;
}

long lex_ident() {
    long c;
    tok = 2;
    pos = pos + 1;
    c = src[pos];
    while (c == '_' || (c >= '0' && c <= '9') || (c >= 'a' && c <= 'z')) {
        pos = pos + 1;
        c = src[pos];
    }
    if (c >= 'A' && c <= 'Z') die(5);
    tlen = pos - tstart;
    if (tlen > 28) die(5);
    return 0;
}

long is_single(long c) {
    if (c == '(' || c == ')' || c == '{' || c == '}' || c == ';' || c == ',') return 1;
    if (c == '*' || c == '+' || c == '-' || c == '/' || c == '%' || c == '<') return 1;
    if (c == '>' || c == '=' || c == '!' || c == '&' || c == '[' || c == ']') return 1;
    if (c == '|' || c == '^' || c == '~' || c == '.') return 1;
    return 0;
}

long lex_punct(long c) {
    long d;
    tval = c;
    tok = 3;
    d = src[pos + 1];
    if (d == '=' && (c == '=' || c == '!' || c == '<' || c == '>' || c == '+' || c == '-')) {
        tval = c + 15616;
        pos = pos + 2;
        return 0;
    }
    if (c == '&' && d == '&') {
        tval = 9766;
        pos = pos + 2;
        return 0;
    }
    if (c == '|' && d == '|') {
        tval = 31868;
        pos = pos + 2;
        return 0;
    }
    if (c == '-' && d == '>') {
        tval = 11582;
        pos = pos + 2;
        return 0;
    }
    if ((c == '<' || c == '>' || c == '+' || c == '-') && d == c) {
        tval = c * 257;
        pos = pos + 2;
        return 0;
    }
    if (!is_single(c)) die(1);
    pos = pos + 1;
    return 0;
}

long next_token() {
    long c;
    skip_space();
    if (pos >= srclen) {
        tok = 0;
        return 0;
    }
    c = src[pos];
    tstart = pos;
    if (c == '\'') return lex_char();
    if (c == '"') return lex_string();
    if (c >= '0' && c <= '9') return lex_number();
    if (c >= 'a' && c <= 'z') return lex_ident();
    if (c == '_') die(5);
    if (c >= 'A' && c <= 'Z') die(5);
    return lex_punct(c);
}

long is_kw(char *s) {
    long i;
    if (tok != 2) return 0;
    i = 0;
    while (s[i]) {
        if (src[tstart + i] != s[i]) return 0;
        i = i + 1;
    }
    return i == tlen;
}

long expect(long c) {
    if (tok != 3) die(20);
    if (tval != c) die(20);
    return next_token();
}

/* ---- names ---- */
long tok_to_name() {
    long i;
    i = 0;
    while (i < 32) {
        namebuf[i] = 0;
        i = i + 1;
    }
    i = 0;
    while (i < tlen) {
        namebuf[i] = src[tstart + i];
        i = i + 1;
    }
    return 0;
}

long find_local() {
    long k;
    long i;
    long same;
    tok_to_name();
    k = 0;
    while (k < nlocals) {
        i = 0;
        same = 1;
        while (i < 32) {
            if (lnames[k * 32 + i] != namebuf[i]) same = 0;
            i = i + 1;
        }
        if (same) return k;
        k = k + 1;
    }
    return -1;
}

long find_global() {
    long gk;
    long gi;
    long gsame;
    tok_to_name();
    gk = 0;
    while (gk < ngl) {
        gi = 0;
        gsame = 1;
        while (gi < 32) {
            if (gnames[gk * 32 + gi] != namebuf[gi]) gsame = 0;
            gi = gi + 1;
        }
        if (gsame) return gk;
        gk = gk + 1;
    }
    return -1;
}

/* 6.2d: the functions table - each function's return type, from its first
   prototype or definition, so a call has its C type; 4096 names (error 28) */
long find_fn() {
    long fk;
    long fi2;
    long fsame;
    tok_to_name();
    fk = 0;
    while (fk < nfn) {
        fi2 = 0;
        fsame = 1;
        while (fi2 < 32) {
            if (fnames[fk * 32 + fi2] != namebuf[fi2]) fsame = 0;
            fi2 = fi2 + 1;
        }
        if (fsame) return fk;
        fk = fk + 1;
    }
    return -1;
}

long add_fn(long rb, long rp) {
    long st;
    long sl;
    long fj;
    st = tstart;
    sl = tlen;
    tstart = nstart;
    tlen = nlen;
    if (find_fn() < 0) {
        if (nfn >= 4096) die(28);
        fj = 0;
        while (fj < 32) {
            fnames[nfn * 32 + fj] = namebuf[fj];
            fj = fj + 1;
        }
        frt[nfn] = rb;
        frp[nfn] = rp;
        nfn = nfn + 1;
    }
    tstart = st;
    tlen = sl;
    return 0;
}

/* ---- types and declarations ---- */
long parse_type() {
    long u;
    long sk;
    u = 0;
    if (is_kw("struct")) {
        next_token();
        if (tok != 2) die(20);
        sk = find_struct();
        if (sk < 0) sk = add_struct();
        tbase = 32 + sk;
        next_token();
        tptr = 0;
        while (tok == 3 && tval == '*') {
            tptr = tptr + 1;
            next_token();
        }
        return 1;
    }
    if (is_kw("unsigned")) {
        u = 16;
        next_token();
    }
    if (is_kw("long")) {
        tbase = 8;
        next_token();
    } else {
        if (is_kw("int")) {
            tbase = 4;
            next_token();
        } else {
            if (is_kw("short")) {
                tbase = 2;
                next_token();
            } else {
                if (is_kw("char")) {
                    tbase = 1;
                    next_token();
                } else {
                    if (is_kw("void")) {
                        if (u) die(20);
                        tbase = 0;
                        next_token();
                    } else {
                        if (!u) return 0;
                        tbase = 4;
                    }
                }
            }
        }
    }
    if (u && tbase != 1) tbase = tbase + 16;
    tptr = 0;
    while (tok == 3 && tval == '*') {
        tptr = tptr + 1;
        next_token();
    }
    return 1;
}

long elsize_t() {
    if (tptr != 0) return 8;
    return tsize(tbase);
}

long bytes_t() {
    if (tcnt == 0) return elsize_t();
    return tcnt * elsize_t();
}

long slots_for() {
    if (tcnt == 0 && (tptr != 0 || tbase < 32)) return 1;
    return (bytes_t() + 7) / 8;
}

long add_local() {
    long i;
    if (find_local() >= 0) die(23);
    if (nlocals >= 256) die(24);
    i = 0;
    while (i < 32) {
        lnames[nlocals * 32 + i] = namebuf[i];
        i = i + 1;
    }
    lsize[nlocals] = tbase;
    lptr[nlocals] = tptr;
    lcnt[nlocals] = tcnt;
    nlocals = nlocals + 1;
    return nlocals - 1;
}

long add_global() {
    long st;
    long sl;
    long gj;
    long addr;
    st = tstart;
    sl = tlen;
    tstart = nstart;
    tlen = nlen;
    if (find_global() >= 0) die(23);
    if (ngl >= 1024) die(28);
    gj = 0;
    while (gj < 32) {
        gnames[ngl * 32 + gj] = namebuf[gj];
        gj = gj + 1;
    }
    gsize[ngl] = tbase;
    gptr[ngl] = tptr;
    gcnt[ngl] = tcnt;
    addr = (gnext + 7) / 8 * 8;
    gaddr[ngl] = addr;
    gnext = addr + bytes_t();
    ngl = ngl + 1;
    tstart = st;
    tlen = sl;
    return 0;
}

long array_count() {
    next_token();
    if (tok != 1) die(20);
    if (tval == 0) die(20);
    if (tval > 1048576) die(22);
    tcnt = tval;
    next_token();
    return expect(']');
}

long parse_toplevel() {
    long go;
    long k;
    long ni;
    long rb0;
    long rp0;
    if (!parse_type()) die(20);
    rb0 = tbase;
    rp0 = tptr;
    if (rb0 >= 32 && rp0 == 0 && tok == 3 && tval == '{') {
        struct_body(rb0 - 32);
        return expect(';');
    }
    if (rb0 >= 32 && tok == 3 && tval == ';') return next_token();
    if (tok != 2) die(20);
    nstart = tstart;
    nlen = tlen;
    next_token();
    if (tok == 3 && tval == '(') {
        if (rb0 >= 32 && rp0 == 0) die(20);
        add_fn(rb0, rp0);
        fn_rbase = rb0;
        fn_rptr = rp0;
        next_token();
        nlocals = 0;
        nslots = 0;
        nparams = 0;
        go = !(tok == 3 && tval == ')');
        while (go) {
            if (!parse_type()) die(20);
            if (tbase >= 32 && tptr == 0) die(20);
            if (tbase == 0 && tptr == 0) {
                if (nparams != 0 || !(tok == 3 && tval == ')')) die(20);
            }
            if (tok == 2) {
                tcnt = 0;
                add_local();
                nparams = nparams + 1;
                next_token();
            }
            if (tok != 3) die(20);
            if (tval == ')') {
                go = 0;
            } else {
                if (tval != ',') die(20);
                next_token();
            }
        }
        next_token();
        k = 0;
        while (k < nparams) {
            loff[k] = (nparams - k) * 8 + 8;
            k = k + 1;
        }
        if (tok == 3 && tval == ';') return next_token();
        expect('{');
        emit_s(":fn_");
        ni = 0;
        while (ni < nlen) {
            emit_byte(src[nstart + ni]);
            ni = ni + 1;
        }
        emit_byte('\n');
        emit_m("push_rbp", 1);
        emit_m("mov_rbp_rsp", 3);
        emit_s("sub_rsp_imm32 ");
        framepos = outlen;
        emit_s("%0000000000\n");
        code = code + 7;
        while (!(tok == 3 && tval == '}')) {
            if (tok == 0) die(20);
            parse_stmt();
        }
        next_token();
        emit_mn("mov_rax_imm32", 3, 0);
        emit_epi();
        put10(nslots * 8, framepos);
        return 0;
    }
    tcnt = 0;
    if (rb0 == 0 && rp0 == 0) die(20);
    if (rb0 >= 32 && rp0 == 0 && !sdone[rb0 - 32]) die(20);
    if (tok != 3) die(20);
    if (tval == '[') array_count();
    expect(';');
    return add_global();
}

/* ---- statements ---- */
long emit_epi() {
    emit_m("mov_rsp_rbp", 3);
    emit_m("pop_rbp", 1);
    emit_m("ret", 1);
    return 0;
}

long parse_stmt() {
    if (tok == 3 && tval == '{') return parse_block();
    if (is_kw("if")) return parse_if();
    if (is_kw("while")) return parse_while();
    if (is_kw("for")) return parse_for();
    if (is_kw("break")) return parse_jump(1);
    if (is_kw("continue")) return parse_jump(0);
    if (parse_type()) return parse_decl();
    if (is_kw("return")) {
        next_token();
        if (tok == 3 && tval == ';') {
            if (fn_rbase != 0 || fn_rptr != 0) die(20);
            emit_epi();
            return next_token();
        }
        if (fn_rbase == 0 && fn_rptr == 0) die(20);
        voidseen = 0;
        expr();
        void_value();
        emit_fit(fn_rbase, fn_rptr, tybase, typtr, outlen == litend);
        emit_epi();
        return expect(';');
    }
    voidseen = 0;
    stmt_expr = 1;
    expr();
    void_stmt();
    return expect(';');
}

/* 6.2g: a void call may stand alone as a whole statement (its code is the
   last emitted and the only void call); any use of its value is error 20 */
long void_stmt() {
    if (voidseen > 1) die(20);
    if (voidseen == 1 && voidend != outlen) die(20);
    return 0;
}

long void_value() {
    if (voidseen) die(20);
    if (tybase >= 32 && typtr == 0) die(20);
    return 0;
}

/* 6.2h: is the word of length n at source position p exactly s? */
long kw_at(long p, long n, char *s) {
    long i;
    i = 0;
    while (s[i]) {
        if (i >= n) return 0;
        if (src[p + i] != s[i]) return 0;
        i = i + 1;
    }
    return i == n;
}

/* 6.2h: just after '(' - is the next word a type keyword? It reads source
   bytes only: no token is consumed and no string is registered */
long peek_type() {
    long p;
    long n;
    long c;
    p = pos;
    c = src[p];
    while (c == ' ' || c == '\t' || c == '\n' || c == 13) {
        p = p + 1;
        c = src[p];
    }
    n = 0;
    while ((c >= 'a' && c <= 'z') || (c >= '0' && c <= '9') || c == '_') {
        n = n + 1;
        c = src[p + n];
    }
    if (kw_at(p, n, "long") || kw_at(p, n, "int") || kw_at(p, n, "short")) return 1;
    if (kw_at(p, n, "char") || kw_at(p, n, "unsigned") || kw_at(p, n, "void")) return 1;
    return 0;
}

/* 6.2h: (type) expression. The value is converted as assignment converts
   it; a pointer type needs no code; the result is not an lvalue. (void) e
   discards the value: e may then stand only as a whole statement */
long cast_expr() {
    long cb;
    long cp;
    long rb3;
    long rp3;
    long rl3;
    next_token();
    if (!parse_type()) die(20);
    cb = tbase;
    cp = tptr;
    expect(')');
    unary();
    rl3 = outlen == litend;
    rb3 = tybase;
    rp3 = typtr;
    if (cb == 0 && cp == 0) {
        voidseen = voidseen + 1;
        voidend = outlen;
    } else {
        emit_fit(cb, cp, rb3, rp3, rl3);
    }
    ldend = 0;
    tybase = cb;
    typtr = cp;
    return 0;
}

/* 6.2j: size and alignment of a type code; structs come from the table */
long tsize(long b) {
    if (b >= 32) return ssize[b - 32];
    return b % 16;
}

long talign(long b) {
    if (b >= 32) return salign[b - 32];
    return b % 16;
}

/* 6.2j: the struct tag table (256 tags; full is error 28) */
long find_struct() {
    long sk2;
    long si2;
    long ssame;
    tok_to_name();
    sk2 = 0;
    while (sk2 < nst) {
        si2 = 0;
        ssame = 1;
        while (si2 < 32) {
            if (snames[sk2 * 32 + si2] != namebuf[si2]) ssame = 0;
            si2 = si2 + 1;
        }
        if (ssame) return sk2;
        sk2 = sk2 + 1;
    }
    return -1;
}

long add_struct() {
    long sj;
    if (nst >= 256) die(28);
    sj = 0;
    while (sj < 32) {
        snames[nst * 32 + sj] = namebuf[sj];
        sj = sj + 1;
    }
    nst = nst + 1;
    return nst - 1;
}

/* 6.2j: the members of struct k (4096 members in all; full is error 28) */
long find_member(long k) {
    long mk;
    long mi2;
    long msame;
    tok_to_name();
    mk = sfirst[k];
    while (mk < sfirst[k] + scount[k]) {
        mi2 = 0;
        msame = 1;
        while (mi2 < 32) {
            if (mnames[mk * 32 + mi2] != namebuf[mi2]) msame = 0;
            mi2 = mi2 + 1;
        }
        if (msame) return mk;
        mk = mk + 1;
    }
    return -1;
}

/* 6.2j: struct tag { members }; System V x86-64 layout: each member at the
   next multiple of its alignment; the size rounds up to the largest
   alignment. A member may point to an incomplete struct (even its own),
   but may not be one */
long struct_body(long k) {
    long off;
    long al;
    long mb;
    long mp;
    long msz;
    long mal;
    long mi3;
    if (sdone[k]) die(23);
    next_token();
    sfirst[k] = nmem;
    scount[k] = 0;
    off = 0;
    al = 1;
    while (!(tok == 3 && tval == '}')) {
        if (!parse_type()) die(20);
        mb = tbase;
        mp = tptr;
        if (mb == 0 && mp == 0) die(20);
        if (mb >= 32 && mp == 0 && !sdone[mb - 32]) die(20);
        if (tok != 2) die(20);
        if (find_member(k) >= 0) die(23);
        if (nmem >= 4096) die(28);
        mi3 = 0;
        while (mi3 < 32) {
            mnames[nmem * 32 + mi3] = namebuf[mi3];
            mi3 = mi3 + 1;
        }
        next_token();
        tcnt = 0;
        if (tok == 3 && tval == '[') array_count();
        msz = 8;
        mal = 8;
        if (mp == 0) {
            msz = tsize(mb);
            mal = talign(mb);
        }
        if (tcnt != 0) msz = msz * tcnt;
        off = (off + mal - 1) / mal * mal;
        mbase[nmem] = mb;
        mptr[nmem] = mp;
        mcnt[nmem] = tcnt;
        moff[nmem] = off;
        off = off + msz;
        if (mal > al) al = mal;
        nmem = nmem + 1;
        scount[k] = scount[k] + 1;
        expect(';');
    }
    next_token();
    if (scount[k] == 0) die(20);
    ssize[k] = (off + al - 1) / al * al;
    salign[k] = al;
    sdone[k] = 1;
    return 0;
}

/* 6.2j: . (arrow 0) on a struct value, whose address is in rax, or ->
   (arrow 1) on a pointer to a struct. rax becomes the member's address;
   the member is then loaded, unless it is an array (it decays to a
   pointer) or a struct (it stays an address). Unknown member: error 25 */
long member(long arrow) {
    long mk2;
    long k2;
    if (arrow) {
        if (typtr != 1 || tybase < 32) die(20);
    } else {
        if (typtr != 0 || tybase < 32) die(20);
    }
    k2 = tybase - 32;
    if (!sdone[k2]) die(20);
    next_token();
    if (tok != 2) die(20);
    mk2 = find_member(k2);
    if (mk2 < 0) die(25);
    if (moff[mk2] != 0) emit_mn("add_rax_imm32", 2, moff[mk2]);
    tybase = mbase[mk2];
    typtr = mptr[mk2];
    next_token();
    if (mcnt[mk2] != 0) {
        typtr = typtr + 1;
        arrend = outlen;
        ldend = 0;
        return 0;
    }
    return emit_load_ty();
}

/* 6.2i: sizeof(type) - a constant of type unsigned long (24); it counts as
   a plain number, so a conversion that keeps it unchanged is skipped */
long size_of() {
    long sz;
    next_token();
    expect('(');
    if (!parse_type()) die(20);
    if (tbase == 0 && tptr == 0) die(20);
    tcnt = 0;
    sz = elsize_t();
    emit_mn("mov_rax_imm32", 3, sz);
    litend = outlen;
    litval = sz;
    tybase = 24;
    typtr = 0;
    return expect(')');
}

long parse_block() {
    next_token();
    while (!(tok == 3 && tval == '}')) {
        if (tok == 0) die(20);
        parse_stmt();
    }
    return next_token();
}

long parse_if() {
    long le;
    long lf;
    next_token();
    expect('(');
    voidseen = 0;
    expr();
    void_value();
    expect(')');
    le = new_label();
    emit_m("test_rax_rax", 3);
    emit_ml("je_rel32", 2, le);
    parse_stmt();
    if (is_kw("else")) {
        lf = new_label();
        emit_ml("jmp_rel32", 1, lf);
        emit_lbl(le);
        next_token();
        parse_stmt();
        return emit_lbl(lf);
    }
    return emit_lbl(le);
}

/* 6.2c: each loop keeps the outer loop's break and continue labels in its
   own locals and restores them after its body (0 = not inside a loop) */
long parse_while() {
    long lt;
    long lx;
    long sb;
    long sc;
    next_token();
    lt = new_label();
    emit_lbl(lt);
    lx = new_label();
    expect('(');
    voidseen = 0;
    expr();
    void_value();
    expect(')');
    emit_m("test_rax_rax", 3);
    emit_ml("je_rel32", 2, lx);
    sb = brk_label;
    sc = cont_label;
    brk_label = lx;
    cont_label = lt;
    parse_stmt();
    brk_label = sb;
    cont_label = sc;
    emit_ml("jmp_rel32", 1, lt);
    return emit_lbl(lx);
}

/* 6.2c: for (A; B; C) S in one pass. C is read before S but must run after
   it, so: A; top: B, exit if false; jump body; cont: C; jump top;
   body: S; jump cont; exit. Empty B loops forever. A declaration in A is
   error 20 (no block scopes). */
long parse_for() {
    long ltop;
    long lexit;
    long lbody;
    long lcont;
    long sb;
    long sc;
    next_token();
    expect('(');
    if (is_kw("long") || is_kw("int") || is_kw("char")) die(20);
    voidseen = 0;
    stmt_expr = 1;
    if (!(tok == 3 && tval == ';')) expr();
    stmt_expr = 0;
    void_stmt();
    expect(';');
    ltop = new_label();
    emit_lbl(ltop);
    lexit = new_label();
    lbody = new_label();
    lcont = new_label();
    if (!(tok == 3 && tval == ';')) {
        voidseen = 0;
        expr();
        void_value();
        emit_m("test_rax_rax", 3);
        emit_ml("je_rel32", 2, lexit);
    }
    expect(';');
    emit_ml("jmp_rel32", 1, lbody);
    emit_lbl(lcont);
    voidseen = 0;
    stmt_expr = 1;
    if (!(tok == 3 && tval == ')')) expr();
    stmt_expr = 0;
    void_stmt();
    expect(')');
    emit_ml("jmp_rel32", 1, ltop);
    emit_lbl(lbody);
    sb = brk_label;
    sc = cont_label;
    brk_label = lexit;
    cont_label = lcont;
    parse_stmt();
    brk_label = sb;
    cont_label = sc;
    emit_ml("jmp_rel32", 1, lcont);
    return emit_lbl(lexit);
}

/* 6.2c: break (isbrk 1) or continue (isbrk 0); outside a loop: error 20 */
long parse_jump(long isbrk) {
    long target;
    if (isbrk) {
        target = brk_label;
    } else {
        target = cont_label;
    }
    if (target == 0) die(20);
    next_token();
    emit_ml("jmp_rel32", 1, target);
    return expect(';');
}

long parse_decl() {
    long di;
    if (tbase == 0 && tptr == 0) die(20);
    if (tbase >= 32 && tptr == 0 && !sdone[tbase - 32]) die(20);
    if (tok != 2) die(20);
    tcnt = 0;
    di = add_local();
    next_token();
    if (tok == 3 && tval == '[') array_count();
    lcnt[di] = tcnt;
    nslots = nslots + slots_for();
    loff[di] = -(nslots * 8);
    return expect(';');
}

/* ---- expressions: code leaves the value in rax, the type in tybase/typtr ---- */
long ty_long() {
    tybase = 8;
    typtr = 0;
    return 0;
}

long expr() {
    return assign();
}

/* assignment by "undo the last load" (CC0_PLAN 4b.2) */
long assign() {
    long sw;
    long sb;
    long sp;
    long top;
    long rb2;
    long rp2;
    long rl2;
    long cop;
    long ct2;
    top = stmt_expr;
    stmt_expr = 0;
    logor();
    /* 6.2f: += (15659) and -= (15661): address kept on the stack, the old
       value loaded, the right side added or subtracted with C's
       conversions (pointers scaled), the result stored */
    if (tok == 3 && (tval == 15659 || tval == 15661)) {
        cop = tval;
        if (ldend != outlen) die(20);
        outlen = ldpos;
        code = code - ldlen;
        ldend = 0;
        sw = ldstore;
        sb = tybase;
        sp = typtr;
        emit_m("push_rax", 1);
        emit_load_ty();
        ldend = 0;
        emit_m("push_rax", 1);
        next_token();
        assign();
        ct2 = 8;
        if (sp != 0) {
            emit_scale(esize(sb, sp));
            emit_m("pop_rbx", 1);
        } else {
            ct2 = common(sb, 0, tybase, typtr);
            emit_m("pop_rbx", 1);
            emit_opconv(ct2, sb, 0);
        }
        if (cop == 15659) {
            emit_op('+');
        } else {
            emit_op('-');
        }
        if (sp == 0 && ct2 == 20) emit_m("zext_32", 2);
        emit_m("pop_rbx", 1);
        emit_store(sw);
        tybase = sb;
        typtr = sp;
        ldend = 0;
        if (!top) emit_fit(sb, sp, ct2, 0, 0);
        return 0;
    }
    if (tok == 3 && tval == '=') {
        if (ldend != outlen) die(20);
        outlen = ldpos;
        code = code - ldlen;
        ldend = 0;
        sw = ldstore;
        sb = tybase;
        sp = typtr;
        emit_m("push_rax", 1);
        next_token();
        assign();
        rl2 = outlen == litend;
        emit_m("pop_rbx", 1);
        rb2 = tybase;
        rp2 = typtr;
        if (rb2 >= 32 && rp2 == 0) die(20);
        tybase = sb;
        typtr = sp;
        emit_store(sw);
        if (!top) emit_fit(sb, sp, rb2, rp2, rl2);
    }
    return 0;
}

long emit_store(long w) {
    if (w == 1) return emit_m("store_8", 2);
    if (w == 2) return emit_m("store_16", 3);
    if (w == 4) return emit_m("store_32", 2);
    return emit_m("store_64", 3);
}

/* 6.2d: each type loads with its own width and extension; ldlen is the
   load's code size, so assignment can undo it exactly */
long emit_load_ty() {
    long b;
    if (typtr == 0 && tybase >= 32) { ldend = 0; return 0; }
    ldpos = outlen;
    b = tybase;
    if (typtr != 0) b = 8;
    if (b == 1) {
        emit_m("load_u8", 3);
        ldstore = 1;
        ldlen = 3;
    }
    if (b == 2) {
        emit_m("load_s16", 4);
        ldstore = 2;
        ldlen = 4;
    }
    if (b == 18) {
        emit_m("load_u16", 3);
        ldstore = 2;
        ldlen = 3;
    }
    if (b == 4) {
        emit_m("load_s32", 3);
        ldstore = 4;
        ldlen = 3;
    }
    if (b == 20) {
        emit_m("load_u32", 2);
        ldstore = 4;
        ldlen = 2;
    }
    if (b == 8 || b == 24) {
        emit_m("load_64", 3);
        ldstore = 8;
        ldlen = 3;
    }
    ldend = outlen;
    return 0;
}

/* 6.2d: types. Codes: 1 char (unsigned), 2 short, 4 int, 8 long, 18
   unsigned short, 20 unsigned int, 24 unsigned long. In rax every value is
   kept as its exact C value: signed types sign-extended, unsigned types
   zero-extended. */
long ty_int() {
    tybase = 4;
    typtr = 0;
    return 0;
}

/* C's integer promotion: char, short and unsigned short become int */
long promote(long b) {
    if (b >= 32) die(20);
    if (b == 1 || b == 2 || b == 18) return 4;
    return b;
}

/* C's usual arithmetic conversions for two operands (int 32, long 64);
   pointers keep cc0's signed 64-bit treatment */
long common(long lb, long lp, long rb, long rp) {
    long pa2;
    long pb2;
    if (lp != 0 || rp != 0) return 8;
    pa2 = promote(lb);
    pb2 = promote(rb);
    if (pa2 == 24 || pb2 == 24) return 24;
    if (pa2 == 8 || pb2 == 8) return 8;
    if (pa2 == 20 || pb2 == 20) return 20;
    return 4;
}

/* after pop_rbx (left in rbx, right in rax): when the common type is
   unsigned int, an int operand becomes unsigned int (low 32 bits) */
long emit_opconv(long ct, long lb, long lp) {
    if (ct != 20) return 0;
    if (typtr == 0 && promote(tybase) == 4) emit_m("zext_32", 2);
    if (lp == 0 && promote(lb) == 4) {
        emit_m("xchg_rax_rbx", 2);
        emit_m("zext_32", 2);
        emit_m("xchg_rax_rbx", 2);
    }
    return 0;
}

/* rax becomes the C value of type b (8-byte types need nothing) */
long emit_conv(long b) {
    if (b == 1) return emit_m("zext_8", 3);
    if (b == 2) return emit_m("sext_16", 4);
    if (b == 18) return emit_m("zext_16", 3);
    if (b == 4) return emit_m("sext_32", 3);
    if (b == 20) return emit_m("zext_32", 2);
    return 0;
}

/* convert rax from type (rb, rp) to type (lb, lp), unless every value of
   the first already fits the second unchanged (fixes D-1 and D-2).
   6.2e: islit = the value is exactly a plain number (litval, never
   negative); if it fits the target, the conversion is an identity and is
   skipped */
long emit_fit(long lb, long lp, long rb, long rp, long islit) {
    if (lp != 0) return 0;
    if (lb % 16 == 8) return 0;
    if (islit) {
        if (lb == 1 && litval <= 255) return 0;
        if (lb == 2 && litval <= 32767) return 0;
        if (lb == 18 && litval <= 65535) return 0;
        if (lb == 4 || lb == 20) return 0;
    }
    if (rp == 0) {
        if (rb == lb) return 0;
        if (rb == 1) return 0;
        if (rb == 2 && lb == 4) return 0;
        if (rb == 18 && (lb == 4 || lb == 20)) return 0;
    }
    return emit_conv(lb);
}

long emit_bool() {
    emit_m("test_rax_rax", 3);
    emit_m("setne_al", 3);
    emit_m("zext_8", 3);
    return 0;
}

long logor() {
    long lo;
    logand();
    while (tok == 3 && tval == 31868) {
        lo = new_label();
        emit_bool();
        emit_m("test_rax_rax", 3);
        emit_ml("jne_rel32", 2, lo);
        next_token();
        logand();
        emit_bool();
        emit_lbl(lo);
        ty_int();
    }
    return 0;
}

long logand() {
    long la;
    bit_or();
    while (tok == 3 && tval == 9766) {
        la = new_label();
        emit_m("test_rax_rax", 3);
        emit_ml("je_rel32", 2, la);
        next_token();
        bit_or();
        emit_bool();
        emit_lbl(la);
        ty_int();
    }
    return 0;
}

/* 6.2e: C's precedence, loosest first: | then ^ then & then equality.
   bin_tail finishes one operator: the left value is on the stack, the
   right in rax; C's usual conversions give the type */
long bin_tail(long lb, long lp, char *op) {
    long bct;
    bct = common(lb, lp, tybase, typtr);
    emit_m("pop_rbx", 1);
    emit_opconv(bct, lb, lp);
    emit_m(op, 3);
    tybase = bct;
    typtr = 0;
    return 0;
}

long bit_or() {
    long olb;
    long olp;
    bit_xor();
    while (tok == 3 && tval == '|') {
        olb = tybase;
        olp = typtr;
        emit_m("push_rax", 1);
        next_token();
        bit_xor();
        bin_tail(olb, olp, "or_rax_rbx");
    }
    return 0;
}

long bit_xor() {
    long xlb;
    long xlp;
    bit_and();
    while (tok == 3 && tval == '^') {
        xlb = tybase;
        xlp = typtr;
        emit_m("push_rax", 1);
        next_token();
        bit_and();
        bin_tail(xlb, xlp, "xor_rax_rbx");
    }
    return 0;
}

long bit_and() {
    long nlb;
    long nlp;
    equality();
    while (tok == 3 && tval == '&') {
        nlb = tybase;
        nlp = typtr;
        emit_m("push_rax", 1);
        next_token();
        equality();
        bin_tail(nlb, nlp, "and_rax_rbx");
    }
    return 0;
}

/* 6.2e: << and >> (tokens 15420, 15934), between relational and additive.
   The type is the promoted left operand's; >> is arithmetic for signed
   types, logical for unsigned; unsigned int is cut back to 32 bits */
long shift_expr() {
    long sop;
    long slb;
    long slp;
    long st;
    additive();
    while (tok == 3 && (tval == 15420 || tval == 15934)) {
        sop = tval;
        slb = tybase;
        slp = typtr;
        emit_m("push_rax", 1);
        next_token();
        additive();
        st = promote(slb);
        if (slp != 0) st = 8;
        emit_m("mov_rcx_rax", 3);
        emit_m("pop_rbx", 1);
        if (sop == 15420) {
            emit_m("shl_rbx_cl", 3);
        } else {
            if (st > 16) {
                emit_m("shr_rbx_cl", 3);
            } else {
                emit_m("sar_rbx_cl", 3);
            }
        }
        emit_m("mov_rax_rbx", 3);
        if (st == 20) emit_m("zext_32", 2);
        tybase = st;
        typtr = 0;
    }
    return 0;
}

/* 6.2d: set is the signed form, uset the unsigned one; the left operand's
   type is (lb, lp); the result is int */
long emit_cmp(char *set, char *uset, long lb, long lp) {
    long ct;
    ct = common(lb, lp, tybase, typtr);
    emit_m("pop_rbx", 1);
    emit_opconv(ct, lb, lp);
    emit_m("cmp_rbx_rax", 3);
    if (ct > 16) {
        emit_m(uset, 3);
    } else {
        emit_m(set, 3);
    }
    emit_m("zext_8", 3);
    return ty_int();
}

long equality() {
    long eop;
    long elb;
    long elp;
    relational();
    while (tok == 3 && (tval == 15677 || tval == 15649)) {
        eop = tval;
        elb = tybase;
        elp = typtr;
        emit_m("push_rax", 1);
        next_token();
        relational();
        if (eop == 15677) {
            emit_cmp("sete_al", "sete_al", elb, elp);
        } else {
            emit_cmp("setne_al", "setne_al", elb, elp);
        }
    }
    return 0;
}

long relational() {
    long rop;
    long rlb;
    long rlp;
    shift_expr();
    while (tok == 3 && (tval == '<' || tval == '>' || tval == 15676 || tval == 15678)) {
        rop = tval;
        rlb = tybase;
        rlp = typtr;
        emit_m("push_rax", 1);
        next_token();
        shift_expr();
        if (rop == '<') emit_cmp("setl_al", "setb_al", rlb, rlp);
        if (rop == '>') emit_cmp("setg_al", "seta_al", rlb, rlp);
        if (rop == 15676) emit_cmp("setle_al", "setbe_al", rlb, rlp);
        if (rop == 15678) emit_cmp("setge_al", "setae_al", rlb, rlp);
    }
    return 0;
}

long term() {
    long mop;
    long mlb;
    long mlp;
    long mct;
    unary();
    while (tok == 3 && (tval == '*' || tval == '/' || tval == '%')) {
        mop = tval;
        mlb = tybase;
        mlp = typtr;
        emit_m("push_rax", 1);
        next_token();
        unary();
        mct = common(mlb, mlp, tybase, typtr);
        emit_m("pop_rbx", 1);
        emit_opconv(mct, mlb, mlp);
        if (mop == '*') {
            emit_m("imul_rax_rbx", 4);
            if (mct == 20) emit_m("zext_32", 2);
        } else {
            emit_m("xchg_rax_rbx", 2);
            if (mct > 16) {
                emit_m("xor_edx_edx", 2);
                emit_m("div_rbx", 3);
            } else {
                emit_m("cqo", 2);
                emit_m("idiv_rbx", 3);
            }
            if (mop == '%') emit_m("mov_rax_rdx", 3);
        }
        tybase = mct;
        typtr = 0;
    }
    return 0;
}

long esize(long b, long p) {
    if (p > 1) return 8;
    if (b == 0) die(20);
    return tsize(b);
}

long emit_scale(long es) {
    if (es != 1) emit_mn("imul_rax_imm32", 3, es);
    return 0;
}

long emit_op(long op) {
    if (op == '+') return emit_m("add_rax_rbx", 3);
    emit_m("sub_rbx_rax", 3);
    return emit_m("mov_rax_rbx", 3);
}

long additive() {
    long aop;
    long lb;
    long lp;
    long es;
    long act;
    term();
    while (tok == 3 && (tval == '+' || tval == '-')) {
        aop = tval;
        lb = tybase;
        lp = typtr;
        emit_m("push_rax", 1);
        next_token();
        term();
        if (lp != 0) {
            if (typtr != 0) {
                if (aop != '-') die(20);
                emit_m("pop_rbx", 1);
                emit_m("sub_rbx_rax", 3);
                emit_m("mov_rax_rbx", 3);
                es = esize(lb, lp);
                if (es != 1) {
                    emit_m("push_rax", 1);
                    emit_mn("mov_rax_imm32", 3, es);
                    emit_m("mov_rbx_rax", 3);
                    emit_m("pop_rax", 1);
                    emit_m("cqo", 2);
                    emit_m("idiv_rbx", 3);
                }
                ty_long();
            } else {
                emit_scale(esize(lb, lp));
                emit_m("pop_rbx", 1);
                emit_op(aop);
                tybase = lb;
                typtr = lp;
            }
        } else {
            if (typtr != 0) {
                if (aop != '+') die(20);
                emit_m("pop_rbx", 1);
                emit_m("xchg_rax_rbx", 2);
                emit_scale(esize(tybase, typtr));
                emit_m("add_rax_rbx", 3);
            } else {
                act = common(lb, lp, tybase, typtr);
                emit_m("pop_rbx", 1);
                emit_opconv(act, lb, lp);
                emit_op(aop);
                if (act == 20) emit_m("zext_32", 2);
                tybase = act;
                typtr = 0;
            }
        }
    }
    return 0;
}

long unary() {
    long ub;
    if (tok == 3) {
        if (tval == '(' && peek_type()) return cast_expr();
        if (tval == '-') {
            next_token();
            unary();
            ub = promote(tybase);
            if (typtr != 0) ub = 8;
            emit_m("neg_rax", 3);
            if (ub == 20) emit_m("zext_32", 2);
            tybase = ub;
            typtr = 0;
            return 0;
        }
        if (tval == '!') {
            next_token();
            unary();
            emit_m("test_rax_rax", 3);
            emit_m("sete_al", 3);
            emit_m("zext_8", 3);
            return ty_int();
        }
        if (tval == 11051 || tval == 11565) {
            ub = tval;
            next_token();
            unary();
            if (ub == 11051) return incdec(1, 0);
            return incdec(-1, 0);
        }
        if (tval == '~') {
            next_token();
            unary();
            ub = promote(tybase);
            if (typtr != 0) ub = 8;
            emit_m("not_rax", 3);
            if (ub == 20) emit_m("zext_32", 2);
            tybase = ub;
            typtr = 0;
            return 0;
        }
        if (tval == '*') {
            next_token();
            unary();
            if (typtr == 0) die(20);
            typtr = typtr - 1;
            if (typtr == 0 && tybase == 0) die(20);
            return emit_load_ty();
        }
        /* 6.2j: & on any lvalue: the operand's last load is removed, so its
           address stays in rax (for a plain name: exactly cc0's code); an
           array name is already its address; a struct value is its address */
        if (tval == '&') {
            next_token();
            postfix();
            if (ldend == outlen) {
                outlen = ldpos;
                code = code - ldlen;
                ldend = 0;
                typtr = typtr + 1;
                return 0;
            }
            if (arrend == outlen) return 0;
            if (typtr == 0 && tybase >= 32) {
                typtr = 1;
                return 0;
            }
            die(20);
            return 0;
        }
    }
    if (is_kw("sizeof")) return size_of();
    return postfix();
}

long postfix() {
    long sb2;
    long sp2;
    primary();
    while (tok == 3 && (tval == '[' || tval == '.' || tval == 11582)) {
        if (tval != '[') {
            member(tval == 11582);
        } else {
        if (typtr == 0) die(20);
        sb2 = tybase;
        sp2 = typtr;
        emit_m("push_rax", 1);
        next_token();
        expr();
        expect(']');
        tybase = sb2;
        typtr = sp2;
        emit_scale(esize(tybase, typtr));
        emit_m("pop_rbx", 1);
        emit_m("add_rax_rbx", 3);
        typtr = typtr - 1;
        emit_load_ty();
        }
    }
    if (tok == 3 && (tval == 11051 || tval == 11565)) {
        sb2 = tval;
        next_token();
        if (sb2 == 11051) return incdec(1, 1);
        return incdec(-1, 1);
    }
    return 0;
}

/* 6.2f: ++ (d 1) or -- (d -1) on the value just loaded, which must be the
   last code emitted (an lvalue). A pointer moves by its element size.
   post 1: the value is the old one (new minus the step, exact in 64 bits);
   post 0: the new one, in the lvalue's own type */
long incdec(long d, long post) {
    long step;
    long w;
    if (ldend != outlen) die(20);
    outlen = ldpos;
    code = code - ldlen;
    ldend = 0;
    step = d;
    if (typtr != 0) step = d * esize(tybase, typtr);
    emit_m("push_rax", 1);
    emit_load_ty();
    w = ldstore;
    emit_mn("add_rax_imm32", 2, step);
    emit_m("pop_rbx", 1);
    emit_store(w);
    ldend = 0;
    if (post) return emit_mn("add_rax_imm32", 2, -step);
    if (typtr == 0) {
        if (tybase == 1 || tybase == 2 || tybase == 18 || tybase == 20) emit_conv(tybase);
    }
    return 0;
}

long primary() {
    long two32;
    if (tok == 1) {
        if (tval <= 2147483647) {
            emit_mn("mov_rax_imm32", 3, tval);
            litend = outlen;
            litval = tval;
            ty_int();
            return next_token();
        }
        /* 6.2d: larger numbers. 2 to the 32 is computed: C0 numbers stop
           at 2147483647. Hex up to 2^32 - 1 is unsigned int; others long. */
        two32 = 65536;
        two32 = two32 * 65536;
        if (tval < two32 && src[tstart] == '0' && (src[tstart + 1] == 'x' || src[tstart + 1] == 'X')) {
            emit_mn("mov_eax_imm32", 1, tval);
            tybase = 20;
            typtr = 0;
            return next_token();
        }
        emit_s("movabs_rax_imm64 %");
        emit_dec(tval % two32);
        emit_s(" %");
        emit_dec(tval / two32);
        emit_byte('\n');
        code = code + 10;
        tybase = 8;
        typtr = 0;
        return next_token();
    }
    if (tok == 2) return prim_name();
    if (tok == 4) {
        emit_s("mov_eax_imm32 $str_");
        emit_dec(tval + 1);
        emit_byte('\n');
        code = code + 5;
        tybase = 1;
        typtr = 1;
        return next_token();
    }
    if (tok != 3) die(20);
    if (tval != '(') die(20);
    next_token();
    expr();
    return expect(')');
}

long peek_paren() {
    long p;
    long c;
    p = pos;
    c = src[p];
    while (c == ' ' || c == '\t' || c == '\n' || c == 13) {
        p = p + 1;
        c = src[p];
    }
    return c == '(';
}

long prim_name() {
    long pi;
    if (peek_paren()) return call();
    pi = find_local();
    if (pi >= 0) {
        emit_mn("lea_rax_rbp_disp32", 3, loff[pi]);
        tybase = lsize[pi];
        typtr = lptr[pi];
        if (lcnt[pi] != 0) {
            typtr = typtr + 1;
            arrend = outlen;
        } else {
            emit_load_ty();
        }
        return next_token();
    }
    pi = find_global();
    if (pi < 0) die(25);
    emit_mn("mov_rax_imm32", 3, gaddr[pi]);
    tybase = gsize[pi];
    typtr = gptr[pi];
    if (gcnt[pi] != 0) {
        typtr = typtr + 1;
        arrend = outlen;
    } else {
        emit_load_ty();
    }
    return next_token();
}

long call() {
    long ns;
    long nl;
    long argc;
    long go2;
    long ci;
    long fi;
    fi = find_fn();
    ns = tstart;
    nl = tlen;
    next_token();
    expect('(');
    argc = 0;
    if (!(tok == 3 && tval == ')')) {
        go2 = 1;
        while (go2) {
            expr();
            if (voidseen != 0 && voidend == outlen) die(20);
            if (tybase >= 32 && typtr == 0) die(20);
            emit_m("push_rax", 1);
            argc = argc + 1;
            if (tok != 3) die(20);
            if (tval == ',') {
                next_token();
            } else {
                go2 = 0;
            }
        }
    }
    expect(')');
    emit_s("call_rel32 @");
    if (!(nl > 4 && src[ns] == 's' && src[ns + 1] == 'y' && src[ns + 2] == 's' && src[ns + 3] == '_')) emit_s("fn_");
    ci = 0;
    while (ci < nl) {
        emit_byte(src[ns + ci]);
        ci = ci + 1;
    }
    emit_byte('\n');
    code = code + 5;
    emit_mn("add_rsp_imm32", 3, argc * 8);
    if (fi < 0) return ty_long();
    tybase = frt[fi];
    typtr = frp[fi];
    if (tybase == 0 && typtr == 0) {
        voidseen = voidseen + 1;
        voidend = outlen;
    }
    return 0;
}

/* ---- the string pool, after all the code ---- */
long emit_hex(long d) {
    if (d < 10) return emit_byte('0' + d);
    return emit_byte('a' + d - 10);
}

long emit_strings() {
    long sk;
    long si;
    long b;
    sk = 0;
    while (sk < nstr) {
        emit_s(":str_");
        emit_dec(sk + 1);
        emit_byte('\n');
        code = code + lens[sk] + 1;
        si = 0;
        while (si < lens[sk]) {
            b = pool[starts[sk] + si];
            emit_hex(b / 16);
            emit_hex(b % 16);
            emit_byte(' ');
            si = si + 1;
        }
        emit_s("00\n");
        sk = sk + 1;
    }
    return 0;
}

/* ---- the fixed front of every output: macro table, header, prelude (as cc0) ---- */
long emit_front() {
    emit_s("DEFINE push_rax 50\nDEFINE push_rbx 53\nDEFINE pop_rax 58\nDEFINE pop_rbx 5b\n");
    emit_s("DEFINE push_rbp 55\nDEFINE pop_rbp 5d\nDEFINE mov_rbp_rsp 4889e5\nDEFINE mov_rsp_rbp 4889ec\n");
    emit_s("DEFINE sub_rsp_imm32 4881ec\nDEFINE add_rsp_imm32 4881c4\nDEFINE call_rel32 e8\nDEFINE ret c3\n");
    emit_s("DEFINE mov_rax_imm32 48c7c0\nDEFINE mov_eax_imm32 b8\nDEFINE movabs_rax_imm64 48b8\n");
    emit_s("DEFINE lea_rax_rbp_disp32 488d85\nDEFINE load_u8 0fb600\nDEFINE load_s16 480fbf00\n");
    emit_s("DEFINE load_u16 0fb700\nDEFINE load_s32 486300\nDEFINE load_u32 8b00\nDEFINE load_64 488b00\n");
    emit_s("DEFINE store_8 8803\nDEFINE store_16 668903\nDEFINE store_32 8903\nDEFINE store_64 488903\n");
    emit_s("DEFINE add_rax_rbx 4801d8\nDEFINE sub_rbx_rax 4829c3\nDEFINE mov_rax_rbx 4889d8\n");
    emit_s("DEFINE mov_rbx_rax 4889c3\nDEFINE imul_rax_rbx 480fafc3\nDEFINE xchg_rax_rbx 4893\n");
    emit_s("DEFINE cqo 4899\nDEFINE idiv_rbx 48f7fb\nDEFINE div_rbx 48f7f3\nDEFINE xor_edx_edx 31d2\n");
    emit_s("DEFINE mov_rax_rdx 4889d0\nDEFINE and_rax_rbx 4821d8\nDEFINE or_rax_rbx 4809d8\n");
    emit_s("DEFINE xor_rax_rbx 4831d8\nDEFINE not_rax 48f7d0\nDEFINE neg_rax 48f7d8\nDEFINE mov_rcx_rax 4889c1\n");
    emit_s("DEFINE shl_rbx_cl 48d3e3\nDEFINE sar_rbx_cl 48d3fb\nDEFINE shr_rbx_cl 48d3eb\n");
    emit_s("DEFINE add_rax_imm32 4805\nDEFINE imul_rax_imm32 4869c0\nDEFINE cmp_rbx_rax 4839c3\n");
    emit_s("DEFINE test_rax_rax 4885c0\nDEFINE sete_al 0f94c0\nDEFINE setne_al 0f95c0\nDEFINE setl_al 0f9cc0\n");
    emit_s("DEFINE setle_al 0f9ec0\nDEFINE setg_al 0f9fc0\nDEFINE setge_al 0f9dc0\nDEFINE setb_al 0f92c0\n");
    emit_s("DEFINE setbe_al 0f96c0\nDEFINE seta_al 0f97c0\nDEFINE setae_al 0f93c0\nDEFINE zext_8 0fb6c0\n");
    emit_s("DEFINE zext_16 0fb7c0\nDEFINE zext_32 89c0\nDEFINE sext_8 480fbec0\nDEFINE sext_16 480fbfc0\n");
    emit_s("DEFINE sext_32 4863c0\nDEFINE jmp_rel32 e9\nDEFINE je_rel32 0f84\nDEFINE jne_rel32 0f85\n");
    emit_s("DEFINE syscall 0f05\nDEFINE mov_rdi_rbp_disp8 488b7d\nDEFINE mov_rsi_rbp_disp8 488b75\n");
    emit_s("DEFINE mov_rdx_rbp_disp8 488b55\nDEFINE mov_rdi_rax 4889c7\n");
    emit_s("7f 45 4c 46 02 01 01 00 00 00 00 00 00 00 00 00\n02 00 3e 00 %1\n$rt_start %0\n%64 %0\n%0 %0\n");
    emit_s("%0 40 00 38 00 02 00 00 00 00 00 00 00\n%1 %5\n%0 %0\n%4194304 %0\n%4194304 %0\n");
    pa = outlen;
    emit_s("%0000000000 %0\n");
    pb = outlen;
    emit_s("%0000000000 %0\n");
    emit_s("%4096 %0\n%1 %6\n%0 %0\n%6291456 %0\n%6291456 %0\n%0 %0\n");
    pc = outlen;
    emit_s("%0000000000 %0\n");
    emit_s("%4096 %0\n");
    emit_s(":rt_start\ncall_rel32 @fn_main\nmov_rdi_rax\nmov_eax_imm32 %60\nsyscall\n");
    emit_s(":sys_read\npush_rbp\nmov_rbp_rsp\nmov_rdi_rbp_disp8 20\nmov_rsi_rbp_disp8 18\nmov_rdx_rbp_disp8 10\nmov_eax_imm32 %0\nsyscall\npop_rbp\nret\n");
    emit_s(":sys_write\npush_rbp\nmov_rbp_rsp\nmov_rdi_rbp_disp8 20\nmov_rsi_rbp_disp8 18\nmov_rdx_rbp_disp8 10\nmov_eax_imm32 %1\nsyscall\npop_rbp\nret\n");
    emit_s(":sys_open\npush_rbp\nmov_rbp_rsp\nmov_rdi_rbp_disp8 20\nmov_rsi_rbp_disp8 18\nmov_rdx_rbp_disp8 10\nmov_eax_imm32 %2\nsyscall\npop_rbp\nret\n");
    emit_s(":sys_close\npush_rbp\nmov_rbp_rsp\nmov_rdi_rbp_disp8 10\nmov_eax_imm32 %3\nsyscall\npop_rbp\nret\n");
    emit_s(":sys_exit\npush_rbp\nmov_rbp_rsp\nmov_rdi_rbp_disp8 10\nmov_eax_imm32 %60\nsyscall\n");
    return 0;
}

/* ---- main: read everything, compile, fill in the sizes, write everything ---- */

/* ====================================================================
 * KCT_CC STAGE 1 - THE DIRECTIVE READER (spec: kct/cpp/KCT_CPP_DESIGN_NOTE_1.txt
 * ADDENDA 1-3). Everything above this part is layer6_m2/M2.c lines 1-2251,
 * verbatim: m2's own lexer, parser and code generator, unchanged.
 * The compiler reads every # line and obeys it; a directive makes no code,
 * as a comment makes none. #include is taken by the compiler itself:
 * "name" and <name> alike ONLY from kct/lib/KCT_HEADERS.txt, then our file kct/lib/kct_<name> -
 * never from the including file's directory: the original is never opened (the Architect);
 * <name> from KCT_HEADERS.txt (its FORWARD file inline, its OURS files after
 * the main file). Error codes 40-66 (m2 keeps 1-28):
 *  40 comment not closed      41 function-like macro used in code text
 *                                (stage 2A takes it inside #if)
 *  42 #if syntax              44 text after the reader over 1 MiB
 *  45 "defined" made by a macro   46 character constant not taken
 *  47 integer constant        48 integer suffix
 *  49 shift count or signed overflow in #if   50 division by zero in #if
 *  51 comma in #if            52 #elif or #else after #else
 *  53 #elif #else #endif without #if   54 #if open at the end of a file
 *  55 a name missing          56 ## in a macro body
 *  57 defining "defined"      59 #line form
 *  60 #pragma pack            61 #error
 *  62 unknown directive       63 a fixed table or buffer is full
 *  64 include not found       65 computed include
 *  66 a file could not be opened or read
 *  67 a word given a second meaning (stage 1.2, MENU-2: a redefinition must be identical)
 *  68 a system call made where no approved atom may make it (stage 1.3, votes
 *     6-A, 8-A, 9-A: sys_fstat only inside the approved kct_fdinfo, proven by
 *     its canonical M0 text against kct/menu/kct_approved_fdinfo.m0)
 *  69 #undef of a word the menu defined (stage 1.3, vote 10-A)
 * Stage 2A (function-like macros inside #if, C99 6.10.3):
 *  70 a call not closed by the end of the #if line
 *  71 the wrong number of arguments      72 # not followed by a parameter
 *  73 ## at the start or end of a body   74 __VA_ARGS__ outside a variadic macro
 *  75 a GNU form, not C99: args..., ", ## __VA_ARGS__", __VA_OPT__, the %: digraph
 *  76 a parameter list malformed         77 ## made more or less than one token
 * Syscalls: read, write, open, close, exit (A-14); fstat (stage 1.3, vote 6-A),
 * emitted only into a program whose one fstat call passed the check above.
 * Stage 1.4 (votes 13-A, 14-A): the check is a door table - sys_fstat for
 * kct_fdinfo, sys_argp (no kernel call: it walks the frame chain to &argc) for
 * kct_argc and kct_arg, each approved by its own canonical text.
 * Stage 1.5 (the Architect's rule, no dead code; kct/cc/stage1_5/
 * STAGE1_5_DESIGN_NOTE.txt ADDENDA 1-4): a program carries exactly the helpers
 * it calls - each one no line calls is overwritten with spaces in the output,
 * its bytes taken off the code size; a program that gets sys_argp has its one
 * startup, :rt_start, rewritten in place to zero rbp first - no second entry.
 * The blanking comes before the fingerprint check.
 * ==================================================================== */

long sys_open(char *path, long flags, long mode);
long sys_close(long fd);

long pp_strlen(char *s);
long pp_say(char *s);
long pp_say_n(char *s, long n);
long pp_say_num(long v);
long pp_die(long e);
long pp_die_name(long e, char *s, long n);
long pp_isspc(long c);
long pp_isid0(long c);
long pp_isid(long c);
long pp_isdig(long c);
long pp_memeq(char *a, char *b, long n);
char *pp_chunk(long d);
long pp_readfd(long fd, char *buf, long max);
long pp_tri(long c);
long pp_trigraphs(void);
long pp_rc(long i);
long pp_spl(long j);
long pp_cput(long c);
long pp_phase23(void);
long pp_hashname(char *s, long n);
long pp_slot(char *s, long n);
long pp_lookup(char *s, long n);
long pp_poolput(char *s, long n);
long pp_setmac(char *s, long n, long kind, long boff, long blen);
long pp_defstr(char *name, char *body);
long pp_defbi(char *name, long id);
long pp_outc(long c);
long pp_outn(char *s, long n);
long pp_outs(char *s);
long pp_outnum(long v);
long pp_litend(char *b, long i, long e);
long pp_numend(char *b, long i, long e);
long pp_isprefix(char *s, long n);
long pp_isactive(long m);
long pp_builtin(long m);
long pp_expand(char *b, long s, long e);
long pp_fncheck(char *b, long s, long e, long text);
long pp_isact(void);
long pp_push(long par, long tak);
long pp_skipsp(long p, long e);
long pp_weq(long ws, long wl, char *w);
long pp_define(long p, long e);
long pp_storebody(long p, long e, long kind);
long pp_undef(long p, long e);
long pp_dline(long p, long e);
long pp_dif(long p, long e, long kind);
long pp_delif(long p, long e);
long pp_directive(long p, long e);
long pp_doline(long ls, long le);
long pp_file(void);
long px_add(char *s, long n, long fl);
long px_copy(long t, long fl);
long px_spc(long c);
long px_punct(char *b, long i, long e);
long px_tokend(char *b, long i, long e);
long px_lex(char *b, long s, long e);
long px_one(char *b, long s, long e);
long px_is(long t, char *s);
long px_same(long a, long b);
long px_isname(long t);
long px_mac(long t);
long px_die(long e, long m);
long px_push(long b, long e, long m);
long px_pop(void);
long px_get(void);
long px_lparen(void);
long px_emit(long t);
long px_builtin(long m);
long px_defined(void);
long px_obj(long m);
long px_param(long t, long pb, long np, long va);
long px_rawuse(long i, long bs, long de);
long px_slot(long st);
long px_pre(long s);
long px_str(long s, long fl);
long px_glue(long m);
long px_fn(long m);
long px_run(void);
long px_ifline(long p, long e);
unsigned long pp_eval(long p, long e);
long pp_etok(void);
long pp_parsenum(long s, long e);
long pp_parsechar(void);
long pp_eisop(long op);
unsigned long pp_e_cond(void);
unsigned long pp_e_lor(void);
unsigned long pp_e_land(void);
unsigned long pp_e_bor(void);
unsigned long pp_e_bxor(void);
unsigned long pp_e_band(void);
unsigned long pp_e_equ(void);
unsigned long pp_e_rel(void);
unsigned long pp_e_shf(void);
unsigned long pp_e_add(void);
unsigned long pp_e_mul(void);
unsigned long pp_e_una(void);
unsigned long pp_e_prim(void);
long pp_tabload(void);
long pp_tabfind(char *kind, char *name, long n);
long pp_setname(long depth, char *path, long n);
long pp_openread(char *path, long depth);
long pp_include(long p, long e);
long pp_ours(void);
long pp_args(void);
long pp_run(void);

char pp_ch0[1048576];
char pp_ch1[1048576];
char pp_ch2[1048576];
char pp_ch3[1048576];
char pp_ch4[1048576];
char pp_ch5[1048576];
char pp_ch6[1048576];
char pp_ch7[1048576];
char pp_ch8[1048576];
char pp_ch9[1048576];
char pp_ch10[1048576];
char pp_ch11[1048576];
char *pp_raw;
long pp_rawlen;
char *pp_cln;
long pp_clnlen;
char pp_pool[1048576];
long pp_poollen;
char pp_tmp2[1048576];
long px_ts[262144];
long px_tn[262144];
long px_tf[262144];
long px_ntok;
char px_sp[1048576];
long px_splen;
long px_cb[1024];
long px_ce[1024];
long px_cp[1024];
long px_cm[1024];
long px_dep;
long px_floor;
long px_lastctx;
long px_dis[32768];
long px_cap;
long px_ol[262144];
long px_oln;
long px_pn[4096];
long px_psp;
long px_ab[4096];
long px_ae[4096];
long px_xb[4096];
long px_xe[4096];
long px_asp;
char pp_done[65536];
long pp_donelen;
long pp_mname[32768];
long pp_mnlen[32768];
long pp_mbody[32768];
long pp_mblen[32768];
long pp_mkind[32768];
long pp_nmac;
long pp_menulo;
long pp_menuhi;
long pp_hash[65536];
long pp_act[1024];
long pp_nact;
long pp_cpar[512];
long pp_ctak[512];
long pp_cdone[512];
long pp_celse[512];
long pp_cdep;
long pp_line;
long pp_ldelta;
long pp_curend;
long pp_depth;
char pp_fnbuf[49152];
long pp_fnlen[12];
char pp_dirbuf[49152];
long pp_dirlen[12];
char pp_path[4096];
char pp_args_buf[4096];
long pp_argn;
char pp_tab[65536];
long pp_tablen;
long pp_tabok;
long pp_used[256];
long pp_nused;
long pp_ninc;
long pp_ntree;
long pp_nprag;
char *pp_out;
long pp_outlen;
long pp_spl_n;
unsigned long pp_topbit;
unsigned long pp_maxv;
char *pp_eb;
long pp_ep;
long pp_ee;
long pp_tk;
unsigned long pp_tv;
long pp_tu;
long pp_tko;
long pp_skip;
long pp_eu;

long pp_strlen(char *s) {
    long n;
    n = 0;
    while (s[n] != 0) n++;
    return n;
}

long pp_say_n(char *s, long n) {
    if (n > 0) sys_write(2, s, n);
    return 0;
}

long pp_say(char *s) {
    pp_say_n(s, pp_strlen(s));
    return 0;
}

long pp_say_num(long v) {
    long n;
    n = to_digits(v);
    sys_write(2, digits + 32 - n, n);
    return 0;
}

long pp_die(long e) {
    pp_say("kct_cc: error ");
    pp_say_num(e);
    pp_say(" at line ");
    pp_say_num(pp_line);
    pp_say(" of ");
    pp_say_n(pp_fnbuf + pp_depth * 4096, pp_fnlen[pp_depth]);
    pp_say("\n");
    sys_exit(e);
    return 0;
}

long pp_die_name(long e, char *s, long n) {
    pp_say("kct_cc: ");
    pp_say_n(s, n);
    pp_say("\n");
    pp_die(e);
    return 0;
}

long pp_isspc(long c) {
    if (c == ' ' || c == '\t' || c == 11 || c == 12 || c == 13) return 1;
    return 0;
}

long pp_isid0(long c) {
    if (c >= 'a' && c <= 'z') return 1;
    if (c >= 'A' && c <= 'Z') return 1;
    if (c == '_') return 1;
    return 0;
}

long pp_isid(long c) {
    if (pp_isid0(c)) return 1;
    if (c >= '0' && c <= '9') return 1;
    return 0;
}

long pp_isdig(long c) {
    if (c >= '0' && c <= '9') return 1;
    return 0;
}

long pp_memeq(char *a, char *b, long n) {
    long i;
    i = 0;
    while (i < n) {
        if (a[i] != b[i]) return 0;
        i++;
    }
    return 1;
}

char *pp_chunk(long d) {
    if (d == 0) return pp_ch0;
    if (d == 1) return pp_ch1;
    if (d == 2) return pp_ch2;
    if (d == 3) return pp_ch3;
    if (d == 4) return pp_ch4;
    if (d == 5) return pp_ch5;
    if (d == 6) return pp_ch6;
    if (d == 7) return pp_ch7;
    if (d == 8) return pp_ch8;
    if (d == 9) return pp_ch9;
    if (d == 10) return pp_ch10;
    return pp_ch11;
}

/* reads fd to its end into buf; more than max bytes: error 63 */
long pp_readfd(long fd, char *buf, long max) {
    long n;
    long r;
    n = 0;
    while (1) {
        if (n >= max) pp_die(63);
        r = sys_read(fd, buf + n, max - n);
        if (r < 0) pp_die(66);
        if (r == 0) break;
        n = n + r;
    }
    return n;
}

/* C99 phase 1: the character a trigraph ??c stands for, or 0 */
long pp_tri(long c) {
    if (c == '=') return '#';
    if (c == '(') return '[';
    if (c == '/') return '\\';
    if (c == ')') return ']';
    if (c == '\'') return '^';
    if (c == '<') return '{';
    if (c == '!') return '|';
    if (c == '>') return '}';
    if (c == '-') return '~';
    return 0;
}

long pp_trigraphs(void) {
    long i;
    long o;
    long t;
    i = 0;
    o = 0;
    while (i < pp_rawlen) {
        t = 0;
        if (pp_raw[i] == '?' && pp_rc(i + 1) == '?') t = pp_tri(pp_rc(i + 2));
        if (t != 0) {
            pp_raw[o] = t;
            i = i + 3;
        } else {
            pp_raw[o] = pp_raw[i];
            i++;
        }
        o++;
    }
    pp_rawlen = o;
    return 0;
}

long pp_rc(long i) {
    if (i < 0) return 0;
    if (i >= pp_rawlen) return 0;
    return pp_raw[i];
}

/* skips backslash-newline pairs from j; counts them in pp_spl_n */
long pp_spl(long j) {
    while (pp_rc(j) == '\\' && pp_rc(j + 1) == '\n') {
        j = j + 2;
        pp_spl_n++;
    }
    return j;
}

long pp_cput(long c) {
    if (pp_clnlen >= 524287) pp_die(63);
    pp_cln[pp_clnlen] = c;
    pp_clnlen++;
    return 0;
}

/* C99 phases 2 and 3: splices joined, comments made one space; every
   newline swallowed is given back after its logical line, so the number
   of lines stays the same */
long pp_phase23(void) {
    long i;
    long pend;
    long c;
    long j;
    long q;
    long go;
    i = 0;
    pend = 0;
    pp_clnlen = 0;
    while (i < pp_rawlen) {
        c = pp_raw[i];
        if (c == '\\' && pp_rc(i + 1) == '\n') {
            pend++;
            i = i + 2;
            continue;
        }
        if (c == '\n') {
            pp_cput('\n');
            while (pend > 0) {
                pp_cput('\n');
                pend--;
            }
            i++;
            continue;
        }
        if (c == '/') {
            pp_spl_n = 0;
            j = pp_spl(i + 1);
            if (pp_rc(j) == '*') {
                pend = pend + pp_spl_n;
                i = j + 1;
                go = 1;
                while (go) {
                    if (i >= pp_rawlen) pp_die(40);
                    c = pp_raw[i];
                    if (c == '\n') {
                        pend++;
                        i++;
                    } else {
                        if (c == '*') {
                            pp_spl_n = 0;
                            j = pp_spl(i + 1);
                            if (pp_rc(j) == '/') {
                                pend = pend + pp_spl_n;
                                i = j + 1;
                                go = 0;
                            } else {
                                i++;
                            }
                        } else {
                            i++;
                        }
                    }
                }
                pp_cput(' ');
                continue;
            }
            if (pp_rc(j) == '/') {
                pend = pend + pp_spl_n;
                i = j + 1;
                while (i < pp_rawlen && pp_raw[i] != '\n') {
                    if (pp_raw[i] == '\\' && pp_rc(i + 1) == '\n') {
                        pend++;
                        i = i + 2;
                    } else {
                        i++;
                    }
                }
                pp_cput(' ');
                continue;
            }
            pp_cput(c);
            i++;
            continue;
        }
        if (c == '"' || c == '\'') {
            q = c;
            pp_cput(c);
            i++;
            go = 1;
            while (go) {
                if (i >= pp_rawlen) {
                    go = 0;
                } else {
                    c = pp_raw[i];
                    if (c == '\\' && pp_rc(i + 1) == '\n') {
                        pend++;
                        i = i + 2;
                    } else {
                        if (c == '\n') {
                            go = 0;
                        } else {
                            if (c == '\\') {
                                pp_cput(c);
                                i++;
                                pp_spl_n = 0;
                                j = pp_spl(i);
                                pend = pend + pp_spl_n;
                                i = j;
                                if (i < pp_rawlen && pp_raw[i] != '\n') {
                                    pp_cput(pp_raw[i]);
                                    i++;
                                }
                            } else {
                                pp_cput(c);
                                i++;
                                if (c == q) go = 0;
                            }
                        }
                    }
                }
            }
            continue;
        }
        pp_cput(c);
        i++;
    }
    while (pend > 0) {
        pp_cput('\n');
        pend--;
    }
    return 0;
}

/* ---- the macro table ---- */

long pp_hashname(char *s, long n) {
    unsigned long h;
    long i;
    h = 5381;
    i = 0;
    while (i < n) {
        h = h * 33 + s[i];
        i++;
    }
    return h & 65535;
}

long pp_slot(char *s, long n) {
    long h;
    long m;
    h = pp_hashname(s, n);
    while (1) {
        m = pp_hash[h];
        if (m == 0) return h;
        m = m - 1;
        if (pp_mnlen[m] == n) {
            if (pp_memeq(pp_pool + pp_mname[m], s, n)) return h;
        }
        h = (h + 1) & 65535;
    }
    return 0;
}

/* the live macro named s, or -1 */
long pp_lookup(char *s, long n) {
    long m;
    m = pp_hash[pp_slot(s, n)];
    if (m == 0) return -1;
    m = m - 1;
    if (pp_mkind[m] == 0) return -1;
    return m;
}

long pp_poolput(char *s, long n) {
    long off;
    long i;
    off = pp_poollen;
    if (pp_poollen + n >= 1048576) pp_die(63);
    i = 0;
    while (i < n) {
        pp_pool[pp_poollen] = s[i];
        pp_poollen++;
        i++;
    }
    return off;
}

/* kind: 0 undefined, 1 object-like, 2 function-like, 3 builtin */
/* stage 1.2 (MENU-2): one word, one meaning - a redefinition of a word that
   is currently defined must be identical (C99 6.10.3p2): the same kind and
   the same stored body; anything else is refused with code 67 */
long pp_samemac(long m, long kind, long boff, long blen) {
    long i;
    if (pp_mkind[m] != kind) return 0;
    if (pp_mblen[m] != blen) return 0;
    i = 0;
    while (i < blen) {
        if (pp_pool[pp_mbody[m] + i] != pp_pool[boff + i]) return 0;
        i++;
    }
    return 1;
}

long pp_setmac(char *s, long n, long kind, long boff, long blen) {
    long h;
    long m;
    h = pp_slot(s, n);
    m = pp_hash[h];
    if (m == 0) {
        if (pp_nmac >= 32767) pp_die(63);
        m = pp_nmac;
        pp_nmac++;
        pp_mname[m] = pp_poolput(s, n);
        pp_mnlen[m] = n;
        pp_hash[h] = m + 1;
    } else {
        m = m - 1;
        if (kind != 0 && pp_mkind[m] != 0) {
            if (pp_samemac(m, kind, boff, blen) == 0) pp_die_name(67, s, n);
        }
    }
    pp_mkind[m] = kind;
    pp_mbody[m] = boff;
    pp_mblen[m] = blen;
    return m;
}

long pp_defstr(char *name, char *body) {
    long n;
    long boff;
    n = pp_strlen(body);
    boff = pp_poolput(body, n);
    pp_setmac(name, pp_strlen(name), 1, boff, n);
    return 0;
}

long pp_defbi(char *name, long id) {
    pp_setmac(name, pp_strlen(name), 3, id, 0);
    return 0;
}

/* ---- output: the text m2's parser will read ---- */

long pp_outc(long c) {
    if (pp_outlen >= 1048575) pp_die(44);
    pp_out[pp_outlen] = c;
    pp_outlen++;
    return 0;
}

long pp_outn(char *s, long n) {
    long i;
    i = 0;
    while (i < n) {
        pp_outc(s[i]);
        i++;
    }
    return 0;
}

long pp_outs(char *s) {
    pp_outn(s, pp_strlen(s));
    return 0;
}

long pp_outnum(long v) {
    long n;
    n = to_digits(v);
    pp_outn(digits + 32 - n, n);
    return 0;
}

/* b[i] is a quote: the index just after its closing quote (or e) */
long pp_litend(char *b, long i, long e) {
    long q;
    q = b[i];
    i++;
    while (i < e) {
        if (b[i] == '\\') {
            i = i + 2;
        } else {
            if (b[i] == q) return i + 1;
            i++;
        }
    }
    return e;
}

/* b[i] starts a preprocessing number: the index just after it */
long pp_numend(char *b, long i, long e) {
    long c;
    long p;
    i++;
    while (i < e) {
        c = b[i];
        p = b[i - 1];
        if (pp_isid(c) || c == '.') {
            i++;
        } else {
            if ((c == '+' || c == '-') && (p == 'e' || p == 'E' || p == 'p' || p == 'P')) {
                i++;
            } else {
                return i;
            }
        }
    }
    return i;
}

/* L u U u8 written right before a literal */
long pp_isprefix(char *s, long n) {
    if (n == 1) {
        if (s[0] == 'L' || s[0] == 'u' || s[0] == 'U') return 1;
    }
    if (n == 2) {
        if (s[0] == 'u' && s[1] == '8') return 1;
    }
    return 0;
}

long pp_isactive(long m) {
    long i;
    i = 0;
    while (i < pp_nact) {
        if (pp_act[i] == m) return 1;
        i++;
    }
    return 0;
}

long pp_builtin(long m) {
    long id;
    id = pp_mbody[m];
    if (id == 1) pp_outnum(pp_line + pp_ldelta);
    if (id == 2) pp_outn(pp_fnbuf + pp_depth * 4096, pp_fnlen[pp_depth]);
    if (id == 3) pp_outs("\"Jan  1 1970\"");
    if (id == 4) pp_outs("\"00:00:00\"");
    return 0;
}

/* object-like macros expanded in b[s..e), written to pp_out; a macro is
   never expanded inside its own expansion (C99 6.10.3.4) */
long pp_expand(char *b, long s, long e) {
    long i;
    long j;
    long c;
    long m;
    long n;
    i = s;
    while (i < e) {
        c = b[i];
        if (c == '"' || c == '\'') {
            j = pp_litend(b, i, e);
            pp_outn(b + i, j - i);
            i = j;
            continue;
        }
        if (pp_isdig(c) || (c == '.' && i + 1 < e && pp_isdig(b[i + 1]))) {
            j = pp_numend(b, i, e);
            pp_outn(b + i, j - i);
            i = j;
            continue;
        }
        if (pp_isid0(c)) {
            j = i;
            while (j < e && pp_isid(b[j])) j++;
            n = j - i;
            if (j < e && (b[j] == '"' || b[j] == '\'') && pp_isprefix(b + i, n)) {
                pp_outn(b + i, n);
                i = j;
                continue;
            }
            m = pp_lookup(b + i, n);
            if (m >= 0 && pp_mkind[m] == 1 && pp_isactive(m) == 0) {
                if (pp_nact >= 1023) pp_die(63);
                pp_act[pp_nact] = m;
                pp_nact++;
                pp_outc(' ');
                pp_expand(pp_pool, pp_mbody[m], pp_mbody[m] + pp_mblen[m]);
                pp_outc(' ');
                pp_nact--;
            } else {
                if (m >= 0 && pp_mkind[m] == 3) {
                    pp_builtin(m);
                } else {
                    pp_outn(b + i, n);
                }
            }
            i = j;
            continue;
        }
        pp_outc(c);
        i++;
    }
    return 0;
}

/* a function-like macro name followed by '(' in b[s..e) is a use of it:
   refused in stage 1. text: look past the line into the file's next lines */
long pp_fncheck(char *b, long s, long e, long text) {
    long i;
    long j;
    long c;
    long m;
    i = s;
    while (i < e) {
        c = b[i];
        if (c == '"' || c == '\'') {
            i = pp_litend(b, i, e);
            continue;
        }
        if (pp_isdig(c)) {
            i = pp_numend(b, i, e);
            continue;
        }
        if (pp_isid0(c)) {
            j = i;
            while (j < e && pp_isid(b[j])) j++;
            m = pp_lookup(b + i, j - i);
            if (m >= 0 && pp_mkind[m] == 2) {
                c = 0;
                while (j < e && pp_isspc(b[j])) j++;
                if (j < e) {
                    c = b[j];
                } else {
                    if (text) {
                        j = pp_curend;
                        while (j < pp_clnlen && (pp_isspc(pp_cln[j]) || pp_cln[j] == '\n')) j++;
                        if (j < pp_clnlen) c = pp_cln[j];
                    }
                }
                if (c == '(') pp_die_name(41, b + i, j - i);
            }
            i = j;
            continue;
        }
        i++;
    }
    return 0;
}

/* ---- conditionals ---- */

long pp_isact(void) {
    if (pp_cdep == 0) return 1;
    if (pp_cpar[pp_cdep] && pp_ctak[pp_cdep]) return 1;
    return 0;
}

long pp_push(long par, long tak) {
    if (pp_cdep >= 510) pp_die(63);
    pp_cdep++;
    pp_cpar[pp_cdep] = par;
    pp_ctak[pp_cdep] = tak;
    pp_cdone[pp_cdep] = tak;
    if (par == 0) pp_cdone[pp_cdep] = 1;
    pp_celse[pp_cdep] = 0;
    return 0;
}

long pp_skipsp(long p, long e) {
    while (p < e && pp_isspc(pp_cln[p])) p++;
    return p;
}

long pp_weq(long ws, long wl, char *w) {
    if (pp_strlen(w) != wl) return 0;
    return pp_memeq(pp_cln + ws, w, wl);
}

/* ---- directives ---- */

/* the body of a #define into the pool: object-like bodies have their
   white space made single spaces outside literals; ## refused */
long pp_storebody(long p, long e, long kind) {
    long c;
    long j;
    long sp;
    if (kind == 2) {
        while (p < e) {
            pp_poolput(pp_cln + p, 1);
            p++;
        }
        return 0;
    }
    p = pp_skipsp(p, e);
    sp = 0;
    while (p < e) {
        c = pp_cln[p];
        if (pp_isspc(c)) {
            sp = 1;
            p++;
            continue;
        }
        if (sp) {
            pp_poolput(" ", 1);
            sp = 0;
        }
        if (c == '"' || c == '\'') {
            j = pp_litend(pp_cln, p, e);
            pp_poolput(pp_cln + p, j - p);
            p = j;
            continue;
        }
        if (c == '#' && p + 1 < e && pp_cln[p + 1] == '#') pp_die(56);
        pp_poolput(pp_cln + p, 1);
        p++;
    }
    return 0;
}

long pp_define(long p, long e) {
    long ns;
    long nl;
    long kind;
    long boff;
    p = pp_skipsp(p, e);
    if (p >= e || pp_isid0(pp_cln[p]) == 0) pp_die(55);
    ns = p;
    while (p < e && pp_isid(pp_cln[p])) p++;
    nl = p - ns;
    if (nl == 7 && pp_memeq(pp_cln + ns, "defined", 7)) pp_die(57);
    kind = 1;
    if (p < e && pp_cln[p] == '(') kind = 2;
    boff = pp_poollen;
    pp_storebody(p, e, kind);
    pp_setmac(pp_cln + ns, nl, kind, boff, pp_poollen - boff);
    return 0;
}

long pp_undef(long p, long e) {
    long ns;
    long m;
    p = pp_skipsp(p, e);
    if (p >= e || pp_isid0(pp_cln[p]) == 0) pp_die(55);
    ns = p;
    while (p < e && pp_isid(pp_cln[p])) p++;
    m = pp_hash[pp_slot(pp_cln + ns, p - ns)];
    if (m != 0) {
        if (m - 1 >= pp_menulo && m - 1 < pp_menuhi && pp_mkind[m - 1] != 0) pp_die_name(69, pp_cln + ns, p - ns);
        pp_mkind[m - 1] = 0;
    }
    return 0;
}

/* #line N ["name"] - also GNU's "# N "name"" form */
long pp_dline(long p, long e) {
    long v;
    long j;
    p = pp_skipsp(p, e);
    if (p >= e || pp_isdig(pp_cln[p]) == 0) pp_die(59);
    v = 0;
    while (p < e && pp_isdig(pp_cln[p])) {
        v = v * 10 + pp_cln[p] - '0';
        if (v > 2147483647) pp_die(59);
        p++;
    }
    p = pp_skipsp(p, e);
    if (p < e && pp_cln[p] == '"') {
        j = pp_litend(pp_cln, p, e);
        if (j - p >= 4096) pp_die(63);
        pp_fnlen[pp_depth] = j - p;
        j = 0;
        while (j < pp_fnlen[pp_depth]) {
            pp_fnbuf[pp_depth * 4096 + j] = pp_cln[p + j];
            j++;
        }
    }
    pp_ldelta = v - (pp_line + 1);
    return 0;
}

/* kind 0 #if, 1 #ifdef, 2 #ifndef */
long pp_dif(long p, long e, long kind) {
    long t;
    long ns;
    if (pp_isact() == 0) {
        pp_push(0, 0);
        return 0;
    }
    if (kind == 0) {
        t = 0;
        if (pp_eval(p, e) != 0) t = 1;
    } else {
        p = pp_skipsp(p, e);
        if (p >= e || pp_isid0(pp_cln[p]) == 0) pp_die(55);
        ns = p;
        while (p < e && pp_isid(pp_cln[p])) p++;
        t = 0;
        if (pp_lookup(pp_cln + ns, p - ns) >= 0) t = 1;
        if (kind == 2) t = 1 - t;
    }
    pp_push(1, t);
    return 0;
}

long pp_delif(long p, long e) {
    long d;
    d = pp_cdep;
    if (d == 0) pp_die(53);
    if (pp_celse[d]) pp_die(52);
    if (pp_cpar[d] && pp_cdone[d] == 0) {
        if (pp_eval(p, e) != 0) {
            pp_ctak[d] = 1;
            pp_cdone[d] = 1;
        } else {
            pp_ctak[d] = 0;
        }
    } else {
        pp_ctak[d] = 0;
    }
    return 0;
}

long pp_directive(long p, long e) {
    long ws;
    long wl;
    long c;
    long d;
    p = pp_skipsp(p, e);
    if (p >= e) return 0;
    c = pp_cln[p];
    if (pp_isdig(c)) {
        if (pp_isact()) pp_dline(p, e);
        return 0;
    }
    if (pp_isid0(c) == 0) {
        if (pp_isact()) pp_die(62);
        return 0;
    }
    ws = p;
    while (p < e && pp_isid(pp_cln[p])) p++;
    wl = p - ws;
    if (pp_weq(ws, wl, "if")) return pp_dif(p, e, 0);
    if (pp_weq(ws, wl, "ifdef")) return pp_dif(p, e, 1);
    if (pp_weq(ws, wl, "ifndef")) return pp_dif(p, e, 2);
    if (pp_weq(ws, wl, "elif")) return pp_delif(p, e);
    d = pp_cdep;
    if (pp_weq(ws, wl, "else")) {
        if (d == 0) pp_die(53);
        if (pp_celse[d]) pp_die(52);
        pp_celse[d] = 1;
        pp_ctak[d] = 0;
        if (pp_cpar[d] && pp_cdone[d] == 0) pp_ctak[d] = 1;
        pp_cdone[d] = 1;
        return 0;
    }
    if (pp_weq(ws, wl, "endif")) {
        if (d == 0) pp_die(53);
        pp_cdep--;
        return 0;
    }
    if (pp_isact() == 0) return 0;
    if (pp_weq(ws, wl, "define")) return pp_define(p, e);
    if (pp_weq(ws, wl, "undef")) return pp_undef(p, e);
    if (pp_weq(ws, wl, "include") || pp_weq(ws, wl, "include_next") || pp_weq(ws, wl, "import")) return pp_include(p, e);
    if (pp_weq(ws, wl, "line")) return pp_dline(p, e);
    if (pp_weq(ws, wl, "pragma")) {
        p = pp_skipsp(p, e);
        ws = p;
        while (p < e && pp_isid(pp_cln[p])) p++;
        if (pp_weq(ws, p - ws, "pack")) pp_die(60);
        pp_nprag++;
        return 0;
    }
    if (pp_weq(ws, wl, "warning")) {
        pp_say("kct_cc: #warning at line ");
        pp_say_num(pp_line);
        pp_say(":");
        pp_say_n(pp_cln + p, e - p);
        pp_say("\n");
        return 0;
    }
    if (pp_weq(ws, wl, "error")) {
        pp_say("kct_cc: #error:");
        pp_say_n(pp_cln + p, e - p);
        pp_say("\n");
        pp_die(61);
    }
    if (pp_weq(ws, wl, "ident") || pp_weq(ws, wl, "sccs")) return 0;
    pp_die_name(62, pp_cln + ws, wl);
    return 0;
}

long pp_doline(long ls, long le) {
    long p;
    long st;
    p = ls;
    while (p < le && pp_isspc(pp_cln[p])) p++;
    if (p < le && pp_cln[p] == '#') return pp_directive(p + 1, le);
    if (pp_isact()) {
        pp_out = src;
        pp_outlen = srclen;
        st = pp_outlen;
        pp_expand(pp_cln, ls, le);
        pp_fncheck(src, st, pp_outlen, 1);
        srclen = pp_outlen;
    }
    return 0;
}

/* one file: its raw text is in pp_raw; phases 1-3, then every line */
long pp_file(void) {
    long ls;
    long le;
    long base;
    pp_trigraphs();
    pp_phase23();
    base = pp_cdep;
    pp_line = 0;
    pp_ldelta = 0;
    ls = 0;
    while (ls < pp_clnlen) {
        le = ls;
        while (le < pp_clnlen && pp_cln[le] != '\n') le++;
        pp_line++;
        pp_curend = le;
        pp_doline(ls, le);
        if (le < pp_clnlen) {
            if (srclen >= 1048575) pp_die(44);
            src[srclen] = '\n';
            srclen++;
        }
        ls = le + 1;
    }
    if (pp_cdep != base) pp_die(54);
    return 0;
}

/* ---- stage 2A: macros inside #if, function-like ones too (C99 6.10.3;
   kct/cc/stage2a/STAGE2A_DESIGN_NOTE.txt) ----
   The #if line is cut into preprocessing tokens. A stack of contexts holds
   the line (the bottom) and each replacement being rescanned; a macro is
   disabled while its context is on the stack, and a name read while its
   macro is disabled is painted - never replaced again (6.10.3.4p2). Code
   text never comes here: a function-like USE in code text is still refused
   41 by pp_fncheck. Token flags: 1 whitespace before, 2 painted,
   4 placemarker. Fixed tables, no heap: full is 63. */

long px_add(char *s, long n, long fl) {
    long t;
    long i;
    if (px_ntok >= 262143) pp_die(63);
    if (px_splen + n >= 1048575) pp_die(63);
    t = px_ntok;
    px_ntok++;
    px_ts[t] = px_splen;
    px_tn[t] = n;
    px_tf[t] = fl;
    i = 0;
    while (i < n) {
        px_sp[px_splen] = s[i];
        px_splen++;
        i++;
    }
    return t;
}

/* a new token with t's spelling and the flags fl */
long px_copy(long t, long fl) {
    long c;
    if (px_ntok >= 262143) pp_die(63);
    c = px_ntok;
    px_ntok++;
    px_ts[c] = px_ts[t];
    px_tn[c] = px_tn[t];
    px_tf[c] = fl;
    return c;
}

long px_spc(long c) {
    if (px_splen >= 1048575) pp_die(63);
    px_sp[px_splen] = c;
    px_splen++;
    return 0;
}

/* the length of the C99 punctuator at b[i], longest first; 1 for any
   other byte */
long px_punct(char *b, long i, long e) {
    long c;
    long d;
    long f;
    c = b[i];
    d = 0;
    f = 0;
    if (i + 1 < e) d = b[i + 1];
    if (i + 2 < e) f = b[i + 2];
    if (c == '%' && d == ':' && f == '%' && i + 3 < e) {
        if (b[i + 3] == ':') return 4;
    }
    if (c == '.' && d == '.' && f == '.') return 3;
    if (c == '<' && d == '<' && f == '=') return 3;
    if (c == '>' && d == '>' && f == '=') return 3;
    if (c == '-' && (d == '>' || d == '-' || d == '=')) return 2;
    if (c == '+' && (d == '+' || d == '=')) return 2;
    if (c == '<' && (d == '<' || d == '=' || d == ':' || d == '%')) return 2;
    if (c == '>' && (d == '>' || d == '=')) return 2;
    if (c == '=' && d == '=') return 2;
    if (c == '!' && d == '=') return 2;
    if (c == '&' && (d == '&' || d == '=')) return 2;
    if (c == '|' && (d == '|' || d == '=')) return 2;
    if ((c == '*' || c == '/' || c == '^') && d == '=') return 2;
    if (c == '%' && (d == '=' || d == '>' || d == ':')) return 2;
    if (c == ':' && d == '>') return 2;
    if (c == '#' && d == '#') return 2;
    return 1;
}

/* the end of the one token that starts at b[i] (i < e, not white space):
   a literal (an L u U u8 prefix with it), a pp-number, a name, or a
   punctuator - the same cuts as pp_expand makes */
long px_tokend(char *b, long i, long e) {
    long c;
    long j;
    c = b[i];
    if (c == '"' || c == '\'') return pp_litend(b, i, e);
    if (pp_isdig(c) || (c == '.' && i + 1 < e && pp_isdig(b[i + 1]))) return pp_numend(b, i, e);
    if (pp_isid0(c)) {
        j = i;
        while (j < e && pp_isid(b[j])) j++;
        if (j < e && (b[j] == '"' || b[j] == '\'') && pp_isprefix(b + i, j - i)) return pp_litend(b, j, e);
        return j;
    }
    return i + px_punct(b, i, e);
}

/* b[s..e) cut into tokens appended to the store; returns the first one */
long px_lex(char *b, long s, long e) {
    long first;
    long i;
    long j;
    long c;
    long sp;
    first = px_ntok;
    i = s;
    sp = 0;
    while (i < e) {
        c = b[i];
        if (pp_isspc(c) || c == '\n') {
            sp = 1;
            i++;
            continue;
        }
        j = px_tokend(b, i, e);
        px_add(b + i, j - i, sp);
        sp = 0;
        i = j;
    }
    return first;
}

/* b[s..e) is exactly one token (6.10.3.3p3) */
long px_one(char *b, long s, long e) {
    if (s >= e) return 0;
    if (pp_isspc(b[s]) || b[s] == '\n') return 0;
    if (px_tokend(b, s, e) == e) return 1;
    return 0;
}

long px_is(long t, char *s) {
    long n;
    n = pp_strlen(s);
    if (px_tn[t] != n) return 0;
    return pp_memeq(px_sp + px_ts[t], s, n);
}

long px_same(long a, long b) {
    if (px_tn[a] != px_tn[b]) return 0;
    return pp_memeq(px_sp + px_ts[a], px_sp + px_ts[b], px_tn[a]);
}

/* a name: starts like one and is not a prefixed literal */
long px_isname(long t) {
    long c;
    if (px_tn[t] == 0) return 0;
    c = px_sp[px_ts[t]];
    if (pp_isid0(c) == 0) return 0;
    c = px_sp[px_ts[t] + px_tn[t] - 1];
    if (c == '"' || c == '\'') return 0;
    return 1;
}

/* the live macro a name token names, or -1 */
long px_mac(long t) {
    if (px_isname(t) == 0) return -1;
    return pp_lookup(px_sp + px_ts[t], px_tn[t]);
}

long px_die(long e, long m) {
    pp_die_name(e, pp_pool + pp_mname[m], pp_mnlen[m]);
    return 0;
}

long px_push(long b, long e, long m) {
    if (px_dep >= 1023) pp_die(63);
    px_cb[px_dep] = b;
    px_ce[px_dep] = e;
    px_cp[px_dep] = b;
    px_cm[px_dep] = m;
    px_dep++;
    if (m >= 0) px_dis[m]++;
    return 0;
}

long px_pop(void) {
    px_dep--;
    if (px_cm[px_dep] >= 0) px_dis[px_cm[px_dep]]--;
    return 0;
}

/* the next token, read across used-up contexts (popped, their macros
   enabled again), never below the floor context: -1 when the floor context
   is used up. A name read while its macro is disabled is painted. */
long px_get(void) {
    long d;
    long t;
    long m;
    while (1) {
        d = px_dep - 1;
        if (px_cp[d] < px_ce[d]) {
            t = px_cp[d];
            px_cp[d]++;
            px_lastctx = d;
            m = px_mac(t);
            if (m >= 0) {
                if (pp_mkind[m] != 3 && px_dis[m] > 0) px_tf[t] = px_tf[t] | 2;
            }
            return t;
        }
        if (d <= px_floor) return -1;
        px_pop();
    }
    return -1;
}

/* is the next token '('? Looked for across used-up contexts, which are
   popped while looking (GCC's model: f(2)(9) is 2+9+g). Taken if so. */
long px_lparen(void) {
    long d;
    long t;
    while (1) {
        d = px_dep - 1;
        if (px_cp[d] < px_ce[d]) {
            t = px_cp[d];
            if (px_is(t, "(")) {
                px_cp[d]++;
                return 1;
            }
            return 0;
        }
        if (d <= px_floor) return 0;
        px_pop();
    }
    return 0;
}

/* to the capture list (an argument being replaced) or to the #if text;
   the #if text gets a space before every token, so no two tokens join */
long px_emit(long t) {
    if (px_cap) {
        if (px_oln >= 262143) pp_die(63);
        px_ol[px_oln] = t;
        px_oln++;
        return 0;
    }
    pp_outc(' ');
    pp_outn(px_sp + px_ts[t], px_tn[t]);
    return 0;
}

/* __LINE__ __FILE__ __DATE__ __TIME__, as pp_builtin gives them */
long px_builtin(long m) {
    long id;
    long n;
    id = pp_mbody[m];
    if (id == 1) {
        n = to_digits(pp_line + pp_ldelta);
        return px_add(digits + 32 - n, n, 1);
    }
    if (id == 2) return px_add(pp_fnbuf + pp_depth * 4096, pp_fnlen[pp_depth], 1);
    if (id == 3) return px_add("\"Jan  1 1970\"", 13, 1);
    return px_add("\"00:00:00\"", 10, 1);
}

/* 'defined X' or 'defined ( X )' read on the #if line itself: the operand
   is not replaced; 1 or 0 goes out. A 'defined' from any replacement is not
   taken here - the evaluator refuses it, 45. */
long px_defined(void) {
    long t;
    long paren;
    long r;
    paren = 0;
    t = px_get();
    if (t >= 0) {
        if (px_is(t, "(")) {
            paren = 1;
            t = px_get();
        }
    }
    if (t < 0) pp_die(55);
    if (px_isname(t) == 0) pp_die(55);
    r = 0;
    if (pp_lookup(px_sp + px_ts[t], px_tn[t]) >= 0) r = 1;
    if (paren) {
        t = px_get();
        if (t < 0) pp_die(55);
        if (px_is(t, ")") == 0) pp_die(55);
    }
    if (r) return px_emit(px_add("1", 1, 1));
    return px_emit(px_add("0", 1, 1));
}

/* an object-like macro: its stored body, pushed with m disabled */
long px_obj(long m) {
    long b;
    b = px_lex(pp_pool, pp_mbody[m], pp_mbody[m] + pp_mblen[m]);
    px_push(b, px_ntok, m);
    return 0;
}

/* t names parameter k (0..np-1) of the definition whose names sit in
   px_pn[pb..pb+np); __VA_ARGS__ is np in a variadic macro; else -1 */
long px_param(long t, long pb, long np, long va) {
    long k;
    if (px_isname(t) == 0) return -1;
    k = 0;
    while (k < np) {
        if (px_same(px_pn[pb + k], t)) return k;
        k++;
    }
    if (va) {
        if (px_is(t, "__VA_ARGS__")) return np;
    }
    return -1;
}

/* the body token i is an operand of # or ## - its argument is used as
   written, not replaced first (6.10.3.1) */
long px_rawuse(long i, long bs, long de) {
    if (i > bs) {
        if (px_is(i - 1, "#") || px_is(i - 1, "##")) return 1;
    }
    if (i + 1 < de) {
        if (px_is(i + 1, "##")) return 1;
    }
    return 0;
}

/* one argument ends: its tokens are st..px_ntok */
long px_slot(long st) {
    if (px_asp >= 4095) pp_die(63);
    px_ab[px_asp] = st;
    px_ae[px_asp] = px_ntok;
    px_xb[px_asp] = -1;
    px_xe[px_asp] = -1;
    px_asp++;
    return 0;
}

/* argument s replaced completely, as if it were the rest of the line
   (6.10.3.1): a copy of it is read as a context of its own, above which
   nothing is read; the result copied into px_xb[s]..px_xe[s] */
long px_pre(long s) {
    long b;
    long i;
    long ofl;
    long ocap;
    long ols;
    b = px_ntok;
    i = px_ab[s];
    while (i < px_ae[s]) {
        px_copy(i, px_tf[i]);
        i++;
    }
    px_push(b, px_ntok, -1);
    ofl = px_floor;
    ocap = px_cap;
    ols = px_oln;
    px_floor = px_dep - 1;
    px_cap = 1;
    px_run();
    px_dep--;
    px_floor = ofl;
    px_cap = ocap;
    b = px_ntok;
    i = ols;
    while (i < px_oln) {
        px_copy(px_ol[i], px_tf[px_ol[i]]);
        i++;
    }
    px_xb[s] = b;
    px_xe[s] = px_ntok;
    px_oln = ols;
    return 0;
}

/* # (6.10.3.2): argument s as written, made a string literal - inner white
   space one space, none at the ends, \ and " escaped inside literals */
long px_str(long s, long fl) {
    long st;
    long j;
    long k;
    long q;
    long c;
    long t;
    st = px_splen;
    px_spc('"');
    j = px_ab[s];
    while (j < px_ae[s]) {
        if (j > px_ab[s] && (px_tf[j] & 1)) px_spc(' ');
        q = 0;
        c = px_sp[px_ts[j] + px_tn[j] - 1];
        if (c == '"' || c == '\'') q = 1;
        k = 0;
        while (k < px_tn[j]) {
            c = px_sp[px_ts[j] + k];
            if (q && (c == '"' || c == '\\')) px_spc('\\');
            px_spc(c);
            k++;
        }
        j++;
    }
    px_spc('"');
    if (px_ntok >= 262143) pp_die(63);
    t = px_ntok;
    px_ntok++;
    px_ts[t] = st;
    px_tn[t] = px_splen - st;
    px_tf[t] = fl;
    return t;
}

/* ## (6.10.3.3): the last token is pasted onto the one before it. A
   placemarker on either side gives the other; two real tokens must make
   exactly one token. The result is a new token: not painted. */
long px_glue(long m) {
    long l;
    long r;
    long s;
    long k;
    l = px_ntok - 2;
    r = px_ntok - 1;
    if (px_tf[r] & 4) {
        px_ntok--;
        return 0;
    }
    if (px_tf[l] & 4) {
        px_ts[l] = px_ts[r];
        px_tn[l] = px_tn[r];
        px_tf[l] = (px_tf[l] & 1) | (px_tf[r] & 2);
        px_ntok--;
        return 0;
    }
    s = px_splen;
    k = 0;
    while (k < px_tn[l]) {
        px_spc(px_sp[px_ts[l] + k]);
        k++;
    }
    k = 0;
    while (k < px_tn[r]) {
        px_spc(px_sp[px_ts[r] + k]);
        k++;
    }
    if (px_one(px_sp, s, px_splen) == 0) px_die(77, m);
    px_ts[l] = s;
    px_tn[l] = px_splen - s;
    px_tf[l] = px_tf[l] & 1;
    px_ntok--;
    return 0;
}

/* a call of function-like macro m, its '(' taken: the definition read and
   checked, the arguments collected, counted and replaced, the body
   substituted, ## pasted, the placemarkers dropped; the result pushed with
   m disabled (6.10.3.1-6.10.3.4) */
long px_fn(long m) {
    long db;
    long de;
    long i;
    long j;
    long k;
    long t;
    long np;
    long va;
    long pb;
    long bs;
    long ab;
    long na;
    long dp;
    long st;
    long s;
    long rb;
    long paste;
    /* the stored definition, as stage 1.5 stores it: from its '(' on */
    db = px_lex(pp_pool, pp_mbody[m], pp_mbody[m] + pp_mblen[m]);
    de = px_ntok;
    np = 0;
    va = 0;
    pb = px_psp;
    i = db + 1;
    if (i < de && px_is(i, ")")) {
        i++;
    } else {
        while (1) {
            if (i >= de) px_die(76, m);
            if (px_is(i, "...")) {
                va = 1;
                i++;
                if (i >= de) px_die(76, m);
                if (px_is(i, ")") == 0) px_die(76, m);
                i++;
                break;
            }
            if (px_isname(i) == 0) px_die(76, m);
            if (px_is(i, "__VA_ARGS__")) px_die(76, m);
            k = 0;
            while (k < np) {
                if (px_same(px_pn[pb + k], i)) px_die(76, m);
                k++;
            }
            if (px_psp >= 4095) pp_die(63);
            px_pn[px_psp] = i;
            px_psp++;
            np++;
            i++;
            if (i < de) {
                if (px_is(i, "...")) px_die(75, m);
            }
            if (i < de) {
                if (px_is(i, ")")) {
                    i++;
                    break;
                }
            }
            if (i >= de) px_die(76, m);
            if (px_is(i, ",") == 0) px_die(76, m);
            i++;
        }
    }
    bs = i;
    /* the body's constraints (6.10.3p5, 6.10.3.2p1, 6.10.3.3p1) and the
       forms that are not C99 */
    i = bs;
    while (i < de) {
        if (px_is(i, "__VA_ARGS__") && va == 0) px_die(74, m);
        if (px_is(i, "__VA_OPT__") || px_is(i, "%:") || px_is(i, "%:%:")) px_die(75, m);
        if (px_is(i, "#")) {
            if (i + 1 >= de) px_die(72, m);
            if (px_param(i + 1, pb, np, va) < 0) px_die(72, m);
        }
        if (px_is(i, "##")) {
            if (i == bs || i + 1 >= de) px_die(73, m);
            if (va && px_is(i - 1, ",") && px_is(i + 1, "__VA_ARGS__")) px_die(75, m);
        }
        i++;
    }
    /* the arguments: split at commas outside parentheses; the commas of
       the ... part stay in __VA_ARGS__ */
    ab = px_asp;
    na = 0;
    dp = 0;
    st = px_ntok;
    while (1) {
        t = px_get();
        if (t < 0) px_die(70, m);
        if (dp == 0 && px_is(t, ")")) {
            px_slot(st);
            na++;
            break;
        }
        if (dp == 0 && px_is(t, ",") && (va == 0 || na < np)) {
            px_slot(st);
            na++;
            st = px_ntok;
            continue;
        }
        if (px_is(t, "(")) dp++;
        if (px_is(t, ")")) dp--;
        px_copy(t, px_tf[t]);
    }
    if (np == 0 && va == 0 && na == 1 && px_ae[ab] == px_ab[ab]) na = 0;
    if (va == 0 && na != np) px_die(71, m);
    if (va && na < np + 1) px_die(71, m);
    /* every argument used outside # and ## is replaced first */
    i = bs;
    while (i < de) {
        k = px_param(i, pb, np, va);
        if (k >= 0) {
            if (px_rawuse(i, bs, de) == 0 && px_xb[ab + k] == -1) px_pre(ab + k);
        }
        i++;
    }
    /* the substitution, left to right; ## pastes as it goes */
    rb = px_ntok;
    paste = 0;
    i = bs;
    while (i < de) {
        if (px_is(i, "##")) {
            paste = 1;
            i++;
            continue;
        }
        if (px_is(i, "#")) {
            k = px_param(i + 1, pb, np, va);
            px_str(ab + k, px_tf[i] & 1);
            if (paste) {
                px_glue(m);
                paste = 0;
            }
            i = i + 2;
            continue;
        }
        k = px_param(i, pb, np, va);
        if (k < 0) {
            px_copy(i, px_tf[i] & 1);
            if (paste) {
                px_glue(m);
                paste = 0;
            }
            i++;
            continue;
        }
        s = ab + k;
        if (px_rawuse(i, bs, de)) {
            if (px_ae[s] == px_ab[s]) {
                px_add("", 0, 4 | (px_tf[i] & 1));
                if (paste) {
                    px_glue(m);
                    paste = 0;
                }
            } else {
                j = px_ab[s];
                while (j < px_ae[s]) {
                    if (j == px_ab[s]) {
                        px_copy(j, (px_tf[j] & 2) | (px_tf[i] & 1));
                    } else {
                        px_copy(j, px_tf[j]);
                    }
                    if (paste) {
                        px_glue(m);
                        paste = 0;
                    }
                    j++;
                }
            }
        } else {
            j = px_xb[s];
            while (j < px_xe[s]) {
                if (j == px_xb[s]) {
                    px_copy(j, (px_tf[j] & 2) | (px_tf[i] & 1));
                } else {
                    px_copy(j, px_tf[j]);
                }
                j++;
            }
        }
        i++;
    }
    /* the placemarkers go */
    i = rb;
    k = rb;
    while (i < px_ntok) {
        if ((px_tf[i] & 4) == 0) {
            px_ts[k] = px_ts[i];
            px_tn[k] = px_tn[i];
            px_tf[k] = px_tf[i];
            k++;
        }
        i++;
    }
    px_ntok = k;
    px_psp = pb;
    px_asp = ab;
    px_push(rb, px_ntok, m);
    return 0;
}

/* reads and replaces until the floor context is used up */
long px_run(void) {
    long t;
    long m;
    while (1) {
        t = px_get();
        if (t < 0) return 0;
        if ((px_tf[t] & 2) == 0 && px_isname(t)) {
            if (px_lastctx == 0 && px_cap == 0 && px_is(t, "defined")) {
                px_defined();
                continue;
            }
            m = pp_lookup(px_sp + px_ts[t], px_tn[t]);
            if (m >= 0) {
                if (pp_mkind[m] == 3) {
                    px_emit(px_builtin(m));
                    continue;
                }
                if (pp_mkind[m] == 1) {
                    px_obj(m);
                    continue;
                }
                if (px_lparen()) {
                    px_fn(m);
                    continue;
                }
            }
        }
        px_emit(t);
    }
    return 0;
}

/* the #if line pp_cln[p..e) replaced into pp_tmp2, pp_outlen long */
long px_ifline(long p, long e) {
    long b;
    px_ntok = 0;
    px_splen = 0;
    px_dep = 0;
    px_floor = 0;
    px_cap = 0;
    px_oln = 0;
    px_asp = 0;
    px_psp = 0;
    b = px_lex(pp_cln, p, e);
    px_push(b, px_ntok, -1);
    pp_out = pp_tmp2;
    pp_outlen = 0;
    px_run();
    px_dep = 0;
    return 0;
}

/* ---- #if expressions ---- */

unsigned long pp_eval(long p, long e) {
    unsigned long v;
    px_ifline(p, e);
    pp_eb = pp_tmp2;
    pp_ep = 0;
    pp_ee = pp_outlen;
    pp_skip = 0;
    pp_etok();
    v = pp_e_cond();
    if (pp_tk != 0) {
        if (pp_tk == 2 && pp_tko == ',') pp_die(51);
        pp_die(42);
    }
    return v;
}

/* token kinds: 0 end, 1 number (pp_tv, pp_tu), 2 operator (pp_tko);
   two-character operators: << 300, >> 301, <= 302, >= 303, == 304,
   != 305, && 306, || 307 */
long pp_etok(void) {
    long c;
    long d;
    long j;
    while (pp_ep < pp_ee && pp_isspc(pp_eb[pp_ep])) pp_ep++;
    if (pp_ep >= pp_ee) {
        pp_tk = 0;
        return 0;
    }
    c = pp_eb[pp_ep];
    if (pp_isdig(c) || c == '.') {
        j = pp_numend(pp_eb, pp_ep, pp_ee);
        pp_parsenum(pp_ep, j);
        pp_ep = j;
        pp_tk = 1;
        return 0;
    }
    if (c == '\'') {
        pp_parsechar();
        pp_tk = 1;
        return 0;
    }
    if (pp_isid0(c)) {
        j = pp_ep;
        while (j < pp_ee && pp_isid(pp_eb[j])) j++;
        if (j < pp_ee && pp_eb[j] == '\'' && pp_isprefix(pp_eb + pp_ep, j - pp_ep)) pp_die(46);
        if (j - pp_ep == 7 && pp_memeq(pp_eb + pp_ep, "defined", 7)) pp_die(45);
        pp_ep = j;
        pp_tk = 1;
        pp_tv = 0;
        pp_tu = 0;
        return 0;
    }
    d = 0;
    if (pp_ep + 1 < pp_ee) d = pp_eb[pp_ep + 1];
    pp_tk = 2;
    pp_tko = 0;
    if (c == '<' && d == '<') pp_tko = 300;
    if (c == '>' && d == '>') pp_tko = 301;
    if (c == '<' && d == '=') pp_tko = 302;
    if (c == '>' && d == '=') pp_tko = 303;
    if (c == '=' && d == '=') pp_tko = 304;
    if (c == '!' && d == '=') pp_tko = 305;
    if (c == '&' && d == '&') pp_tko = 306;
    if (c == '|' && d == '|') pp_tko = 307;
    if (pp_tko != 0) {
        pp_ep = pp_ep + 2;
        return 0;
    }
    if (pp_eisop(c)) {
        pp_tko = c;
        pp_ep++;
        return 0;
    }
    pp_die(42);
    return 0;
}

long pp_eisop(long op) {
    if (op == '(' || op == ')' || op == '+' || op == '-' || op == '*') return 1;
    if (op == '/' || op == '%' || op == '<' || op == '>' || op == '&') return 1;
    if (op == '^' || op == '|' || op == '!' || op == '~' || op == '?') return 1;
    if (op == ':' || op == ',') return 1;
    return 0;
}

/* an integer constant in pp_eb[s..e): its value in pp_tv, unsigned in pp_tu */
long pp_parsenum(long s, long e) {
    long i;
    long base;
    long d;
    long c;
    long u;
    long nd;
    unsigned long v;
    unsigned long ub;
    unsigned long ud;
    i = s;
    base = 10;
    if (pp_eb[i] == '0' && i + 1 < e && (pp_eb[i + 1] == 'x' || pp_eb[i + 1] == 'X')) {
        base = 16;
        i = i + 2;
    } else {
        if (pp_eb[i] == '0') base = 8;
    }
    v = 0;
    nd = 0;
    ub = base;
    while (i < e) {
        c = pp_eb[i];
        d = -1;
        if (c >= '0' && c <= '9') d = c - '0';
        if (base == 16) {
            if (c >= 'a' && c <= 'f') d = c - 'a' + 10;
            if (c >= 'A' && c <= 'F') d = c - 'A' + 10;
        }
        if (d < 0) break;
        if (d >= base) pp_die(47);
        ud = d;
        if (v > (pp_maxv - ud) / ub) pp_die(47);
        v = v * ub + ud;
        nd++;
        i++;
    }
    if (nd == 0 && base == 16) pp_die(47);
    u = 0;
    if (i < e && (pp_eb[i] == 'u' || pp_eb[i] == 'U')) {
        u = 1;
        i++;
    }
    if (i < e && pp_eb[i] == 'l') {
        i++;
        if (i < e && pp_eb[i] == 'l') i++;
    } else {
        if (i < e && pp_eb[i] == 'L') {
            i++;
            if (i < e && pp_eb[i] == 'L') i++;
        }
    }
    if (u == 0 && i < e && (pp_eb[i] == 'u' || pp_eb[i] == 'U')) {
        u = 1;
        i++;
    }
    if (i != e) {
        c = pp_eb[i];
        if (c == '.' || c == 'e' || c == 'E' || c == 'p' || c == 'P') pp_die(47);
        pp_die(48);
    }
    if (u == 0 && v >= pp_topbit) {
        if (base == 10) pp_die(47);
        u = 1;
    }
    pp_tv = v;
    pp_tu = u;
    return 0;
}

/* a character constant at pp_ep: plain or one escape; unsigned char */
long pp_parsechar(void) {
    long i;
    long c;
    long v;
    long n;
    i = pp_ep + 1;
    if (i >= pp_ee) pp_die(46);
    c = pp_eb[i];
    if (c == '\'') pp_die(46);
    if (c == '\\') {
        i++;
        if (i >= pp_ee) pp_die(46);
        c = pp_eb[i];
        i++;
        v = -1;
        if (c == 'n') v = 10;
        if (c == 't') v = 9;
        if (c == 'v') v = 11;
        if (c == 'b') v = 8;
        if (c == 'r') v = 13;
        if (c == 'f') v = 12;
        if (c == 'a') v = 7;
        if (c == '\\') v = 92;
        if (c == '\'') v = 39;
        if (c == '"') v = 34;
        if (c == '?') v = 63;
        if (c >= '0' && c <= '7') {
            v = c - '0';
            n = 1;
            while (n < 3 && i < pp_ee && pp_eb[i] >= '0' && pp_eb[i] <= '7') {
                v = v * 8 + pp_eb[i] - '0';
                i++;
                n++;
            }
        }
        if (c == 'x') {
            v = 0;
            n = 0;
            while (i < pp_ee && (pp_isdig(pp_eb[i]) || (pp_eb[i] >= 'a' && pp_eb[i] <= 'f') || (pp_eb[i] >= 'A' && pp_eb[i] <= 'F'))) {
                c = pp_eb[i];
                if (c >= 'a') {
                    c = c - 'a' + 10;
                } else {
                    if (c >= 'A') {
                        c = c - 'A' + 10;
                    } else {
                        c = c - '0';
                    }
                }
                v = v * 16 + c;
                if (v > 255) pp_die(46);
                i++;
                n++;
            }
            if (n == 0) pp_die(46);
        }
        if (v < 0 || v > 255) pp_die(46);
    } else {
        v = c;
        i++;
    }
    if (i >= pp_ee || pp_eb[i] != '\'') pp_die(46);
    pp_ep = i + 1;
    pp_tv = v;
    pp_tu = 0;
    return 0;
}

unsigned long pp_e_cond(void) {
    unsigned long c;
    unsigned long a;
    unsigned long b;
    long au;
    long bu;
    c = pp_e_lor();
    if (pp_tk == 2 && pp_tko == '?') {
        pp_etok();
        if (c == 0) pp_skip++;
        a = pp_e_cond();
        au = pp_eu;
        if (c == 0) pp_skip--;
        if (pp_tk != 2 || pp_tko != ':') pp_die(42);
        pp_etok();
        if (c != 0) pp_skip++;
        b = pp_e_cond();
        bu = pp_eu;
        if (c != 0) pp_skip--;
        pp_eu = au | bu;
        if (c != 0) return a;
        return b;
    }
    return c;
}

unsigned long pp_e_lor(void) {
    unsigned long l;
    unsigned long r;
    l = pp_e_land();
    while (pp_tk == 2 && pp_tko == 307) {
        pp_etok();
        if (l != 0) pp_skip++;
        r = pp_e_land();
        if (l != 0) pp_skip--;
        if (l != 0 || r != 0) {
            l = 1;
        } else {
            l = 0;
        }
        pp_eu = 0;
    }
    return l;
}

unsigned long pp_e_land(void) {
    unsigned long l;
    unsigned long r;
    l = pp_e_bor();
    while (pp_tk == 2 && pp_tko == 306) {
        pp_etok();
        if (l == 0) pp_skip++;
        r = pp_e_bor();
        if (l == 0) pp_skip--;
        if (l != 0 && r != 0) {
            l = 1;
        } else {
            l = 0;
        }
        pp_eu = 0;
    }
    return l;
}

unsigned long pp_e_bor(void) {
    unsigned long l;
    long lu;
    l = pp_e_bxor();
    lu = pp_eu;
    while (pp_tk == 2 && pp_tko == '|') {
        pp_etok();
        l = l | pp_e_bxor();
        lu = lu | pp_eu;
    }
    pp_eu = lu;
    return l;
}

unsigned long pp_e_bxor(void) {
    unsigned long l;
    long lu;
    l = pp_e_band();
    lu = pp_eu;
    while (pp_tk == 2 && pp_tko == '^') {
        pp_etok();
        l = l ^ pp_e_band();
        lu = lu | pp_eu;
    }
    pp_eu = lu;
    return l;
}

unsigned long pp_e_band(void) {
    unsigned long l;
    long lu;
    l = pp_e_equ();
    lu = pp_eu;
    while (pp_tk == 2 && pp_tko == '&') {
        pp_etok();
        l = l & pp_e_equ();
        lu = lu | pp_eu;
    }
    pp_eu = lu;
    return l;
}

unsigned long pp_e_equ(void) {
    unsigned long l;
    unsigned long r;
    long op;
    l = pp_e_rel();
    while (pp_tk == 2 && (pp_tko == 304 || pp_tko == 305)) {
        op = pp_tko;
        pp_etok();
        r = pp_e_rel();
        if ((op == 304 && l == r) || (op == 305 && l != r)) {
            l = 1;
        } else {
            l = 0;
        }
        pp_eu = 0;
    }
    return l;
}

unsigned long pp_e_rel(void) {
    unsigned long l;
    unsigned long r;
    unsigned long a;
    unsigned long b;
    long lu;
    long op;
    long t;
    l = pp_e_shf();
    lu = pp_eu;
    while (pp_tk == 2 && (pp_tko == '<' || pp_tko == '>' || pp_tko == 302 || pp_tko == 303)) {
        op = pp_tko;
        pp_etok();
        r = pp_e_shf();
        a = l;
        b = r;
        if ((lu | pp_eu) == 0) {
            a = a ^ pp_topbit;
            b = b ^ pp_topbit;
        }
        t = 0;
        if (op == '<' && a < b) t = 1;
        if (op == '>' && a > b) t = 1;
        if (op == 302 && a <= b) t = 1;
        if (op == 303 && a >= b) t = 1;
        l = t;
        lu = 0;
    }
    pp_eu = lu;
    return l;
}

unsigned long pp_e_shf(void) {
    unsigned long l;
    unsigned long r;
    long lu;
    long op;
    l = pp_e_add();
    lu = pp_eu;
    while (pp_tk == 2 && (pp_tko == 300 || pp_tko == 301)) {
        op = pp_tko;
        pp_etok();
        r = pp_e_add();
        if (r >= 64) {
            if (pp_skip == 0) pp_die(49);
            l = 0;
        } else {
            if (op == 300) {
                l = l << r;
            } else {
                if (lu == 0 && (l & pp_topbit) != 0) {
                    l = ~((~l) >> r);
                } else {
                    l = l >> r;
                }
            }
        }
    }
    pp_eu = lu;
    return l;
}

unsigned long pp_e_add(void) {
    unsigned long l;
    unsigned long r;
    long lu;
    long op;
    l = pp_e_mul();
    lu = pp_eu;
    while (pp_tk == 2 && (pp_tko == '+' || pp_tko == '-')) {
        op = pp_tko;
        pp_etok();
        r = pp_e_mul();
        if (op == '+') {
            l = l + r;
        } else {
            l = l - r;
        }
        lu = lu | pp_eu;
    }
    pp_eu = lu;
    return l;
}

unsigned long pp_e_mul(void) {
    unsigned long l;
    unsigned long r;
    unsigned long ma;
    unsigned long mb;
    unsigned long q;
    long lu;
    long op;
    long ln;
    long rn;
    l = pp_e_una();
    lu = pp_eu;
    while (pp_tk == 2 && (pp_tko == '*' || pp_tko == '/' || pp_tko == '%')) {
        op = pp_tko;
        pp_etok();
        r = pp_e_una();
        lu = lu | pp_eu;
        if (op == '*') {
            l = l * r;
        } else {
            if (r == 0) {
                if (pp_skip == 0) pp_die(50);
                l = 0;
            } else {
                if (lu) {
                    if (op == '/') {
                        l = l / r;
                    } else {
                        l = l % r;
                    }
                } else {
                    ln = 0;
                    rn = 0;
                    if ((l & pp_topbit) != 0) ln = 1;
                    if ((r & pp_topbit) != 0) rn = 1;
                    if (l == pp_topbit && r == pp_maxv) {
                        if (pp_skip == 0) pp_die(49);
                        l = 0;
                    } else {
                        ma = l;
                        mb = r;
                        if (ln) ma = 0 - l;
                        if (rn) mb = 0 - r;
                        if (op == '/') {
                            q = ma / mb;
                            if (ln != rn) q = 0 - q;
                        } else {
                            q = ma % mb;
                            if (ln) q = 0 - q;
                        }
                        l = q;
                    }
                }
            }
        }
    }
    pp_eu = lu;
    return l;
}

unsigned long pp_e_una(void) {
    unsigned long v;
    long op;
    if (pp_tk == 2 && (pp_tko == '+' || pp_tko == '-' || pp_tko == '~' || pp_tko == '!')) {
        op = pp_tko;
        pp_etok();
        v = pp_e_una();
        if (op == '-') v = 0 - v;
        if (op == '~') v = ~v;
        if (op == '!') {
            if (v == 0) {
                v = 1;
            } else {
                v = 0;
            }
            pp_eu = 0;
        }
        return v;
    }
    return pp_e_prim();
}

unsigned long pp_e_prim(void) {
    unsigned long v;
    long u;
    if (pp_tk == 1) {
        v = pp_tv;
        pp_eu = pp_tu;
        pp_etok();
        return v;
    }
    if (pp_tk == 2 && pp_tko == '(') {
        pp_etok();
        v = pp_e_cond();
        u = pp_eu;
        if (pp_tk != 2 || pp_tko != ')') pp_die(42);
        pp_etok();
        pp_eu = u;
        return v;
    }
    pp_die(42);
    return 0;
}

/* ---- includes ---- */

long pp_tabload(void) {
    long fd;
    if (pp_tabok) return 0;
    fd = sys_open("kct/lib/KCT_HEADERS.txt", 0, 0);
    if (fd < 0) pp_die_name(66, "kct/lib/KCT_HEADERS.txt", 23);
    pp_tablen = pp_readfd(fd, pp_tab, 65535);
    sys_close(fd);
    pp_tabok = 1;
    return 0;
}

/* the offset just after "<kind> <name> " on a line of the table, or -1 */
long pp_tabfind(char *kind, char *name, long n) {
    long i;
    long k;
    k = pp_strlen(kind);
    pp_tabload();
    i = 0;
    while (i < pp_tablen) {
        if (i + k + n + 2 <= pp_tablen) {
            if (pp_memeq(pp_tab + i, kind, k) && pp_tab[i + k] == ' ' && pp_memeq(pp_tab + i + k + 1, name, n) && pp_tab[i + k + 1 + n] == ' ') return i + k + n + 2;
        }
        while (i < pp_tablen && pp_tab[i] != '\n') i++;
        i++;
    }
    return -1;
}

/* the name of the file at this depth, as __FILE__ gives it, and its
   directory for "name" includes */
long pp_setname(long depth, char *path, long n) {
    long i;
    long sl;
    if (n + 2 >= 4096) pp_die(63);
    pp_fnbuf[depth * 4096] = '"';
    i = 0;
    sl = -1;
    while (i < n) {
        pp_fnbuf[depth * 4096 + 1 + i] = path[i];
        pp_dirbuf[depth * 4096 + i] = path[i];
        if (path[i] == '/') sl = i;
        i++;
    }
    pp_fnbuf[depth * 4096 + 1 + n] = '"';
    pp_fnlen[depth] = n + 2;
    pp_dirlen[depth] = 0;
    if (sl >= 0) pp_dirlen[depth] = sl + 1;
    return 0;
}

/* opens path (0-terminated in pp_path) into the chunk of this depth;
   returns the byte count, or -1 if it cannot be opened */
long pp_openread(char *path, long depth) {
    long fd;
    long n;
    fd = sys_open(path, 0, 0);
    if (fd < 0) return -1;
    n = pp_readfd(fd, pp_chunk(depth), 524287);
    sys_close(fd);
    return n;
}

/* our file for an include name: kct/lib/kct_ + the name's last part (after its last /).
   Opens it at depth nd into pp_path; returns its length, or -1 when we have no such file. */
long pp_kctfile(long ns, long nl, long nd) {
    long b;
    long i;
    long k;
    long n;
    char *pre;
    pre = "kct/lib/kct_";
    b = ns;
    i = ns;
    while (i < ns + nl) {
        if (pp_cln[i] == '/') b = i + 1;
        i++;
    }
    /* a name that is already ours (kct_...) is never prefixed again: no kct_kct_ (log 252) */
    if (ns + nl - b >= 4) {
        if (pp_cln[b] == 'k' && pp_cln[b + 1] == 'c' && pp_cln[b + 2] == 't' && pp_cln[b + 3] == '_') pre = "kct/lib/";
    }
    k = 0;
    while (pre[k] != 0) {
        pp_path[k] = pre[k];
        k++;
    }
    if (k + (ns + nl - b) + 1 >= 4096) pp_die(63);
    i = b;
    while (i < ns + nl) {
        pp_path[k] = pp_cln[i];
        k++;
        i++;
    }
    pp_path[k] = 0;
    n = pp_openread(pp_path, nd);
    if (n >= 0) {
        pp_say("kct_cc: our atom ");
        pp_say(pp_path);
        pp_say("\n");
    }
    return n;
}

long pp_include(long p, long e) {
    long ns;
    long nl;
    long angle;
    long q;
    long i;
    long n;
    long t;
    long found;
    long nd;
    char *s_raw;
    long s_rawlen;
    char *s_cln;
    long s_clnlen;
    long s_line;
    long s_ldelta;
    long s_curend;
    pp_ninc++;
    p = pp_skipsp(p, e);
    if (p >= e) pp_die(65);
    if (pp_cln[p] == '<') {
        angle = 1;
        q = '>';
    } else {
        if (pp_cln[p] != '"') pp_die(65);
        angle = 0;
        q = '"';
    }
    ns = p + 1;
    i = ns;
    while (i < e && pp_cln[i] != q) i++;
    if (i >= e) pp_die(65);
    nl = i - ns;
    nd = pp_depth + 1;
    if (nd >= 12) pp_die(63);
    found = 0;
    n = -1;
    if (found == 0) {
        t = pp_tabfind("FORWARD", pp_cln + ns, nl);
        if (t < 0) {
            /* the Architect's rule, built in: no FORWARD line - the include is answered by OUR
               file kct/lib/kct_<its file name> if it exists; the original is never opened;
               no such file - the compiler is missing it (64, named) */
            n = pp_kctfile(ns, nl, nd);
            if (n < 0) pp_die_name(64, pp_cln + ns, nl);
            found = 3;
        }
    }
    if (found == 0) {
        i = 0;
        while (t + i < pp_tablen && pp_tab[t + i] != '\n' && pp_tab[t + i] != ' ') {
            pp_path[i] = pp_tab[t + i];
            i++;
        }
        pp_path[i] = 0;
        n = pp_openread(pp_path, nd);
        if (n < 0) pp_die_name(66, pp_path, i);
        found = 2;
        t = pp_tabfind("OURS", pp_cln + ns, nl);
        if (t >= 0) {
            i = 0;
            while (i < pp_nused && pp_used[i] != t) i++;
            if (i == pp_nused) {
                if (pp_nused >= 255) pp_die(63);
                pp_used[pp_nused] = t;
                pp_nused++;
            }
        }
    }
    s_raw = pp_raw;
    s_rawlen = pp_rawlen;
    s_cln = pp_cln;
    s_clnlen = pp_clnlen;
    s_line = pp_line;
    s_ldelta = pp_ldelta;
    s_curend = pp_curend;
    pp_setname(nd, pp_path, pp_strlen(pp_path));
    pp_depth = nd;
    pp_raw = pp_chunk(nd);
    pp_rawlen = n;
    pp_cln = pp_raw + 524288;
    pp_file();
    pp_depth = nd - 1;
    pp_raw = s_raw;
    pp_rawlen = s_rawlen;
    pp_cln = s_cln;
    pp_clnlen = s_clnlen;
    pp_line = s_line;
    pp_ldelta = s_ldelta;
    pp_curend = s_curend;
    return 0;
}

/* after the main file: the OURS files of every header used, once each */
long pp_ours(void) {
    long k;
    long t;
    long i;
    long n;
    long a;
    long b;
    long seen;
    char *done;
    done = pp_done;
    pp_donelen = 0;
    k = 0;
    while (k < pp_nused) {
        t = pp_used[k];
        while (t < pp_tablen && pp_tab[t] != '\n') {
            while (t < pp_tablen && pp_tab[t] == ' ') t++;
            if (t >= pp_tablen || pp_tab[t] == '\n') break;
            i = 0;
            while (t < pp_tablen && pp_tab[t] != ' ' && pp_tab[t] != '\n') {
                if (i >= 4095) pp_die(63);
                pp_path[i] = pp_tab[t];
                i++;
                t++;
            }
            pp_path[i] = 0;
            seen = 0;
            a = 0;
            while (a < pp_donelen) {
                b = a;
                while (done[b] != 0) b++;
                if (b - a == i && pp_memeq(done + a, pp_path, i)) seen = 1;
                a = b + 1;
            }
            if (seen == 0) {
                if (pp_donelen + i + 1 >= 65536) pp_die(63);
                a = 0;
                while (a <= i) {
                    pp_done[pp_donelen] = pp_path[a];
                    pp_donelen++;
                    a++;
                }
                n = pp_openread(pp_path, 1);
                if (n < 0) pp_die_name(66, pp_path, i);
                pp_setname(1, pp_path, i);
                pp_depth = 1;
                pp_raw = pp_ch1;
                pp_rawlen = n;
                pp_cln = pp_ch1 + 524288;
                pp_file();
                pp_depth = 0;
            }
        }
        k++;
    }
    return 0;
}

/* the file named on the command line (from /proc/self/cmdline), if any,
   into pp_path; returns its length or 0 */
long pp_args(void) {
    long fd;
    long n;
    long i;
    long k;
    fd = sys_open("/proc/self/cmdline", 0, 0);
    if (fd < 0) return 0;
    n = pp_readfd(fd, pp_args_buf, 4095);
    sys_close(fd);
    i = 0;
    while (i < n && pp_args_buf[i] != 0) i++;
    i++;
    k = 0;
    while (i < n && pp_args_buf[i] != 0) {
        if (k >= 4095) pp_die(63);
        pp_path[k] = pp_args_buf[i];
        k++;
        i++;
    }
    pp_path[k] = 0;
    return k;
}

/* stage 1.1: the menu, read before every source (ROADMAP_1 S3, MENU-1) -
   its definitions stay in the macro table (names and bodies are copied
   into the pool by pp_setmac), its text is dropped, so the source's own
   line numbers do not move */
long pp_menu(char *name, long len) {
    long n;
    long i;
    i = 0;
    while (i < len) {
        pp_path[i] = name[i];
        i++;
    }
    pp_path[len] = 0;
    n = pp_openread(pp_path, 0);
    if (n < 0) {
        pp_say("kct_cc: the menu is read from kct/menu/ relative to where kct_cc starts - run it from the hypervision folder\n");
        pp_die_name(66, pp_path, len);
    }
    pp_setname(0, pp_path, len);
    pp_raw = pp_ch0;
    pp_rawlen = n;
    pp_cln = pp_ch0 + 524288;
    srclen = 0;
    pp_file();
    srclen = 0;
    return 0;
}

/* ---- STAGE 1.3: the fstat door, one atom wide (kct/cc/stage1_3/STAGE1_3_DESIGN_NOTE.txt,
 * ADDENDA 1-3). After the menus and before the program, the approved canonical
 * text of kct_fdinfo and its FNV-1a 64 receipt are copied into the compiler's own
 * memory. After compiling and before writing anything, the compiler reads its own
 * M0 output: C1 every @sys_ names a known label; C2 one fn_kct_fdinfo at most;
 * C3 sys_fstat only inside it; C4 inside it every call is sys_fstat, no string,
 * no foreign label; C5 its text, labels renumbered by definition order, equals
 * the approved text byte for byte and its receipt. Any failure: 68. ---- */
/* stage 1.4: the door table - approved function 0 kct_fdinfo (door sys_fstat),
 * 1 kct_argc and 2 kct_arg (door sys_argp); each with its own approved text
 * (65536 bytes of kc_appr each) and receipt words */
char kc_appr[196608];
long kc_apprn[3];
long kc_fphi[3];
long kc_fplo[3];
long kc_fphave[3];
long kc_fdn[3];
long kc_fs[3];
long kc_fe[3];
long kc_ncall[3];
char kc_can[65536];
long kc_cann;
long kc_lab[4096];
long kc_nlab;
long kc_used[6];
long kc_frontend;
long kc_num(char *name, long n) {
    long m;
    long i;
    long e;
    long v;
    long c;
    long got;
    m = pp_lookup(name, n);
    if (m < 0) return -1;
    if (pp_mkind[m] != 1) return -1;
    i = pp_mbody[m];
    e = i + pp_mblen[m];
    v = 0;
    got = 0;
    while (i < e) {
        c = pp_pool[i] & 255;
        if (c >= 48 && c <= 57) {
            v = v * 10 + c - 48;
            got = 1;
            if (v > 4294967295) return -1;
        } else {
            if (c != 32 && c != 9) return -1;
        }
        i++;
    }
    if (got == 0) return -1;
    return v;
}
long kc_load1(long ai, char *path, char *hin, char *lon) {
    long fd;
    long r;
    long base;
    kc_fphi[ai] = kc_num(hin, pp_strlen(hin));
    kc_fplo[ai] = kc_num(lon, pp_strlen(lon));
    kc_fphave[ai] = 0;
    if (kc_fphi[ai] >= 0 && kc_fplo[ai] >= 0) kc_fphave[ai] = 1;
    base = ai * 65536;
    kc_apprn[ai] = -1;
    fd = sys_open(path, 0, 0);
    if (fd < 0) return 0;
    kc_apprn[ai] = 0;
    while (1) {
        if (kc_apprn[ai] >= 65536) {
            kc_apprn[ai] = -1;
            break;
        }
        r = sys_read(fd, kc_appr + base + kc_apprn[ai], 65536 - kc_apprn[ai]);
        if (r < 0) {
            kc_apprn[ai] = -1;
            break;
        }
        if (r == 0) break;
        kc_apprn[ai] = kc_apprn[ai] + r;
    }
    sys_close(fd);
    return 0;
}
long kc_load() {
    kc_load1(0, "kct/menu/kct_approved_fdinfo.m0", "KCT_FDINFO_FP_HI", "KCT_FDINFO_FP_LO");
    kc_load1(1, "kct/menu/kct_approved_argc.m0", "KCT_ARGC_FP_HI", "KCT_ARGC_FP_LO");
    kc_load1(2, "kct/menu/kct_approved_arg.m0", "KCT_ARG_FP_HI", "KCT_ARG_FP_LO");
    return 0;
}
long kc_at(long p) {
    return get_out(p) & 255;
}
long kc_starts(long ls, long le, char *s) {
    long i;
    i = 0;
    while (s[i] != 0) {
        if (ls + i >= le) return 0;
        if (kc_at(ls + i) != s[i]) return 0;
        i++;
    }
    return 1;
}
long kc_lineis(long ls, long le, char *s) {
    if (kc_starts(ls, le, s) == 0) return 0;
    if (ls + pp_strlen(s) != le) return 0;
    return 1;
}
long kc_refuse(char *why) {
    pp_say("kct_cc: ");
    pp_say(why);
    pp_say("\n");
    pp_die(68);
    return 0;
}
long kc_sysname(long p, long le) {
    if (kc_lineis(p, le, "read")) return 1;
    if (kc_lineis(p, le, "write")) return 2;
    if (kc_lineis(p, le, "open")) return 3;
    if (kc_lineis(p, le, "close")) return 4;
    if (kc_lineis(p, le, "exit")) return 5;
    if (kc_lineis(p, le, "fstat")) return 6;
    if (kc_lineis(p, le, "argp")) return 7;
    return 0;
}
long kc_at_sign(long ls, long le) {
    long i;
    i = ls;
    while (i < le) {
        if (kc_at(i) == 64) return i;
        i++;
    }
    return -1;
}
long kc_labnum(long p, long le) {
    long v;
    long c;
    long got;
    v = 0;
    got = 0;
    while (p < le) {
        c = kc_at(p);
        if (c < 48 || c > 57) return -1;
        v = v * 10 + c - 48;
        got = 1;
        if (v > 1000000000) return -1;
        p++;
    }
    if (got == 0) return -1;
    return v;
}
long kc_ordinal(long n) {
    long i;
    i = 0;
    while (i < kc_nlab) {
        if (kc_lab[i] == n) return i + 1;
        i++;
    }
    return 0;
}
long kc_canc(long c) {
    if (kc_cann >= 65536) kc_refuse("kct_fdinfo is larger than the check can hold");
    kc_can[kc_cann] = c;
    kc_cann = kc_cann + 1;
    return 0;
}
long kc_cannum(long v) {
    long n;
    long i;
    n = to_digits(v);
    i = 32 - n;
    while (i < 32) {
        kc_canc(digits[i]);
        i = i + 1;
    }
    return 0;
}
/* C4 and C5 on fn_kct_fdinfo's text [fs, fe) */
char *kc_door(long ai) {
    if (ai == 0) return "@sys_fstat";
    return "@sys_argp";
}
char *kc_name(long ai) {
    if (ai == 0) return "kct_fdinfo";
    if (ai == 1) return "kct_argc";
    return "kct_arg";
}
long kc_atom(long fs, long fe, long ai) {
    long ls;
    long le;
    long a;
    long n;
    long k;
    long i;
    long w;
    unsigned long h;
    long hi;
    long lo;
    kc_nlab = 0;
    ls = fs;
    while (ls < fe) {
        le = ls;
        while (le < fe && kc_at(le) != 10) le++;
        if (kc_starts(ls, le, ":l_")) {
            n = kc_labnum(ls + 3, le);
            if (n < 0) kc_refuse("an approved atom has a label the check cannot read");
            if (kc_nlab >= 4096) kc_refuse("an approved atom has more labels than the check can hold");
            kc_lab[kc_nlab] = n;
            kc_nlab = kc_nlab + 1;
        }
        ls = le + 1;
    }
    kc_cann = 0;
    ls = fs;
    while (ls < fe) {
        le = ls;
        while (le < fe && kc_at(le) != 10) le++;
        a = kc_at_sign(ls, le);
        k = -1;
        i = ls;
        while (i < le) {
            if (kc_at(i) == 36) kc_refuse("inside an approved atom no string and no address - its bytes would lie outside the check");
            i++;
        }
        if (kc_starts(ls, le, ":l_")) k = ls + 3;
        if (a >= 0) {
            if (kc_starts(a, le, "@l_")) {
                k = a + 3;
            } else {
                if (kc_lineis(a, le, kc_door(ai)) == 0) kc_refuse("inside an approved atom every call must be its own door - no other call, no string");
            }
        }
        if (k >= 0) {
            n = kc_labnum(k, le);
            if (n < 0) kc_refuse("an approved atom has a label the check cannot read");
            n = kc_ordinal(n);
            if (n == 0) kc_refuse("an approved atom jumps to a label it does not define");
            i = ls;
            while (i < k) {
                kc_canc(kc_at(i));
                i++;
            }
            kc_cannum(n);
        } else {
            i = ls;
            while (i < le) {
                kc_canc(kc_at(i));
                i++;
            }
        }
        kc_canc(10);
        ls = le + 1;
    }
    i = 0;
    while (i < kc_cann) {
        w = sys_write(4 + ai, kc_can + i, kc_cann - i);
        if (w <= 0) break;
        i = i + w;
    }
    h = 3421674724;
    h = h << 32;
    h = h | 2216829733;
    i = 0;
    while (i < kc_cann) {
        h = h ^ (kc_can[i] & 255);
        h = h * 1099511628211;
        i++;
    }
    hi = h >> 32;
    lo = h & 4294967295;
    k = 1;
    if (kc_apprn[ai] != kc_cann) k = 0;
    if (kc_fphave[ai] == 0) k = 0;
    if (k == 1 && (kc_fphi[ai] != hi || kc_fplo[ai] != lo)) k = 0;
    i = 0;
    while (k == 1 && i < kc_cann) {
        if ((kc_appr[ai * 65536 + i] & 255) != (kc_can[i] & 255)) k = 0;
        i++;
    }
    if (k == 0) {
        pp_say("kct_cc: ");
        pp_say(kc_name(ai));
        pp_say(" fingerprint ");
        pp_say_num(hi);
        pp_say(" ");
        pp_say_num(lo);
        pp_say(" (canonical text ");
        pp_say_num(kc_cann);
        pp_say(" bytes) is not the approved one\n");
        kc_refuse("its door refused: no approved atom with this text");
    }
    return 0;
}
/* which approved function a ":fn_" line starts: 0 kct_fdinfo, 1 kct_argc, 2 kct_arg, -1 none */
long kc_apname(long ls, long le) {
    if (kc_lineis(ls, le, ":fn_kct_fdinfo")) return 0;
    if (kc_lineis(ls, le, ":fn_kct_argc")) return 1;
    if (kc_lineis(ls, le, ":fn_kct_arg")) return 2;
    return -1;
}
/* C1-C3 over the whole code, by the door table; it also records which of the
 * five helpers some line calls (kc_used, by kc_sysname's whole-line match) */
long kc_scan() {
    long ls;
    long le;
    long cur;
    long cend;
    long a;
    long k;
    long ai;
    ai = 0;
    while (ai < 3) {
        kc_fdn[ai] = 0;
        kc_fs[ai] = -1;
        kc_fe[ai] = -1;
        kc_ncall[ai] = 0;
        ai++;
    }
    k = 0;
    while (k < 6) {
        kc_used[k] = 0;
        k++;
    }
    ls = 0;
    cur = -1;
    cend = outlen;
    while (ls < outlen) {
        le = ls;
        while (le < outlen && kc_at(le) != 10) le++;
        if (kc_starts(ls, le, ":str_")) {
            cend = ls;
            break;
        }
        if (kc_starts(ls, le, ":fn_")) {
            if (cur >= 0) kc_fe[cur] = ls;
            cur = kc_apname(ls, le);
            if (cur >= 0) {
                kc_fdn[cur] = kc_fdn[cur] + 1;
                kc_fs[cur] = ls;
            }
        }
        a = kc_at_sign(ls, le);
        if (a >= 0) {
            if (kc_starts(a, le, "@sys_")) {
                k = kc_sysname(a + 5, le);
                if (k == 0) kc_refuse("a call to a system label no stage of KCT makes");
                if (k <= 5) kc_used[k] = 1;
                if (k == 6) {
                    if (cur != 0) kc_refuse("sys_fstat outside the approved kct_fdinfo");
                    kc_ncall[0] = kc_ncall[0] + 1;
                }
                if (k == 7) {
                    if (cur != 1 && cur != 2) kc_refuse("sys_argp outside the approved kct_argc and kct_arg");
                    kc_ncall[cur] = kc_ncall[cur] + 1;
                }
            }
        }
        ls = le + 1;
    }
    if (cur >= 0) kc_fe[cur] = cend;
    return 0;
}
/* C4 and C5 for each approved function the program defines, AFTER the blanking
 * (stage 1.5 N4: approvals fingerprint what ships); returns the doors to emit:
 * 1 sys_fstat, 2 sys_argp, 3 both */
long kc_check() {
    long ai;
    long door;
    door = 0;
    ai = 0;
    while (ai < 3) {
        if (kc_fdn[ai] > 1) kc_refuse("an approved atom defined more than once");
        if (kc_fdn[ai] == 1) {
            kc_atom(kc_fs[ai], kc_fe[ai], ai);
            if (kc_ncall[ai] == 0) kc_refuse("an approved atom without its door call");
            if (ai == 0) door = door | 1;
            if (ai > 0) door = door | 2;
        }
        ai++;
    }
    return door;
}
/* stage 1.5 (design note N1 N2, ADDENDA 1-4). emit_front ends with the startup
 * and then the five helpers, in this order and with exactly this text: */
char *kc_htext(long k) {
    if (k == 1) return ":sys_read\npush_rbp\nmov_rbp_rsp\nmov_rdi_rbp_disp8 20\nmov_rsi_rbp_disp8 18\nmov_rdx_rbp_disp8 10\nmov_eax_imm32 %0\nsyscall\npop_rbp\nret\n";
    if (k == 2) return ":sys_write\npush_rbp\nmov_rbp_rsp\nmov_rdi_rbp_disp8 20\nmov_rsi_rbp_disp8 18\nmov_rdx_rbp_disp8 10\nmov_eax_imm32 %1\nsyscall\npop_rbp\nret\n";
    if (k == 3) return ":sys_open\npush_rbp\nmov_rbp_rsp\nmov_rdi_rbp_disp8 20\nmov_rsi_rbp_disp8 18\nmov_rdx_rbp_disp8 10\nmov_eax_imm32 %2\nsyscall\npop_rbp\nret\n";
    if (k == 4) return ":sys_close\npush_rbp\nmov_rbp_rsp\nmov_rdi_rbp_disp8 10\nmov_eax_imm32 %3\nsyscall\npop_rbp\nret\n";
    return ":sys_exit\npush_rbp\nmov_rbp_rsp\nmov_rdi_rbp_disp8 10\nmov_eax_imm32 %60\nsyscall\n";
}
/* each helper's machine bytes: read, write, open 25; close 17; exit 15 */
long kc_hbytes(long k) {
    if (k <= 3) return 25;
    if (k == 4) return 17;
    return 15;
}
long kc_front_wrong() {
    pp_say("kct_cc: the front of the output is not the one stage 1.5 knows - nothing written\n");
    pp_die(68);
    return 0;
}
/* the front's text at p equals s, byte for byte */
long kc_match(long p, char *s) {
    long i;
    i = 0;
    while (s[i] != 0) {
        if (p + i >= kc_frontend) return 0;
        if (kc_at(p + i) != s[i]) return 0;
        i++;
    }
    return 1;
}
/* N2 UNUSED HELPERS BLANKED: each helper no line calls has every character but
 * its newlines overwritten with a space - lines of only spaces, which m0 takes
 * (ADDENDUM 1) - and its machine bytes taken off the code size.
 * N1 THE STARTUP IN PLACE: in a program that gets sys_argp the 68-character
 * startup becomes, the same 68 characters, one that zeroes rbp first (code + 2).
 * Same lengths: no position in the output moves. */
long kc_shape(long argp) {
    long p;
    long k;
    long n;
    long i;
    char *old;
    char *put;
    old = ":rt_start\ncall_rel32 @fn_main\nmov_rdi_rax\nmov_eax_imm32 %60\nsyscall\n";
    put = ":rt_start\n31 ed\ncall_rel32 @fn_main\n48 89 c7\nb8 %60\n0f 05          \n";
    if (pp_strlen(put) != pp_strlen(old)) kc_front_wrong();
    p = kc_frontend;
    k = 5;
    while (k >= 1) {
        n = pp_strlen(kc_htext(k));
        p = p - n;
        if (p < 0) kc_front_wrong();
        if (kc_match(p, kc_htext(k)) == 0) kc_front_wrong();
        if (kc_used[k] == 0) {
            i = p;
            while (i < p + n) {
                if (kc_at(i) != 10) put_out(i, 32);
                i++;
            }
            code = code - kc_hbytes(k);
        }
        k = k - 1;
    }
    p = p - pp_strlen(old);
    if (p < 0) kc_front_wrong();
    if (kc_match(p, old) == 0) kc_front_wrong();
    if (argp > 0) {
        n = 0;
        while (put[n] != 0) {
            put_out(p + n, put[n]);
            n++;
        }
        code = code + 2;
    }
    return 0;
}

/* ---- file-scope static fn pass + permanent heap-family refusal (rc=78) ---- */
/* Keeps P1 (lines 3-2253 == M2.c) intact.
   1. Refuses any identifier outside comments/strings matching heap-allocator
      families or derivatives (case-insensitive): *malloc*, *calloc*, *realloc*,
      *memalign*, *valloc*, *aligned_alloc*, *alloca*, *cfree*, and free/xfree/
      free_ and _free - exiting with rc=78 (pp_die_name).
   2. Strips 'static' ONLY at brace depth 0, paren depth 0, before a function
      declarator (<type> <name> '('). Leaves function-local static, file-scope
      static globals/arrays, static struct tags, parameter static, and double
      static untouched so M2 refuses them. */
long ps_has_ci(long p, long n, char *sub) {
    long sl;
    long a;
    long b;
    long ca;
    long cb;
    long ok;
    sl = 0;
    while (sub[sl] != 0) sl = sl + 1;
    if (sl > n) return 0;
    a = 0;
    while (a + sl <= n) {
        ok = 1;
        b = 0;
        while (b < sl) {
            ca = src[p + a + b];
            if (ca >= 'A' && ca <= 'Z') ca = ca + 32;
            cb = sub[b];
            if (ca != cb) {
                ok = 0;
                break;
            }
            b = b + 1;
        }
        if (ok) return 1;
        a = a + 1;
    }
    return 0;
}

long ps_eq_ci(long p, long n, char *s) {
    long i;
    long ca;
    i = 0;
    while (s[i] != 0) {
        if (i >= n) return 0;
        ca = src[p + i];
        if (ca >= 'A' && ca <= 'Z') ca = ca + 32;
        if (ca != s[i]) return 0;
        i = i + 1;
    }
    return i == n;
}

long ps_is_heap_id(long p, long n) {
    if (ps_has_ci(p, n, "malloc")) return 1;
    if (ps_has_ci(p, n, "calloc")) return 1;
    if (ps_has_ci(p, n, "realloc")) return 1;
    if (ps_has_ci(p, n, "memalign")) return 1;
    if (ps_has_ci(p, n, "valloc")) return 1;
    if (ps_has_ci(p, n, "aligned_alloc")) return 1;
    if (ps_has_ci(p, n, "alloca")) return 1;
    if (ps_has_ci(p, n, "cfree")) return 1;
    if (ps_eq_ci(p, n, "free")) return 1;
    if (ps_eq_ci(p, n, "xfree")) return 1;
    if (n >= 5 && ps_eq_ci(p, 5, "free_")) return 1;
    if (n >= 5 && ps_eq_ci(p + n - 5, 5, "_free")) return 1;
    return 0;
}

long pp_static_fn(void) {
    long i;
    long j;
    long n;
    long bd;
    long pd;
    long k;
    long c;
    long got_t;
    long ok;
    long go;
    i = 0;
    bd = 0;
    pd = 0;
    while (i < srclen) {
        c = src[i];
        if (c == '"' || c == '\'') {
            i = i + 1;
            while (i < srclen && src[i] != c) {
                if (src[i] == '\\' && i + 1 < srclen) i = i + 2;
                else i = i + 1;
            }
            if (i < srclen) i = i + 1;
        } else if (i + 1 < srclen && c == '/' && src[i + 1] == '*') {
            i = i + 2;
            while (i + 1 < srclen && !(src[i] == '*' && src[i + 1] == '/')) i = i + 1;
            if (i + 1 < srclen) i = i + 2;
        } else if (i + 1 < srclen && c == '/' && src[i + 1] == '/') {
            i = i + 2;
            while (i < srclen && src[i] != '\n') i = i + 1;
        } else if (c == '{') {
            bd = bd + 1;
            i = i + 1;
        } else if (c == '}') {
            if (bd > 0) bd = bd - 1;
            i = i + 1;
        } else if (c == '(') {
            pd = pd + 1;
            i = i + 1;
        } else if (c == ')') {
            if (pd > 0) pd = pd - 1;
            i = i + 1;
        } else if ((c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z') || c == '_') {
            n = 0;
            while (i + n < srclen) {
                k = src[i + n];
                if ((k >= 'a' && k <= 'z') || (k >= 'A' && k <= 'Z') || (k >= '0' && k <= '9') || k == '_') n = n + 1;
                else break;
            }
            if (ps_is_heap_id(i, n)) pp_die_name(78, src + i, n);
            if (bd == 0 && pd == 0 && kw_at(i, n, "static")) {
                j = i + n;
                got_t = 0;
                ok = 1;
                go = 1;
                while (go && j < srclen) {
                    k = src[j];
                    if (k == ' ' || k == '\t' || k == '\n' || k == 13 || k == 11 || k == 12) j = j + 1;
                    else if (j + 1 < srclen && k == '/' && src[j + 1] == '*') {
                        j = j + 2;
                        while (j + 1 < srclen && !(src[j] == '*' && src[j + 1] == '/')) j = j + 1;
                        if (j + 1 < srclen) j = j + 2;
                    } else if (j + 1 < srclen && k == '/' && src[j + 1] == '/') {
                        j = j + 2;
                        while (j < srclen && src[j] != '\n') j = j + 1;
                    } else go = 0;
                }
                if (j < srclen && ((src[j] >= 'a' && src[j] <= 'z') || (src[j] >= 'A' && src[j] <= 'Z') || src[j] == '_')) {
                    k = 0;
                    while (j + k < srclen && ((src[j + k] >= 'a' && src[j + k] <= 'z') || (src[j + k] >= 'A' && src[j + k] <= 'Z') || (src[j + k] >= '0' && src[j + k] <= '9') || src[j + k] == '_')) k = k + 1;
                    if (kw_at(j, k, "struct")) {
                        j = j + k;
                        while (j < srclen && (src[j] == ' ' || src[j] == '\t' || src[j] == '\n' || src[j] == 13)) j = j + 1;
                        k = 0;
                        while (j + k < srclen && ((src[j + k] >= 'a' && src[j + k] <= 'z') || (src[j + k] >= 'A' && src[j + k] <= 'Z') || (src[j + k] >= '0' && src[j + k] <= '9') || src[j + k] == '_')) k = k + 1;
                        if (k > 0) {
                            j = j + k;
                            got_t = 1;
                        } else ok = 0;
                    }
                }
                if (ok && !got_t) {
                    go = 1;
                    while (go && j < srclen) {
                        while (j < srclen && (src[j] == ' ' || src[j] == '\t' || src[j] == '\n' || src[j] == 13)) j = j + 1;
                        k = 0;
                        while (j + k < srclen && ((src[j + k] >= 'a' && src[j + k] <= 'z') || (src[j + k] >= 'A' && src[j + k] <= 'Z') || (src[j + k] >= '0' && src[j + k] <= '9') || src[j + k] == '_')) k = k + 1;
                        if (k > 0 && (kw_at(j, k, "unsigned") || kw_at(j, k, "signed") || kw_at(j, k, "long") || kw_at(j, k, "int") || kw_at(j, k, "short") || kw_at(j, k, "char") || kw_at(j, k, "void"))) {
                            got_t = 1;
                            j = j + k;
                        } else go = 0;
                    }
                }
                if (ok && got_t) {
                    go = 1;
                    while (go && j < srclen) {
                        while (j < srclen && (src[j] == ' ' || src[j] == '\t' || src[j] == '\n' || src[j] == 13)) j = j + 1;
                        if (j < srclen && src[j] == '*') j = j + 1;
                        else go = 0;
                    }
                    k = 0;
                    while (j + k < srclen && ((src[j + k] >= 'a' && src[j + k] <= 'z') || (src[j + k] >= 'A' && src[j + k] <= 'Z') || (src[j + k] >= '0' && src[j + k] <= '9') || src[j + k] == '_')) k = k + 1;
                    if (k > 0 && !kw_at(j, k, "static") && !kw_at(j, k, "struct")) {
                        j = j + k;
                        while (j < srclen && (src[j] == ' ' || src[j] == '\t' || src[j] == '\n' || src[j] == 13)) j = j + 1;
                        if (j < srclen && src[j] == '(') {
                            k = 0;
                            while (k < 6) {
                                src[i + k] = ' ';
                                k = k + 1;
                            }
                        }
                    }
                }
            }
            i = i + n;
        } else {
            i = i + 1;
        }
    }
    return 0;
}

long pp_run(void) {
    long n;
    long k;
    long w;
    pp_topbit = 1;
    pp_topbit = pp_topbit << 63;
    pp_maxv = 0;
    pp_maxv = ~pp_maxv;
    pp_defstr("__STDC__", "1");
    pp_defstr("__STDC_VERSION__", "199901L");
    pp_defstr("__STDC_HOSTED__", "0");
    pp_defstr("__x86_64__", "1");
    pp_defstr("__LP64__", "1");
    pp_defbi("__LINE__", 1);
    pp_defbi("__FILE__", 2);
    pp_defbi("__DATE__", 3);
    pp_defbi("__TIME__", 4);
    pp_depth = 0;
    pp_menulo = pp_nmac;
    pp_menu("kct/menu/kct_master_definition_sec1.c", 37);
    pp_menu("kct/menu/kct_master_definition_sec2.c", 37);
    pp_menu("kct/menu/kct_master_definition_kct.c", 36);
    pp_menuhi = pp_nmac;
    kc_load();
    k = pp_args();
    if (k > 0) {
        n = pp_openread(pp_path, 0);
        if (n < 0) pp_die_name(66, pp_path, k);
        pp_setname(0, pp_path, k);
    } else {
        n = pp_readfd(0, pp_ch0, 524287);
        pp_setname(0, "<stdin>", 7);
    }
    pp_raw = pp_ch0;
    pp_rawlen = n;
    pp_cln = pp_ch0 + 524288;
    srclen = 0;
    pp_file();
    pp_ours();
    pp_static_fn();
    k = 0;
    while (k < srclen) {
        w = sys_write(3, src + k, srclen - k);
        if (w <= 0) break;
        k = k + w;
    }
    if (pp_ninc > 0 || pp_nprag > 0) {
        pp_say("kct_cc: report includes ");
        pp_say_num(pp_ninc);
        pp_say(" tree ");
        pp_say_num(pp_ntree);
        pp_say(" pragmas ");
        pp_say_num(pp_nprag);
        pp_say("\n");
    }
    return 0;
}

long main() {
    long door;
    long dsz;
    long done;
    long w;
    long chunk;
    long wi;
    pp_run();
    outlen = 0;
    emit_front();
    kc_frontend = outlen;
    code = 298;
    gnext = 6291456;
    pos = 0;
    next_token();
    while (tok != 0) parse_toplevel();
    emit_strings();
    kc_scan();
    kc_shape(kc_fdn[1] + kc_fdn[2]);
    door = kc_check();
    if (door & 1) {
        emit_s(":sys_fstat\npush_rbp\nmov_rbp_rsp\nmov_rdi_rbp_disp8 18\nmov_rsi_rbp_disp8 10\nmov_eax_imm32 %5\nsyscall\npop_rbp\nret\n");
        code = code + 21;
    }
    if (door & 2) {
        emit_s(":sys_argp\npush_rbp\nmov_rbp_rsp\nlea_rax_rbp_disp32 %0\n:sys_argp_loop\npush_rax\nload_64\ntest_rax_rax\nje_rel32 @sys_argp_done\npop_rbx\njmp_rel32 @sys_argp_loop\n:sys_argp_done\npop_rax\nadd_rax_imm32 %16\npop_rbp\nret\n");
        code = code + 39;
    }
    dsz = (gnext - 6291456 + 7) / 8 * 8;
    if (dsz < 8) dsz = 8;
    put10(code, pa);
    put10(code, pb);
    put10(dsz, pc);
    done = 0;
    while (done < outlen) {
        chunk = done / 1048576;
        wi = 1048576 - done % 1048576;
        if (wi > outlen - done) wi = outlen - done;
        w = 0;
        if (chunk == 0) w = sys_write(1, o0 + done % 1048576, wi);
        if (chunk == 1) w = sys_write(1, o1 + done % 1048576, wi);
        if (chunk == 2) w = sys_write(1, o2 + done % 1048576, wi);
        if (chunk == 3) w = sys_write(1, o3 + done % 1048576, wi);
        if (chunk == 4) w = sys_write(1, o4 + done % 1048576, wi);
        if (chunk == 5) w = sys_write(1, o5 + done % 1048576, wi);
        if (chunk == 6) w = sys_write(1, o6 + done % 1048576, wi);
        if (chunk == 7) w = sys_write(1, o7 + done % 1048576, wi);
        if (chunk == 8) w = sys_write(1, o8 + done % 1048576, wi);
        if (chunk == 9) w = sys_write(1, o9 + done % 1048576, wi);
        if (chunk == 10) w = sys_write(1, o10 + done % 1048576, wi);
        if (chunk == 11) w = sys_write(1, o11 + done % 1048576, wi);
        if (chunk == 12) w = sys_write(1, o12 + done % 1048576, wi);
        if (chunk == 13) w = sys_write(1, o13 + done % 1048576, wi);
        if (chunk == 14) w = sys_write(1, o14 + done % 1048576, wi);
        if (chunk == 15) w = sys_write(1, o15 + done % 1048576, wi);
        if (w <= 0) die(4);
        done = done + w;
    }
    return 0;
}
