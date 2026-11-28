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
long main() {
    long n;
    long go;
    long dsz;
    long done;
    long w;
    long chunk;
    long wi;
    srclen = 0;
    go = 1;
    while (go) {
        if (1048576 - srclen == 0) die(9);
        n = sys_read(0, src + srclen, 1048576 - srclen);
        if (n < 0) die(3);
        if (n == 0) {
            go = 0;
        } else {
            srclen = srclen + n;
        }
    }
    outlen = 0;
    emit_front();
    code = 298;
    gnext = 6291456;
    pos = 0;
    next_token();
    while (tok != 0) parse_toplevel();
    emit_strings();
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
