/* kct_school_inventory.c - Wave 2 job 07A: the school inventory, lessons 0 to 10 (Duet, 2026-12-03).
 * Read only. It reads the library index and only the files the index names (the frozen runtime has no directory
 * listing), the class list, the missing list, HER_WORDS_1, the voice vault index and the dictionary render 2, and
 * writes ONE report file, never over an existing file.
 * Usage: kct_school_inventory <library dir> <class list> <her words> <vault index> <dictionary render> <out report>
 *   (every path absolute; <library dir>/LIBRARY_INDEX.txt, /MISSING.txt, /items/<a>.xml, /sight/<a>.<kind>,
 *   /sound/<a>.wav are the only library paths opened)
 * Exit 0: report written, no integrity fault. Exit 1: report written, at least one integrity fault (named in the
 * report). Exit 2: refused, nothing written (usage, an input not readable, a capacity, the out file exists).
 * Integrity faults: an index line that is not six fields, an address out of learning order or not on the class list,
 * an item file missing or not the index fingerprint, an own picture or voice file missing, a pointer that is missing,
 * forward or to itself, a voice pointer to an item with no voice of its own, a missing list that disagrees with the
 * index. NOT faults (reported as gaps): a declared missing voice or picture, an absent lesson, an empty layer.
 * A word is an item name of small letters and spaces, at least two long (the rule of kct_herwords.c). Senses of a
 * word: items named by digits three levels under its /forms/.../end in the render (a WordNet sense, end/<pos>/<k>/<j>),
 * or four levels under it inside an item named senses (a Wiktionary sense, end/<kind>/<k>/senses/<j>), not under form_of.
 * Reused: the render line reader of kct/team/tools/kct_herwords.c (scan_render), kct/lib/kct_sha256.c.
 * Zero heap, zero float, no casts, no standard header; the frozen chain only. */

struct kct_obj {
    char *base;
    long cap;
};

long sys_read(long fd, char *buf, long n);
long sys_write(long fd, char *buf, long n);
long sys_open(char *path, long flags, long mode);
long sys_close(long fd);

#include "kct_argc.c"
#include "kct_arg.c"
#include "kct_sha256.c"

#define NI 8192
#define NM 512
#define NB 16384
#define NW 256
#define NL 256

char a_lib[4096];
char a_cls[4096];
char a_hw[4096];
char a_vlt[4096];
char a_ren[4096];
char a_out[4096];
char pth[8192];
char *why;

char idx[1048576];
long idxn;
char cls[262144];
long clsn;
char mis[65536];
long misn;
char hw[131072];
long hwn;
char vlt[131072];
long vltn;
char fb[131072];
char dg[32];
char hx[80];

/* items, in index order */
long ni;
long i_key[NI];
long i_les[NI];
long i_lay[NI];
long i_mem[NI];
long i_aof[NI];
long i_alen[NI];
long i_nof[NI];
long i_nlen[NI];
long i_sio[NI];
long i_sil[NI];
long i_soo[NI];
long i_sol[NI];
long i_sho[NI];
long i_med[NI];     /* own voice media index or -1 */
long i_word[NI];    /* word index or -1 */
long i_miss[NI];    /* listed on MISSING.txt */

/* class list */
long l_def[16];
long ly_def[NL];
long ly_emp[NL];
long ly_nof[NL];
long ly_nln[NL];
long ly_rec[NL];

/* per lesson counts */
long s_rec[16];
long s_first[16];
long s_last[16];
long s_ok[16];
long s_bad[16];
long s_vmis[16];
long s_snone[16];
long s_pmis[16];
long s_gnone[16];
char s_fail[2560];
long s_hasfail[16];
long faults;

/* media */
long nmed;
long m_item[NM];
long m_kind[NM];    /* 1 sound, 2 picture */
char m_sha[16384];
long nbind;
long b_med[NB];
long b_item[NB];
long nrec;
long nrecl;

/* words */
long nw;
long w_of[NW];
long w_ln[NW];
long w_first[NW];
long w_sense[NW];
long w_les[4096];
long nbase;
long b_of[NW];
long b_ln[NW];
char bpool[8192];
long bpn;

/* ---- small helpers ---- */
long slen(char *s)
{
    long n;
    n = 0;
    while (s[n]) n++;
    return n;
}

long seq(char *a, char *b)
{
    while (*a && *a == *b) { a++; b++; }
    return *a == *b;
}

long meq(char *a, long an, char *b, long bn)
{
    long k;
    if (an != bn) return 0;
    k = 0;
    while (k < an) { if (a[k] != b[k]) return 0; k++; }
    return 1;
}

long pre(char *s, long n, char *p)
{
    long k;
    k = 0;
    while (p[k]) { if (k >= n || s[k] != p[k]) return 0; k++; }
    return 1;
}

/* the writer */
char ob[65536];
long ol;
long ofd;
long obad;

long flush(void)
{
    long w;
    long k;
    k = 0;
    while (k < ol) {
        w = sys_write(ofd, ob + k, ol - k);
        if (w <= 0) { obad = 1; ol = 0; return -1; }
        k = k + w;
    }
    ol = 0;
    return 0;
}

long oc(long c)
{
    if (ol >= 65536) flush();
    ob[ol] = c;
    ol++;
    return 0;
}

long os(char *s)
{
    while (*s) { oc(*s); s++; }
    return 0;
}

long on(char *s, long n)
{
    long k;
    k = 0;
    while (k < n) { oc(s[k]); k++; }
    return 0;
}

long onum(long v)
{
    char t[24];
    long n;
    if (v < 0) { oc(45); v = 0 - v; }
    n = 0;
    if (v == 0) { t[0] = 48; n = 1; }
    while (v > 0) { t[n] = 48 + v % 10; v = v / 10; n++; }
    while (n > 0) { n--; oc(t[n]); }
    return 0;
}

long oaddr(long i)
{
    return on(idx + i_aof[i], i_alen[i]);
}

/* standard error */
long eput(char *s)
{
    return sys_write(2, s, slen(s));
}

/* ---- paths and files ---- */
long pl;

long padd(char *s)
{
    while (*s) { if (pl >= 8190) return -1; pth[pl] = *s; pl++; s++; }
    pth[pl] = 0;
    return 0;
}

long paddn(char *s, long n)
{
    long k;
    k = 0;
    while (k < n) { if (pl >= 8190) return -1; pth[pl] = s[k]; pl++; k++; }
    pth[pl] = 0;
    return 0;
}

/* a library path: <lib>/<folder>/<address><ending>; rel is the part after <lib>/ */
long rel;

long lpath(char *folder, long i, char *ending, long eln)
{
    pl = 0;
    padd(a_lib);
    padd("/");
    rel = pl;
    padd(folder);
    padd("/");
    paddn(idx + i_aof[i], i_alen[i]);
    paddn(ending, eln);
    return 0;
}

/* whole file into buf: n, -1 cannot open, -2 larger than cap - 1 */
long slurp(char *path, char *buf, long cap)
{
    long fd;
    long n;
    long r;
    char one[4];
    fd = sys_open(path, 0, 0);
    if (fd < 0) return -1;
    n = 0;
    while (n < cap) {
        r = sys_read(fd, buf + n, cap - n);
        if (r <= 0) break;
        n = n + r;
    }
    if (n >= cap) {
        r = sys_read(fd, one, 1);
        sys_close(fd);
        if (r > 0) return -2;
        return -2;
    }
    sys_close(fd);
    return n;
}

long hexsha(char *d)
{
    long k;
    char *h;
    h = "0123456789abcdef";
    k = 0;
    while (k < 32) {
        hx[k * 2] = h[(d[k] >> 4) & 15];
        hx[k * 2 + 1] = h[d[k] & 15];
        k++;
    }
    hx[64] = 0;
    return 0;
}

/* ---- addresses ---- */
long numpart(char *s, long n, long *pos, long *out)
{
    long v;
    long k;
    long p;
    p = *pos;
    v = 0;
    k = 0;
    while (p < n && s[p] >= 48 && s[p] <= 57) {
        if (k >= 5) return -1;
        v = v * 10 + s[p] - 48;
        p++;
        k++;
    }
    if (k == 0) return -1;
    *pos = p;
    *out = v;
    return 0;
}

/* le.y.m -> key; -1 if not an address */
long akey(char *s, long n, long *le, long *y, long *m)
{
    long p;
    p = 0;
    if (numpart(s, n, &p, le) < 0) return -1;
    if (p >= n || s[p] != 46) return -1;
    p++;
    if (numpart(s, n, &p, y) < 0) return -1;
    if (p >= n || s[p] != 46) return -1;
    p++;
    if (numpart(s, n, &p, m) < 0) return -1;
    if (p != n) return -1;
    return (*le * 100000 + *y) * 100000 + *m;
}

/* item index with this key, or -1 */
long findkey(long k)
{
    long lo;
    long hi;
    long mid;
    lo = 0;
    hi = ni - 1;
    while (lo <= hi) {
        mid = (lo + hi) / 2;
        if (i_key[mid] == k) return mid;
        if (i_key[mid] < k) lo = mid + 1;
        else hi = mid - 1;
    }
    return -1;
}

/* ---- faults and first failing paths ---- */
long setfail(long le, char *path, char *reason, long isfault)
{
    long k;
    long b;
    char *t;
    if (isfault) faults++;
    if (le < 0 || le > 15) return 0;
    if (s_hasfail[le]) return 0;
    s_hasfail[le] = 1;
    b = le * 160;
    k = 0;
    t = path;
    while (*t && k < 100) { s_fail[b + k] = *t; k++; t++; }
    if (k < 157) { s_fail[b + k] = 32; k++; }
    if (k < 157) { s_fail[b + k] = 40; k++; }
    t = reason;
    while (*t && k < 157) { s_fail[b + k] = *t; k++; t++; }
    if (k < 159) { s_fail[b + k] = 41; k++; }
    s_fail[b + k] = 0;
    return 0;
}

/* ---- the class list ---- */
long load_class(void)
{
    long p;
    long e;
    long le;
    long y;
    long q;
    long s;
    long curle;
    clsn = slurp(a_cls, cls, 262144);
    if (clsn < 0) { why = "cannot read the class list"; return -1; }
    curle = -1;
    p = 0;
    while (p < clsn) {
        e = p;
        while (e < clsn && cls[e] != 10) e++;
        if (pre(cls + p, e - p, "LESSON ")) {
            q = p + 7;
            if (numpart(cls, e, &q, &le) < 0 || le > 15) { why = "a LESSON line the reader does not take"; return -1; }
            l_def[le] = 1;
            curle = le;
        } else if (pre(cls + p, e - p, "  LAYER ") && curle >= 0) {
            q = p + 8;
            if (numpart(cls, e, &q, &y) < 0 || y > 15) { why = "a LAYER line the reader does not take"; return -1; }
            while (q < e && cls[q] == 32) q++;
            s = q;
            if (q < e && cls[q] == 34) {
                q++;
                s = q;
                while (q < e && cls[q] != 34) q++;
                ly_nof[curle * 16 + y] = s;
                ly_nln[curle * 16 + y] = q - s;
                q++;
            } else {
                while (q < e && cls[q] != 32) q++;
                ly_nof[curle * 16 + y] = s;
                ly_nln[curle * 16 + y] = q - s;
            }
            while (q < e && cls[q] == 32) q++;
            ly_def[curle * 16 + y] = 1;
            if (pre(cls + q, e - q, "TO FILL")) ly_emp[curle * 16 + y] = 1;
        }
        p = e + 1;
    }
    return 0;
}

/* ---- the index ---- */
long fieldend(long p, long e)
{
    while (p + 2 < e) {
        if (idx[p] == 32 && idx[p + 1] == 124 && idx[p + 2] == 32) return p;
        p++;
    }
    return e;
}

long load_index(void)
{
    long p;
    long e;
    long f;
    long st[6];
    long en[6];
    long k;
    long le;
    long y;
    long m;
    long key;
    pl = 0;
    padd(a_lib);
    padd("/LIBRARY_INDEX.txt");
    idxn = slurp(pth, idx, 1048576);
    if (idxn < 0) { why = "cannot read the library index (or over 1,048,575 bytes)"; return -1; }
    if (idxn > 0 && idx[idxn - 1] != 10) { why = "the library index does not end with a line feed"; return -1; }
    ni = 0;
    p = 0;
    while (p < idxn) {
        e = p;
        while (e < idxn && idx[e] != 10) e++;
        if (ni >= NI) { why = "more than 8,192 index lines"; return -1; }
        f = 0;
        k = p;
        while (f < 6) {
            st[f] = k;
            en[f] = fieldend(k, e);
            f++;
            if (en[f - 1] >= e) break;
            k = en[f - 1] + 3;
        }
        if (f != 6 || en[5] != e) {
            why = "an index line is not six fields";
            return -1;
        }
        key = akey(idx + st[0], en[0] - st[0], &le, &y, &m);
        if (key < 0 || le > 15 || y > 15) { why = "an index line's address is not lesson.layer.member"; return -1; }
        if (ni > 0 && key <= i_key[ni - 1]) {
            setfail(le, "LIBRARY_INDEX.txt", "address out of learning order", 1);
        }
        i_key[ni] = key; i_les[ni] = le; i_lay[ni] = y; i_mem[ni] = m;
        i_aof[ni] = st[0]; i_alen[ni] = en[0] - st[0];
        i_nof[ni] = st[2]; i_nlen[ni] = en[2] - st[2];
        i_sio[ni] = st[3]; i_sil[ni] = en[3] - st[3];
        i_soo[ni] = st[4]; i_sol[ni] = en[4] - st[4];
        i_sho[ni] = st[5];
        if (en[5] - st[5] != 64) { why = "an index fingerprint is not 64 characters"; return -1; }
        i_med[ni] = -1; i_word[ni] = -1; i_miss[ni] = 0;
        ni++;
        p = e + 1;
    }
    return 0;
}

/* ---- media and bindings ---- */
long addmed(long i, long kind)
{
    long k;
    if (nmed >= NM) { why = "more than 512 pictures and voices"; return -1; }
    m_item[nmed] = i;
    m_kind[nmed] = kind;
    k = 0;
    while (k < 32) { m_sha[nmed * 32 + k] = dg[k]; k++; }
    nmed++;
    return nmed - 1;
}

long addbind(long med, long i)
{
    if (nbind >= NB) { why = "more than 16,384 bindings"; return -1; }
    b_med[nbind] = med;
    b_item[nbind] = i;
    nbind++;
    return 0;
}

/* a pointer @t (t points at the bytes after @) from item i; ln its length. 0 ok, 1 fault */
char rsn[64];

long chklink(long i, char *t, long ln, char *relpath)
{
    long le;
    long y;
    long m;
    long k;
    long j;
    k = akey(t, ln, &le, &y, &m);
    j = -1;
    if (k >= 0) j = findkey(k);
    if (j < 0) {
        s_bad[i_les[i]]++;
        setfail(i_les[i], relpath, "pointer to a missing record", 1);
        return 1;
    }
    if (j == i) {
        s_bad[i_les[i]]++;
        setfail(i_les[i], relpath, "pointer to itself", 1);
        return 1;
    }
    if (k > i_key[i]) {
        s_bad[i_les[i]]++;
        setfail(i_les[i], relpath, "forward pointer", 1);
        return 1;
    }
    s_ok[i_les[i]]++;
    return 0;
}

/* scan a recipe file for @ tokens */
long scan_recipe(long i, long n)
{
    long p;
    long s;
    p = 0;
    while (p < n) {
        if (fb[p] == 64 && (p == 0 || fb[p - 1] == 32 || fb[p - 1] == 10)) {
            s = p + 1;
            p = s;
            while (p < n && fb[p] != 32 && fb[p] != 10) p++;
            nrecl++;
            chklink(i, fb + s, p - s, pth + rel);
        } else p++;
    }
    return 0;
}

long isrecipe(char *s, long n)
{
    if (meq(s, n, "color", 5)) return 1;
    if (meq(s, n, "card", 4)) return 1;
    if (meq(s, n, "word", 4)) return 1;
    if (meq(s, n, "level", 5)) return 1;
    if (meq(s, n, "dot", 3)) return 1;
    if (meq(s, n, "shape", 5)) return 1;
    return 0;
}

long is_word(char *s, long n)
{
    long k;
    if (n < 2) return 0;
    k = 0;
    while (k < n) {
        if (!((s[k] >= 97 && s[k] <= 122) || s[k] == 32)) return 0;
        k++;
    }
    return 1;
}

long walk_items(void)
{
    long i;
    long le;
    long n;
    long k;
    char *sv;
    long sn;
    long med;
    long ta;
    long tb;
    long tc;
    i = 0;
    while (i < ni) {
        le = i_les[i];
        s_rec[le]++;
        if (s_rec[le] == 1) s_first[le] = i;
        s_last[le] = i;
        if (!ly_def[le * 16 + i_lay[i]]) setfail(le, "LIBRARY_INDEX.txt", "address not on the class list", 1);
        else ly_rec[le * 16 + i_lay[i]]++;
        /* the item file and its fingerprint */
        lpath("items", i, ".xml", 4);
        n = slurp(pth, fb, 131072);
        if (n < 0) setfail(le, pth + rel, "item file missing", 1);
        else {
            kct_sha256(fb, n, dg);
            hexsha(dg);
            if (!meq(hx, 64, idx + i_sho[i], 64)) setfail(le, pth + rel, "fingerprint differs from the index", 1);
        }
        /* sight */
        sv = idx + i_sio[i];
        sn = i_sil[i];
        if (pre(sv, sn, "sight ")) { sv = sv + 6; sn = sn - 6; }
        if (meq(sv, sn, "none", 4)) s_gnone[le]++;
        else if (meq(sv, sn, "missing", 7)) {
            s_pmis[le]++;
            lpath("sight", i, ".ppm", 4);
            setfail(le, pth + rel, "declared missing picture", 0);
        } else if (meq(sv, sn, "yes", 3)) {
            lpath("sight", i, ".ppm", 4);
            n = slurp(pth, fb, 131072);
            if (n < 0) setfail(le, pth + rel, "picture file missing", 1);
            else {
                kct_sha256(fb, n, dg);
                med = addmed(i, 2);
                if (med < 0) return -1;
                if (addbind(med, i) < 0) return -1;
            }
        } else if (sn > 1 && sv[0] == 64) {
            lpath("items", i, ".xml", 4);
            chklink(i, sv + 1, sn - 1, pth + rel);
        } else if (isrecipe(sv, sn)) {
            lpath("sight", i, ".", 1);
            paddn(sv, sn);
            n = slurp(pth, fb, 131072);
            if (n < 0) setfail(le, pth + rel, "picture recipe missing", 1);
            else { nrec++; scan_recipe(i, n); }
        } else setfail(le, "LIBRARY_INDEX.txt", "unknown sight field", 1);
        /* sound */
        sv = idx + i_soo[i];
        sn = i_sol[i];
        if (pre(sv, sn, "sound ")) { sv = sv + 6; sn = sn - 6; }
        if (meq(sv, sn, "none", 4)) s_snone[le]++;
        else if (meq(sv, sn, "missing", 7)) {
            s_vmis[le]++;
            lpath("sound", i, ".wav", 4);
            setfail(le, pth + rel, "declared missing voice", 0);
        } else if (meq(sv, sn, "yes", 3)) {
            lpath("sound", i, ".wav", 4);
            n = slurp(pth, fb, 131072);
            if (n < 0) setfail(le, pth + rel, "voice file missing", 1);
            else {
                kct_sha256(fb, n, dg);
                med = addmed(i, 1);
                if (med < 0) return -1;
                i_med[i] = med;
                if (addbind(med, i) < 0) return -1;
            }
        } else if (sn > 1 && sv[0] == 64) {
            lpath("items", i, ".xml", 4);
            if (chklink(i, sv + 1, sn - 1, pth + rel) == 0) {
                k = findkey(akey(sv + 1, sn - 1, &ta, &tb, &tc));
                if (k < 0 || i_med[k] < 0) setfail(le, pth + rel, "voice pointer to an item with no voice of its own", 1);
                else if (addbind(i_med[k], i) < 0) return -1;
            }
        } else setfail(le, "LIBRARY_INDEX.txt", "unknown sound field", 1);
        /* words */
        if (is_word(idx + i_nof[i], i_nlen[i])) {
            k = 0;
            while (k < nw && !meq(idx + w_of[k], w_ln[k], idx + i_nof[i], i_nlen[i])) k++;
            if (k == nw) {
                if (nw >= NW) { why = "more than 256 words"; return -1; }
                w_of[nw] = i_nof[i]; w_ln[nw] = i_nlen[i]; w_first[nw] = le; w_sense[nw] = 0;
                nw++;
            }
            i_word[i] = k;
            w_les[k * 16 + le]++;
        }
        i++;
    }
    return 0;
}

/* ---- the missing list ---- */
long load_missing(void)
{
    long p;
    long e;
    long s;
    long le;
    long y;
    long m;
    long k;
    long j;
    long nl;
    pl = 0;
    padd(a_lib);
    padd("/MISSING.txt");
    misn = slurp(pth, mis, 65536);
    if (misn < 0) { why = "cannot read the missing list"; return -1; }
    nl = 0;
    p = 0;
    while (p < misn) {
        e = p;
        while (e < misn && mis[e] != 10) e++;
        s = p;
        while (s < e && mis[s] != 32) s++;
        k = akey(mis + p, s - p, &le, &y, &m);
        j = -1;
        if (k >= 0) j = findkey(k);
        if (j < 0 || !pre(mis + s, e - s, " sound ")) setfail(0, "MISSING.txt", "a line names no index record", 1);
        else if (!meq(idx + i_soo[j], i_sol[j], "sound missing", 13)) setfail(i_les[j], "MISSING.txt", "listed but the index has a voice", 1);
        else i_miss[j] = p + 1;
        nl++;
        p = e + 1;
    }
    j = 0;
    while (j < ni) {
        if (meq(idx + i_soo[j], i_sol[j], "sound missing", 13) && i_miss[j] == 0) setfail(i_les[j], "MISSING.txt", "a declared missing voice not on the list", 1);
        j++;
    }
    return 0;
}

/* ---- HER_WORDS_1: the in_order list ---- */
long load_baseline(void)
{
    long p;
    long e;
    long q;
    long on_list;
    hwn = slurp(a_hw, hw, 131072);
    if (hwn < 0) { why = "cannot read the her-words list"; return -1; }
    on_list = 0;
    nbase = 0;
    bpn = 0;
    p = 0;
    while (p < hwn) {
        e = p;
        while (e < hwn && hw[e] != 10) e++;
        if (pre(hw + p, e - p, "  <item name=\"in_order\">")) on_list = 1;
        else if (on_list && pre(hw + p, e - p, "  </item>")) on_list = 0;
        else if (on_list) {
            q = p;
            while (q + 7 < e && !pre(hw + q, e - q, "\"/words")) q++;
            if (q + 7 < e) {
                q = q + 7;
                if (nbase >= NW) { why = "more than 256 baseline words"; return -1; }
                b_of[nbase] = bpn;
                while (q + 4 < e && hw[q] == 47 && !pre(hw + q, e - q, "/end\"")) {
                    if (bpn >= 8190) { why = "the baseline words are too long"; return -1; }
                    bpool[bpn] = hw[q + 1];
                    bpn++;
                    q = q + 2;
                }
                b_ln[nbase] = bpn - b_of[nbase];
                nbase++;
            }
        }
        p = e + 1;
    }
    return 0;
}

/* ---- the vault index: a stem's stored path, or 0 ---- */
long vfind(char *s, long n, long *vo, long *vl)
{
    long p;
    long e;
    long q;
    long r;
    p = 0;
    while (p < vltn) {
        e = p;
        while (e < vltn && vlt[e] != 10) e++;
        if (e - p > n + 3 && meq(vlt + p, n, s, n) && vlt[p + n] == 32 && vlt[p + n + 1] == 124) {
            q = p + n + 3;
            r = q;
            while (r < e && vlt[r] != 32) r++;
            *vo = q;
            *vl = r - q;
            return 1;
        }
        p = e + 1;
    }
    return 0;
}

/* ---- the render: senses of each word (line reader from kct_herwords.c scan_render) ---- */
char rb[65536];
long rpos;
long rlen;
long rfd;
long reof;
char nm[64];
char sp[4096];
long plen[512];
long pform[512];
long psen[512];
long depth;

long rgetc(void)
{
    if (rpos >= rlen) {
        if (reof) return -1;
        rlen = sys_read(rfd, rb, 65536);
        rpos = 0;
        if (rlen <= 0) { reof = 1; rlen = 0; return -1; }
    }
    rpos++;
    return rb[rpos - 1] & 255;
}

long alldig(char *s, long n)
{
    long k;
    if (n == 0) return 0;
    k = 0;
    while (k < n) { if (s[k] < 48 || s[k] > 57) return 0; k++; }
    return 1;
}

long scan_render(void)
{
    long c;
    long n;
    long self;
    long last;
    long prev;
    long d;
    long w;
    long k;
    long base;
    long act;
    long endd;
    rfd = sys_open(a_ren, 0, 0);
    if (rfd < 0) { why = "cannot open the dictionary render"; return -1; }
    rpos = 0; rlen = 0; reof = 0; depth = 0;
    act = -1;
    endd = 0;
    while (1) {
        c = rgetc();
        if (c < 0) break;
        if (c != 60) { while (c >= 0 && c != 10) c = rgetc(); continue; }
        c = rgetc();
        if (c == 47) {
            while (c >= 0 && c != 10) c = rgetc();
            if (depth <= 0) { why = "the render closes an item with nothing open"; sys_close(rfd); return -1; }
            depth--;
            if (act >= 0 && depth < endd) act = -1;
            continue;
        }
        if (c != 105) { while (c >= 0 && c != 10) c = rgetc(); continue; }
        while (c >= 0 && c != 34 && c != 10) c = rgetc();
        if (c != 34) { why = "a render item line without a name"; sys_close(rfd); return -1; }
        n = 0;
        c = rgetc();
        while (c >= 0 && c != 34) { if (n < 63) { nm[n] = c; n++; } c = rgetc(); }
        nm[n] = 0;
        last = 0; prev = 0;
        c = rgetc();
        while (c >= 0 && c != 10) { prev = last; last = c; c = rgetc(); }
        self = (prev == 47 && last == 62);
        d = depth + 1;
        if (d >= 512) { why = "the render nests deeper than 511"; sys_close(rfd); return -1; }
        pform[d] = 0;
        psen[d] = seq(nm, "senses");
        if (d == 1) plen[1] = -1;
        else if (d == 2) { if (seq(nm, "forms")) plen[2] = 0; else plen[2] = -1; }
        else if (act >= 0) {
            plen[d] = -1;
            if (d == endd + 1 && seq(nm, "form_of")) pform[d] = 1;
            else if (d > endd + 1) pform[d] = pform[d - 1];
            if (!pform[d] && alldig(nm, n) && (d == endd + 3 || (d == endd + 4 && psen[d - 1]))) w_sense[act]++;
        } else if (plen[d - 1] < 0) plen[d] = -1;
        else if (seq(nm, "end")) {
            plen[d] = -1;
            if (!self) {
                w = 0;
                while (w < nw) {
                    if (meq(idx + w_of[w], w_ln[w], sp, plen[d - 1])) { act = w; endd = d; }
                    w++;
                }
            }
        } else {
            base = plen[d - 1];
            if (base + n >= 4000) plen[d] = -1;
            else {
                k = 0;
                while (k < n) { sp[base + k] = nm[k]; k++; }
                plen[d] = base + n;
            }
        }
        if (!self) depth++;
    }
    sys_close(rfd);
    if (depth != 0) { why = "the render's items do not close"; return -1; }
    return 0;
}

/* ---- the report ---- */
long write_report(void)
{
    long le;
    long y;
    long i;
    long k;
    long j;
    long c;
    long nwl;
    long nnew;
    long amb;
    long same;
    long diff;
    long shared;
    long dsp;
    long nsnd;
    long npic;
    long first;
    long t;
    long vo;
    long vl;
    long nabs;
    long nemp;
    long nvm;
    os("SCHOOL INVENTORY 07A | kct_school_inventory | lessons 0-10\n");
    le = 0;
    while (le <= 10) {
        nwl = 0; nnew = 0; amb = 0;
        k = 0;
        while (k < nw) {
            if (w_les[k * 16 + le] > 0) { nwl++; if (w_sense[k] > 1) amb++; }
            if (w_first[k] == le) nnew++;
            k++;
        }
        y = 0;
        c = 0;
        nemp = 0;
        while (y < 16) {
            if (ly_def[le * 16 + y]) { c++; if (ly_emp[le * 16 + y] || ly_rec[le * 16 + y] == 0) nemp++; }
            y++;
        }
        os("LESSON "); onum(le); os(" | ");
        if (l_def[le]) os("DEFINED"); else os("ABSENT");
        os(" | layers "); onum(c);
        os(" | empty_layers "); onum(nemp);
        os(" | records "); onum(s_rec[le]);
        os(" | first "); if (s_rec[le]) oaddr(s_first[le]); else os("none");
        os(" | last "); if (s_rec[le]) oaddr(s_last[le]); else os("none");
        os(" | words "); onum(nwl);
        os(" | new_words "); onum(nnew);
        os(" | links_ok "); onum(s_ok[le]);
        os(" | links_bad "); onum(s_bad[le]);
        os(" | voices_missing "); onum(s_vmis[le]);
        os(" | sound_none "); onum(s_snone[le]);
        os(" | pictures_missing "); onum(s_pmis[le]);
        os(" | sight_none "); onum(s_gnone[le]);
        os(" | ambiguous "); onum(amb);
        os(" | first_fail ");
        if (!l_def[le] && !s_hasfail[le]) { os("class list (no LESSON "); onum(le); os(")"); }
        else if (s_hasfail[le]) os(s_fail + le * 160);
        else os("none");
        os("\n");
        y = 0;
        while (y < 16) {
            if (ly_def[le * 16 + y]) {
                os("LAYER "); onum(le); os("."); onum(y); os(" | ");
                on(cls + ly_nof[le * 16 + y], ly_nln[le * 16 + y]);
                os(" | records "); onum(ly_rec[le * 16 + y]);
                if (ly_emp[le * 16 + y]) os(" | empty (TO FILL)");
                else if (ly_rec[le * 16 + y] == 0) os(" | empty (no records)");
                os("\n");
            }
            y++;
        }
        le++;
    }
    /* words against the baseline */
    same = (nw == nbase);
    diff = 0;
    k = 0;
    while (k < nw && k < nbase) {
        if (!meq(idx + w_of[k], w_ln[k], bpool + b_of[k], b_ln[k])) { same = 0; if (diff == 0) diff = k + 1; }
        k++;
    }
    os("WORDS "); onum(nw); os(" | baseline HER_WORDS_1 "); onum(nbase); os(" | same_order ");
    if (same) os("yes"); else { os("no (first difference at "); onum(diff); os(")"); }
    os("\n");
    k = 0;
    while (k < nw) {
        os("WORD "); onum(k + 1); os(" | "); on(idx + w_of[k], w_ln[k]);
        os(" | senses "); onum(w_sense[k]); os(" | taught");
        i = 0;
        while (i < ni) { if (i_word[i] == k) { os(" "); oaddr(i); } i++; }
        os("\n");
        k++;
    }
    /* media */
    nsnd = 0; npic = 0; shared = 0; dsp = 0;
    j = 0;
    while (j < nmed) {
        if (m_kind[j] == 1) nsnd++; else npic++;
        c = 0; t = 0; first = -1;
        k = 0;
        while (k < nbind) {
            if (b_med[k] == j) {
                c++;
                if (first < 0) first = b_item[k];
                else if (!meq(idx + i_nof[first], i_nlen[first], idx + i_nof[b_item[k]], i_nlen[b_item[k]])) t = 1;
            }
            k++;
        }
        if (m_kind[j] == 1 && c > 1) shared++;
        if (m_kind[j] == 1 && t) dsp++;
        j++;
    }
    os("MEDIA | sound "); onum(nsnd); os(" | pictures "); onum(npic); os(" | bindings "); onum(nbind);
    os(" | shared_sound "); onum(shared); os(" | shared_sound_different_spelling "); onum(dsp);
    os(" | recipes "); onum(nrec); os(" | recipe_links "); onum(nrecl); os("\n");
    j = 0;
    while (j < nmed) {
        if (m_kind[j] == 1) os("SOUND "); else os("PICTURE ");
        hexsha(m_sha + j * 32);
        os(hx);
        if (m_kind[j] == 1) os(" | sound/"); else os(" | sight/");
        oaddr(m_item[j]);
        if (m_kind[j] == 1) os(".wav"); else os(".ppm");
        c = 0; t = 0; first = -1;
        k = 0;
        while (k < nbind) {
            if (b_med[k] == j) {
                c++;
                if (first < 0) first = b_item[k];
                else if (!meq(idx + i_nof[first], i_nlen[first], idx + i_nof[b_item[k]], i_nlen[b_item[k]])) t = 1;
            }
            k++;
        }
        os(" | bindings "); onum(c); os(" |");
        k = 0;
        c = 0;
        while (k < nbind) {
            if (b_med[k] == j) {
                if (c) os(","); os(" ");
                oaddr(b_item[k]); os("="); on(idx + i_nof[b_item[k]], i_nlen[b_item[k]]);
                c++;
            }
            k++;
        }
        if (t) os(" | different spelling");
        os("\n");
        j++;
    }
    /* the recording list: the missing list's order, one line per spoken title */
    c = 0;
    i = 0;
    while (i < ni) {
        if (i_miss[i]) {
            k = 0;
            while (k < i && !(i_miss[k] && meq(idx + i_nof[k], i_nlen[k], idx + i_nof[i], i_nlen[i]))) k++;
            if (k == i) c++;
        }
        i++;
    }
    os("RECORDING LIST "); onum(c); os(" | from MISSING.txt, one line per spoken title, learning order\n");
    t = 0;
    i = 0;
    while (i < ni) {
        if (i_miss[i]) {
            k = 0;
            while (k < i && !(i_miss[k] && meq(idx + i_nof[k], i_nlen[k], idx + i_nof[i], i_nlen[i]))) k++;
            if (k == i) {
                t++;
                os("RECORD "); onum(t); os(" | \""); on(idx + i_nof[i], i_nlen[i]); os("\" | file ");
                /* the file named on the missing list: after "<address> sound " */
                y = i_miss[i] - 1;
                while (y < misn && mis[y] != 32) y++;
                y = y + 7;
                j = y;
                while (j < misn && mis[j] != 10) j++;
                on(mis + y, j - y);
                os(" | needed by");
                k = i;
                while (k < ni) {
                    if (i_miss[k] && meq(idx + i_nof[k], i_nlen[k], idx + i_nof[i], i_nlen[i])) { os(" "); oaddr(k); }
                    k++;
                }
                os(" | vault ");
                if (j - y > 4 && vfind(mis + y, j - y - 4, &vo, &vl)) on(vlt + vo, vl); else os("none");
                if (is_word(idx + i_nof[i], i_nlen[i])) os(" | title sure\n");
                else os(" | title UNCERTAIN (the item name is not a word)\n");
            }
        }
        i++;
    }
    os("FAULTS "); onum(faults); os("\n");
    nabs = 0; nemp = 0; nvm = 0;
    le = 0;
    while (le <= 10) {
        if (!l_def[le] || s_rec[le] == 0) nabs++;
        nvm = nvm + s_vmis[le];
        le++;
    }
    os("RANGE 0-10 ");
    if (nabs == 0 && faults == 0 && nvm == 0) os("CLAIMED");
    else os("NOT CLAIMED");
    os(" | lessons without records");
    le = 0;
    while (le <= 10) { if (!l_def[le] || s_rec[le] == 0) { os(" "); onum(le); } le++; }
    if (nabs == 0) os(" none");
    os(" | empty layers");
    le = 0;
    while (le <= 10) {
        y = 0;
        while (y < 16) {
            if (ly_def[le * 16 + y] && (ly_emp[le * 16 + y] || ly_rec[le * 16 + y] == 0)) { os(" "); onum(le); os("."); onum(y); nemp++; }
            y++;
        }
        le++;
    }
    if (nemp == 0) os(" none");
    os(" | voices missing "); onum(nvm); os("\n");
    return 0;
}

long getarg(long i, char *buf)
{
    struct kct_obj o;
    o.base = buf;
    o.cap = 4096;
    if (kct_arg(i, &o) <= 0) return -1;
    if (buf[0] != 47) return -1;
    return 0;
}

long refuse(char *r)
{
    eput("kct_school_inventory: refused: ");
    eput(r);
    eput("\n");
    return 2;
}

int main(void)
{
    long k;
    long le;
    long ok;
    long bad;
    if (kct_argc() != 7) return refuse("usage: <library dir> <class list> <her words> <vault index> <render> <out report>, all absolute");
    if (getarg(1, a_lib) < 0 || getarg(2, a_cls) < 0 || getarg(3, a_hw) < 0 || getarg(4, a_vlt) < 0 || getarg(5, a_ren) < 0 || getarg(6, a_out) < 0) return refuse("every path must be absolute and under 4,096 bytes");
    k = sys_open(a_out, 0, 0);
    if (k >= 0) { sys_close(k); return refuse("the out report exists; nothing is written over"); }
    if (load_class() < 0) return refuse(why);
    if (load_index() < 0) return refuse(why);
    if (walk_items() < 0) return refuse(why);
    if (load_missing() < 0) return refuse(why);
    if (load_baseline() < 0) return refuse(why);
    vltn = slurp(a_vlt, vlt, 131072);
    if (vltn < 0) return refuse("cannot read the vault index");
    if (scan_render() < 0) return refuse(why);
    ofd = sys_open(a_out, 193, 420);
    if (ofd < 0) return refuse("cannot make the out report");
    ol = 0;
    obad = 0;
    write_report();
    flush();
    sys_close(ofd);
    if (obad) return refuse("the out report could not be written whole");
    ok = 0; bad = 0; le = 0;
    k = 0;
    while (le <= 10) { ok = ok + s_ok[le]; bad = bad + s_bad[le]; if (l_def[le]) k++; le++; }
    ol = 0;
    os("records "); onum(ni); os(" | lessons defined "); onum(k); os(" | links_ok "); onum(ok);
    os(" | links_bad "); onum(bad); os(" | faults "); onum(faults); os("\n");
    ofd = 1;
    flush();
    if (faults) return 1;
    return 0;
}
