/*
TOOL        kct_catalog v1
MEANING     ROADMAP_1 S6, vote 18-1: the menu in the light - one 7-bit line per menu
            word, approved atom and library line, then one TOTAL line
            (kct/catalog/CATALOG_DESIGN_NOTE.txt and its ADDENDUM 1)
READS       kct/menu/kct_master_definition_sec1.c, _sec2.c, _kct.c (the compiler's
            order); kct/menu/kct_approved_fdinfo.m0, _argc.m0, _arg.m0;
            kct/lib/KCT_TABLE.txt - each opened to read only (flag 0)
WRITES      fd 1, all at once, after every file is read and checked; fd 2 only
            to name a receipt mismatch
LINES       WORD | <file> | <line> | <KIND> | <NAME> | <value> | <home> | <source> | fnv <hi> <lo>
            ATOM | <name> | door <label> | receipt <hi> <lo> | text <file> <bytes> | fnv <hi> <lo>
            LIB | <their name> | <our name> | <our file>
            TOTAL | words <W> | atoms <A> | libs <L> | max_line <B>
STATUS      0 written; 1 a file not opened, not read, or too large to hold;
            2 a file breaks the shape it must have, or an approved text's fnv
            differs from its menu receipt (the team's vote on r37: refuse -
            the atom and both pairs named on fd 2); 3 a line over 1024 bytes;
            4 a write failed. On 1, 2 and 3 nothing is written - every check
            comes before the first write. On 4 a write failed partway: what
            was already out stays out, and it never holds a complete TOTAL
            line, so a reader takes the catalog only with its TOTAL line and
            exit 0 (Astra's measurement, r36)
RUN FROM    the hypervision root
*/
long sys_open(char *path, long flags, long mode);
long sys_close(long fd);

#define CAT_FILE_CAP 65536
#define CAT_OUT_CAP 524288
#define CAT_LINE_MAX 1024
char cat_file[CAT_FILE_CAP];
long cat_filen;
char cat_out[CAT_OUT_CAP];
long cat_outn;
long cat_linestart;
long cat_maxline;
long cat_err;
long cat_words;
long cat_atoms;
long cat_libs;
long cat_rcpt[6];
long cat_rhave[6];

/* the first failure is the one reported */
long cat_fail(long code)
{
    if (cat_err == 0) cat_err = code;
    return code;
}

long cat_c(long c)
{
    if (cat_outn >= CAT_OUT_CAP) return cat_fail(1);
    cat_out[cat_outn] = c;
    cat_outn += 1;
    return 0;
}

long cat_s(char *s)
{
    long i;
    i = 0;
    while (s[i] != 0) {
        cat_c(s[i] & 255);
        i += 1;
    }
    return 0;
}

/* cat_file[a, b) to the output, as it is */
long cat_r(long a, long b)
{
    while (a < b) {
        cat_c(cat_file[a] & 255);
        a += 1;
    }
    return 0;
}

long cat_n(long v)
{
    char t[24];
    long k;
    k = 0;
    if (v == 0) return cat_c(48);
    while (v > 0) {
        t[k] = 48 + v % 10;
        v = v / 10;
        k += 1;
    }
    while (k > 0) {
        k = k - 1;
        cat_c(t[k] & 255);
    }
    return 0;
}

/* end a line: no line over CAT_LINE_MAX bytes, newline not counted */
long cat_eol(void)
{
    long len;
    len = cat_outn - cat_linestart;
    cat_c(10);
    if (len > CAT_LINE_MAX) cat_fail(3);
    if (len > cat_maxline) cat_maxline = len;
    cat_linestart = cat_outn;
    return 0;
}

/* " | fnv <hi> <lo>" over cat_file[a, b) */
long cat_fnv(long a, long b)
{
    unsigned long h;
    long hi;
    long lo;
    h = kct_fnv64_start();
    h = kct_fnv64_add(h, cat_file + a, b - a);
    hi = h >> 32;
    lo = h & 4294967295;
    cat_s(" | fnv ");
    cat_n(hi);
    cat_c(32);
    cat_n(lo);
    return 0;
}

/* the whole file into cat_file, read only; it must be smaller than CAT_FILE_CAP */
long cat_read(char *path)
{
    struct kct_obj h;
    long fd;
    long r;
    h.base = cat_file;
    h.cap = CAT_FILE_CAP;
    cat_filen = 0;
    fd = sys_open(path, 0, 0);
    if (fd < 0) return cat_fail(1);
    while (1) {
        if (cat_filen >= CAT_FILE_CAP) {
            sys_close(fd);
            return cat_fail(1);
        }
        r = kct_read(fd, &h, cat_filen, CAT_FILE_CAP - cat_filen);
        if (r == -4) continue;
        if (r < 0) {
            sys_close(fd);
            return cat_fail(1);
        }
        if (r == 0) break;
        cat_filen += r;
    }
    sys_close(fd);
    return 0;
}

long cat_len(char *s)
{
    long i;
    i = 0;
    while (s[i] != 0) i += 1;
    return i;
}

/* the newline at or after p, or -1 */
long cat_eolpos(long p)
{
    while (p < cat_filen) {
        if ((cat_file[p] & 255) == 10) return p;
        p += 1;
    }
    return -1;
}

/* cat_file[a, b) begins with s */
long cat_starts(long a, long b, char *s)
{
    long i;
    i = 0;
    while (s[i] != 0) {
        if (a + i >= b) return 0;
        if ((cat_file[a + i] & 255) != (s[i] & 255)) return 0;
        i += 1;
    }
    return 1;
}

/* cat_file[a, b) is exactly s */
long cat_same(long a, long b, char *s)
{
    if (b - a != cat_len(s)) return 0;
    return cat_starts(a, b, s);
}

/* the first place in [a, b) where s begins and fits, or -1 */
long cat_find(long a, long b, char *s)
{
    while (a < b) {
        if (cat_starts(a, b, s)) return a;
        a += 1;
    }
    return -1;
}

/* cat_file[a, b) == cat_file[c, d) */
long cat_eqr(long a, long b, long c, long d)
{
    if (b - a != d - c) return 0;
    while (a < b) {
        if ((cat_file[a] & 255) != (cat_file[c] & 255)) return 0;
        a += 1;
        c += 1;
    }
    return 1;
}

/* decimal digits [a, b) up to 4294967295, or -1 */
long cat_dec(long a, long b)
{
    long v;
    long c;
    if (a >= b) return -1;
    v = 0;
    while (a < b) {
        c = cat_file[a] & 255;
        if (c < 48 || c > 57) return -1;
        v = v * 10 + c - 48;
        if (v > 4294967295) return -1;
        a += 1;
    }
    return v;
}

/* the six receipt words in the menu, in door-table order */
char *cat_rname(long k)
{
    if (k == 0) return "KCT_FDINFO_FP_HI";
    if (k == 1) return "KCT_FDINFO_FP_LO";
    if (k == 2) return "KCT_ARGC_FP_HI";
    if (k == 3) return "KCT_ARGC_FP_LO";
    if (k == 4) return "KCT_ARG_FP_HI";
    return "KCT_ARG_FP_LO";
}

/* one card [cs, ce) and its define [ds, de), the define on line n */
long cat_word(char *path, long n, long cs, long ce, long ds, long de)
{
    long ks;
    long ke;
    long ns;
    long ne;
    long hs;
    long he;
    long ss;
    long se;
    long vs;
    long k;
    long c;
    if (cat_starts(cs, ce, "/* MENU ") == 0) return cat_fail(2);
    if (ce - cs < 11) return cat_fail(2);
    if (cat_same(ce - 3, ce, " */") == 0) return cat_fail(2);
    ks = cs + 8;
    ke = cat_find(ks, ce, " ");
    if (ke <= ks) return cat_fail(2);
    k = ks;
    while (k < ke) {
        c = cat_file[k] & 255;
        if (c < 65 || c > 90) return cat_fail(2);
        k += 1;
    }
    ns = ke + 1;
    ne = cat_find(ns, ce, " | ");
    if (ne <= ns) return cat_fail(2);
    k = ns;
    while (k < ne) {
        if ((cat_file[k] & 255) <= 32) return cat_fail(2);
        k += 1;
    }
    hs = ne + 3;
    he = cat_find(hs, ce, " | ");
    if (he < hs) return cat_fail(2);
    ss = he + 3;
    se = ce - 3;
    if (se < ss) return cat_fail(2);
    if (cat_starts(ds, de, "#define ") == 0) return cat_fail(2);
    k = ds + 8;
    if (de - k < ne - ns) return cat_fail(2);
    if (cat_eqr(k, k + (ne - ns), ns, ne) == 0) return cat_fail(2);
    k = k + (ne - ns);
    vs = k;
    if (k < de) {
        if ((cat_file[k] & 255) != 32) return cat_fail(2);
        vs = k + 1;
        if (vs >= de) return cat_fail(2);
    }
    k = 0;
    while (k < 6) {
        if (cat_same(ns, ne, cat_rname(k))) {
            cat_rcpt[k] = cat_dec(vs, de);
            if (cat_rcpt[k] < 0) return cat_fail(2);
            cat_rhave[k] = 1;
        }
        k += 1;
    }
    cat_s("WORD | ");
    cat_s(path);
    cat_s(" | ");
    cat_n(n);
    cat_s(" | ");
    cat_r(ks, ke);
    cat_s(" | ");
    cat_r(ns, ne);
    cat_s(" | ");
    cat_r(vs, de);
    cat_s(" | ");
    cat_r(hs, he);
    cat_s(" | ");
    cat_r(ss, se);
    cat_fnv(cs, de + 1);
    cat_eol();
    cat_words += 1;
    return 0;
}

/* one menu file: line 1 a NOTE, then card and define in pairs, nothing else */
long cat_menu(char *path)
{
    long ls;
    long le;
    long ce;
    long de;
    long n;
    if (cat_read(path)) return cat_err;
    le = cat_eolpos(0);
    if (le < 0) return cat_fail(2);
    if (cat_starts(0, le, "/* NOTE") == 0) return cat_fail(2);
    n = 1;
    ls = le + 1;
    while (ls < cat_filen) {
        ce = cat_eolpos(ls);
        if (ce < 0) return cat_fail(2);
        de = cat_eolpos(ce + 1);
        if (de < 0) return cat_fail(2);
        n = n + 2;
        if (cat_word(path, n, ls, ce, ce + 1, de)) return cat_err;
        ls = de + 1;
    }
    return 0;
}

/* everything in cat_out to fd: 0 done, 4 a write failed */
long cat_drain(long fd)
{
    struct kct_obj h;
    unsigned long offset;
    long sent;
    h.base = cat_out;
    h.cap = CAT_OUT_CAP;
    offset = 0;
    while (offset < (unsigned long)cat_outn) {
        sent = kct_write(fd, &h, offset, (unsigned long)cat_outn - offset);
        if (sent == -4) continue;
        if (sent <= 0) return 4;
        offset += (unsigned long)sent;
    }
    return 0;
}

/* a receipt mismatch: the catalog so far is dropped - nothing goes to fd 1 -
   and one line on fd 2 names the atom and both pairs */
long cat_mismatch(char *name, long r, long hi, long lo)
{
    cat_outn = 0;
    cat_linestart = 0;
    cat_s("kct_catalog: ATOM ");
    cat_s(name);
    cat_s(" receipt ");
    cat_n(cat_rcpt[r]);
    cat_c(32);
    cat_n(cat_rcpt[r + 1]);
    cat_s(" != fnv ");
    cat_n(hi);
    cat_c(32);
    cat_n(lo);
    cat_s(" - nothing written");
    cat_c(10);
    cat_drain(2);
    cat_outn = 0;
    return cat_fail(2);
}

/* one approved atom: its receipt words from the menu must equal its text's
   own fnv, or nothing is written */
long cat_atom(char *name, char *door, char *path, long r)
{
    unsigned long h;
    long hi;
    long lo;
    if (cat_rhave[r] == 0 || cat_rhave[r + 1] == 0) return cat_fail(2);
    if (cat_read(path)) return cat_err;
    h = kct_fnv64_start();
    h = kct_fnv64_add(h, cat_file, cat_filen);
    hi = h >> 32;
    lo = h & 4294967295;
    if (hi != cat_rcpt[r] || lo != cat_rcpt[r + 1]) return cat_mismatch(name, r, hi, lo);
    cat_s("ATOM | ");
    cat_s(name);
    cat_s(" | door ");
    cat_s(door);
    cat_s(" | receipt ");
    cat_n(cat_rcpt[r]);
    cat_c(32);
    cat_n(cat_rcpt[r + 1]);
    cat_s(" | text ");
    cat_s(path);
    cat_c(32);
    cat_n(cat_filen);
    cat_s(" | fnv ");
    cat_n(hi);
    cat_c(32);
    cat_n(lo);
    cat_eol();
    cat_atoms += 1;
    return 0;
}

/* the library table: lines starting # are notes; every other line is three
   fields, one space between */
long cat_lib(char *path)
{
    long ls;
    long le;
    long a;
    long b;
    if (cat_read(path)) return cat_err;
    ls = 0;
    while (ls < cat_filen) {
        le = cat_eolpos(ls);
        if (le < 0) return cat_fail(2);
        if (cat_starts(ls, le, "#") == 0) {
            a = cat_find(ls, le, " ");
            if (a <= ls) return cat_fail(2);
            b = cat_find(a + 1, le, " ");
            if (b <= a + 1) return cat_fail(2);
            if (b + 1 >= le) return cat_fail(2);
            if (cat_find(b + 1, le, " ") >= 0) return cat_fail(2);
            cat_s("LIB | ");
            cat_r(ls, a);
            cat_s(" | ");
            cat_r(a + 1, b);
            cat_s(" | ");
            cat_r(b + 1, le);
            cat_eol();
            cat_libs += 1;
        }
        ls = le + 1;
    }
    return 0;
}

long main(void)
{
    long k;
    cat_err = 0;
    cat_outn = 0;
    cat_linestart = 0;
    cat_maxline = 0;
    cat_words = 0;
    cat_atoms = 0;
    cat_libs = 0;
    k = 0;
    while (k < 6) {
        cat_rhave[k] = 0;
        k += 1;
    }
    cat_menu("kct/menu/kct_master_definition_sec1.c");
    if (cat_err == 0) cat_menu("kct/menu/kct_master_definition_sec2.c");
    if (cat_err == 0) cat_menu("kct/menu/kct_master_definition_kct.c");
    if (cat_err == 0) cat_atom("kct_fdinfo", "sys_fstat", "kct/menu/kct_approved_fdinfo.m0", 0);
    if (cat_err == 0) cat_atom("kct_argc", "sys_argp", "kct/menu/kct_approved_argc.m0", 2);
    if (cat_err == 0) cat_atom("kct_arg", "sys_argp", "kct/menu/kct_approved_arg.m0", 4);
    if (cat_err == 0) cat_lib("kct/lib/KCT_TABLE.txt");
    if (cat_err == 0) {
        cat_s("TOTAL | words ");
        cat_n(cat_words);
        cat_s(" | atoms ");
        cat_n(cat_atoms);
        cat_s(" | libs ");
        cat_n(cat_libs);
        cat_s(" | max_line ");
        cat_n(cat_maxline);
        cat_eol();
    }
    if (cat_err != 0) return cat_err;
    return cat_drain(1);
}
