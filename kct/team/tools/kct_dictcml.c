/* kct_dictcml.c - renders the big dictionary as ONE one-shape CML file (Claude, 2026-12-01; plan:
 * kct/school/POCKET_DICTIONARY_PLAN_1.txt ADDENDUM 3, logs 988-993).
 * Usage: kct_dictcml <absolute unpacked WordNet LMF xml> <absolute out file>
 *   The input is kct_gunzip's copy of kct/branch_utf8/dictionary/english-wordnet-2025.xml.gz.
 * Every element and attribute of the source has a fate: kept in the tree, or (two only) named here as not stored:
 *   Synset members  - the list of entries holding the meaning; every one of those entries already has a sense that
 *                     points at the meaning, so it is derivable (the eyes check proves it);
 *   LexicalResource xmlns:dc - XML plumbing (a namespace declaration).
 * An element or attribute not listed here is refused (exit 1): nothing is dropped silently.
 * THE SHAPE: every thing is <item name=...> with a value= or a ref= (a path from the root) and children; one item a line.
 *   /source/...                       the source's own label, version, license, url (the Lexicon element)
 *   /frames/<id>                      the 39 verb frames, value = the frame ("Somebody ----s something")
 *   /forms/<key>/.../<key>/end        a written word: its spelling is its path (one key a level, case kept)
 *     end/<pos>/<k>                   the k-th entry of that part of speech (n v a s r), in the source's order
 *       <k>/cite                      the source's entry number (a citation only, never how it is found)
 *       <k>/pronunciation/<j>         as received; accent as a child when the source names one
 *       <k>/<j>                       its j-th sense: cite, adjposition, frame/<i> refs, meaning, links by kind
 *         <j>/meaning                 held by the first sense in the file that names it; every other sense of that
 *                                     meaning is a ref to it. Holds: cite, pos, lexfile, ili, source, definition/<i>,
 *                                     ili_definition, example/<i> (with source), and its links by kind (refs).
 *     end/form_of/<i>                 an inflected spelling (redder) points at its entry
 *   In a ref, a path segment "/" is written %2F and "%" is written %25.
 * Prints counts to standard output. exit 0 ok / 1 refused (with the reason on standard error) / 2 usage.
 * Never writes over an existing file. Zero heap, zero float, no standard header, our frozen chain. */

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

#define BLK 1048576
#define NBLK 32
#define NODES 1000000
#define ENTS 140000
#define PRONS 50000
#define SENS 200000
#define SRELS 130000
#define SYNS 110000
#define DEFS 110000
#define EXS 52000
#define YRELS 240000
#define FORMS 6000
#define SHASH 524288
#define YHASH 262144

char in_path[4096];
char out_path[4096];
char *why;

/* ---------------- the pool: 32 blocks of 1 MB, every string stored once ---------------- */
char p00[1048576]; char p01[1048576]; char p02[1048576]; char p03[1048576];
char p04[1048576]; char p05[1048576]; char p06[1048576]; char p07[1048576];
char p08[1048576]; char p09[1048576]; char p10[1048576]; char p11[1048576];
char p12[1048576]; char p13[1048576]; char p14[1048576]; char p15[1048576];
char p16[1048576]; char p17[1048576]; char p18[1048576]; char p19[1048576];
char p20[1048576]; char p21[1048576]; char p22[1048576]; char p23[1048576];
char p24[1048576]; char p25[1048576]; char p26[1048576]; char p27[1048576];
char p28[1048576]; char p29[1048576]; char p30[1048576]; char p31[1048576];
long pblk;
long poff;

char *pbase(long b)
{
    if (b < 16) {
        if (b < 8) {
            if (b == 0) return p00; if (b == 1) return p01; if (b == 2) return p02; if (b == 3) return p03;
            if (b == 4) return p04; if (b == 5) return p05; if (b == 6) return p06; return p07;
        }
        if (b == 8) return p08; if (b == 9) return p09; if (b == 10) return p10; if (b == 11) return p11;
        if (b == 12) return p12; if (b == 13) return p13; if (b == 14) return p14; return p15;
    }
    if (b < 24) {
        if (b == 16) return p16; if (b == 17) return p17; if (b == 18) return p18; if (b == 19) return p19;
        if (b == 20) return p20; if (b == 21) return p21; if (b == 22) return p22; return p23;
    }
    if (b == 24) return p24; if (b == 25) return p25; if (b == 26) return p26; if (b == 27) return p27;
    if (b == 28) return p28; if (b == 29) return p29; if (b == 30) return p30; return p31;
}

long pput(char *s, long n)
{
    char *d;
    long i;
    long at;
    if (n + 1 > BLK) { why = "a string longer than 1 MB"; return -1; }
    if (poff + n + 1 > BLK) { pblk++; poff = 0; }
    if (pblk >= NBLK) { why = "the string pool is full"; return -1; }
    d = pbase(pblk);
    i = 0;
    while (i < n) { d[poff + i] = s[i]; i++; }
    d[poff + n] = 0;
    at = pblk * BLK + poff;
    poff = poff + n + 1;
    return at;
}

char *pstr(long off)
{
    return pbase(off / BLK) + (off % BLK);
}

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

long hstr(char *s)
{
    long h;
    h = 5381;
    while (*s) { h = h * 33 + (*s & 255); s++; }
    return h;
}

/* ---------------- the word tree (keys are Unicode code points; the root is node 0) ---------------- */
long tch[1000000];
long tpar[1000000];
long tfirst[1000000];
long tnext[1000000];
long tent_first[1000000];
long tent_last[1000000];
long tfo_first[1000000];
long tfo_last[1000000];
long nnodes;

long new_node(long c, long parent)
{
    long n;
    if (nnodes >= NODES) { why = "too many letter nodes"; return -1; }
    n = nnodes;
    nnodes++;
    tch[n] = c; tpar[n] = parent; tfirst[n] = -1; tnext[n] = -1;
    tent_first[n] = -1; tent_last[n] = -1; tfo_first[n] = -1; tfo_last[n] = -1;
    return n;
}

/* the next code point of s at *i (UTF-8); i is held in a global to avoid pointers to long */
long u8i;
long u8next(char *s)
{
    long c;
    long n;
    long k;
    c = s[u8i] & 255;
    if (c < 128) { u8i++; return c; }
    n = 0;
    if (c >= 192 && c < 224) { n = 1; c = c & 31; }
    else if (c >= 224 && c < 240) { n = 2; c = c & 15; }
    else if (c >= 240 && c < 248) { n = 3; c = c & 7; }
    else { why = "a broken UTF-8 byte in a word"; return -1; }
    u8i++;
    k = 0;
    while (k < n) {
        if ((s[u8i] & 192) != 128) { why = "a broken UTF-8 sequence in a word"; return -1; }
        c = c * 64 + (s[u8i] & 63);
        u8i++;
        k++;
    }
    return c;
}

long trie_insert(char *w)
{
    long node;
    long c;
    long prev;
    long cur;
    long n;
    node = 0;
    u8i = 0;
    if (w[0] == 0) { why = "an empty written form"; return -1; }
    while (w[u8i]) {
        c = u8next(w);
        if (c < 0) return -1;
        if (c < 32 || c == 127) { why = "a control character in a word"; return -1; }
        prev = -1;
        cur = tfirst[node];
        while (cur >= 0 && tch[cur] < c) { prev = cur; cur = tnext[cur]; }
        if (cur >= 0 && tch[cur] == c) node = cur;
        else {
            n = new_node(c, node);
            if (n < 0) return -1;
            tnext[n] = cur;
            if (prev < 0) tfirst[node] = n; else tnext[prev] = n;
            node = n;
        }
    }
    return node;
}

/* ---------------- entries, pronunciations, senses, meanings, links ---------------- */
long e_node[140000]; long e_pos[140000]; long e_id[140000]; long e_next[140000]; long e_k[140000];
long e_sfirst[140000]; long e_slast[140000]; long e_pfirst[140000]; long e_plast[140000]; long e_ns[140000];
long nents;

long pr_text[50000]; long pr_var[50000]; long pr_next[50000];
long nprons;

long s_id[200000]; long s_entry[200000]; long s_j[200000]; long s_next[200000]; long s_syn[200000];
long s_adj[200000]; long s_sub[200000]; long s_rfirst[200000]; long s_rlast[200000]; long s_def[200000];
long nsens;
long shash[524288];

long sr_type[130000]; long sr_kind[130000]; long sr_target[130000]; long sr_next[130000];
long nsrels;

long y_id[110000]; long y_def[110000]; long y_home[110000]; long y_ili[110000]; long y_lex[110000];
long y_pos[110000]; long y_src[110000]; long y_dfirst[110000]; long y_dlast[110000]; long y_xfirst[110000];
long y_xlast[110000]; long y_ilidef[110000]; long y_rfirst[110000]; long y_rlast[110000];
long nsyns;
long yhash[262144];

long d_text[110000]; long d_next[110000];
long ndefs;
long x_text[52000]; long x_src[52000]; long x_next[52000];
long nexs;
long yr_type[240000]; long yr_target[240000]; long yr_next[240000];
long nyrels;
long fo_node[6000]; long fo_entry[6000]; long fo_next[6000];
long nforms;
long f_id[64]; long f_text[64];
long nframes;
long rt_name[64];
long nrt;
long lx_id; long lx_label; long lx_lang; long lx_email; long lx_license; long lx_version; long lx_url;
long nlexicon;
long nmembers;

long sense_find(char *id, long add)
{
    long h;
    long i;
    h = hstr(id) & (SHASH - 1);
    while (shash[h]) {
        i = shash[h] - 1;
        if (seq(pstr(s_id[i]), id)) return i;
        h = (h + 1) & (SHASH - 1);
    }
    if (!add) return -1;
    if (nsens >= SENS) { why = "too many senses"; return -1; }
    i = nsens;
    nsens++;
    s_id[i] = pput(id, slen(id));
    if (s_id[i] < 0) return -1;
    s_entry[i] = -1; s_j[i] = 0; s_next[i] = -1; s_syn[i] = -1; s_adj[i] = -1; s_sub[i] = -1;
    s_rfirst[i] = -1; s_rlast[i] = -1; s_def[i] = 0;
    shash[h] = i + 1;
    return i;
}

long syn_find(char *id, long add)
{
    long h;
    long i;
    h = hstr(id) & (YHASH - 1);
    while (yhash[h]) {
        i = yhash[h] - 1;
        if (seq(pstr(y_id[i]), id)) return i;
        h = (h + 1) & (YHASH - 1);
    }
    if (!add) return -1;
    if (nsyns >= SYNS) { why = "too many meanings"; return -1; }
    i = nsyns;
    nsyns++;
    y_id[i] = pput(id, slen(id));
    if (y_id[i] < 0) return -1;
    y_def[i] = 0; y_home[i] = -1; y_ili[i] = -1; y_lex[i] = -1; y_pos[i] = 0; y_src[i] = -1;
    y_dfirst[i] = -1; y_dlast[i] = -1; y_xfirst[i] = -1; y_xlast[i] = -1; y_ilidef[i] = -1;
    y_rfirst[i] = -1; y_rlast[i] = -1;
    yhash[h] = i + 1;
    return i;
}

long rt_intern(char *s)
{
    long i;
    i = 0;
    while (i < nrt) { if (seq(pstr(rt_name[i]), s)) return i; i++; }
    if (nrt >= 64) { why = "too many link kinds"; return -1; }
    rt_name[nrt] = pput(s, slen(s));
    if (rt_name[nrt] < 0) return -1;
    nrt++;
    return nrt - 1;
}

long frame_find(char *id, long n)
{
    long i;
    long k;
    char *f;
    i = 0;
    while (i < nframes) {
        f = pstr(f_id[i]);
        k = 0;
        while (k < n && f[k] == id[k]) k++;
        if (k == n && f[n] == 0) return i;
        i++;
    }
    return -1;
}

/* ---------------- the reader: a stream of tags and text ---------------- */
long rfd;
char rb[65536];
long rpos;
long rlen;
long reof;
long rback;

long rgetc(void)
{
    long c;
    if (rback >= 0) { c = rback; rback = -1; return c; }
    if (rpos >= rlen) {
        if (reof) return -1;
        rlen = sys_read(rfd, rb, 65536);
        rpos = 0;
        if (rlen <= 0) { reof = 1; rlen = 0; return -1; }
    }
    rpos++;
    return rb[rpos - 1] & 255;
}

char tbuf[262144];
long tlen;
char abuf[262144];
long alen;
long a_name[24];
long a_val[24];
long anum;
char tname[64];
long tnamelen;
long t_end;
long t_self;

/* decoding mode: 0 = into tbuf, 1 = into abuf */
long put_byte(long mode, long c)
{
    if (mode == 0) {
        if (tlen >= 262143) { why = "a text longer than 256 KB"; return -1; }
        tbuf[tlen] = c; tlen++;
    } else {
        if (alen >= 262143) { why = "attributes longer than 256 KB"; return -1; }
        abuf[alen] = c; alen++;
    }
    return 0;
}

long put_cp(long mode, long cp)
{
    if (cp < 128) return put_byte(mode, cp);
    if (cp < 2048) {
        if (put_byte(mode, 192 + cp / 64) < 0) return -1;
        return put_byte(mode, 128 + cp % 64);
    }
    if (cp < 65536) {
        if (put_byte(mode, 224 + cp / 4096) < 0) return -1;
        if (put_byte(mode, 128 + (cp / 64) % 64) < 0) return -1;
        return put_byte(mode, 128 + cp % 64);
    }
    if (put_byte(mode, 240 + cp / 262144) < 0) return -1;
    if (put_byte(mode, 128 + (cp / 4096) % 64) < 0) return -1;
    if (put_byte(mode, 128 + (cp / 64) % 64) < 0) return -1;
    return put_byte(mode, 128 + cp % 64);
}

/* after '&': read up to ';' and put the decoded bytes */
long entity(long mode)
{
    char e[16];
    long n;
    long c;
    long v;
    long i;
    n = 0;
    while (1) {
        c = rgetc();
        if (c < 0) { why = "the file ends inside an entity"; return -1; }
        if (c == 59) break;
        if (n >= 15) { why = "an entity too long"; return -1; }
        e[n] = c; n++;
    }
    e[n] = 0;
    if (seq(e, "amp")) return put_byte(mode, 38);
    if (seq(e, "lt")) return put_byte(mode, 60);
    if (seq(e, "gt")) return put_byte(mode, 62);
    if (seq(e, "quot")) return put_byte(mode, 34);
    if (seq(e, "apos")) return put_byte(mode, 39);
    if (n >= 2 && e[0] == 35) {
        v = 0;
        if (e[1] == 120 || e[1] == 88) {
            i = 2;
            if (n == 2) { why = "an empty number entity"; return -1; }
            while (i < n) {
                c = e[i];
                if (c >= 48 && c <= 57) v = v * 16 + c - 48;
                else if (c >= 97 && c <= 102) v = v * 16 + c - 87;
                else if (c >= 65 && c <= 70) v = v * 16 + c - 55;
                else { why = "a bad hex entity"; return -1; }
                i++;
            }
        } else {
            i = 1;
            while (i < n) {
                c = e[i];
                if (c < 48 || c > 57) { why = "a bad number entity"; return -1; }
                v = v * 10 + c - 48;
                i++;
            }
        }
        if (v <= 0 || v > 1114111) { why = "a number entity out of range"; return -1; }
        return put_cp(mode, v);
    }
    why = "an unknown entity";
    return -1;
}

long is_space(long c)
{
    return c == 32 || c == 9 || c == 10 || c == 13;
}

/* skip "<?...?>" or "<!...>" (a comment "<!--...-->" too) */
long skip_special(long first)
{
    long c;
    long a;
    long b;
    if (first == 63) {
        a = 0;
        while (1) { c = rgetc(); if (c < 0) { why = "the file ends inside <?"; return -1; } if (a == 63 && c == 62) return 0; a = c; }
    }
    c = rgetc();
    if (c == 45) {
        c = rgetc();
        if (c != 45) { why = "a bad comment"; return -1; }
        a = 0; b = 0;
        while (1) { c = rgetc(); if (c < 0) { why = "the file ends inside a comment"; return -1; } if (a == 45 && b == 45 && c == 62) return 0; a = b; b = c; }
    }
    while (c != 62) { if (c < 0) { why = "the file ends inside <!"; return -1; } c = rgetc(); }
    return 0;
}

/* read one tag after '<'; returns 1 for a start or end tag, 0 for a skipped special one, -1 on error */
long read_tag(void)
{
    long c;
    long q;
    c = rgetc();
    if (c == 63 || c == 33) { if (skip_special(c) < 0) return -1; return 0; }
    t_end = 0; t_self = 0; anum = 0; alen = 0; tnamelen = 0;
    if (c == 47) { t_end = 1; c = rgetc(); }
    while (c >= 0 && !is_space(c) && c != 62 && c != 47) {
        if (tnamelen >= 63) { why = "a tag name too long"; return -1; }
        tname[tnamelen] = c; tnamelen++;
        c = rgetc();
    }
    tname[tnamelen] = 0;
    if (tnamelen == 0) { why = "an empty tag name"; return -1; }
    while (1) {
        while (c >= 0 && is_space(c)) c = rgetc();
        if (c < 0) { why = "the file ends inside a tag"; return -1; }
        if (c == 62) return 1;
        if (c == 47) {
            c = rgetc();
            if (c != 62) { why = "a / inside a tag"; return -1; }
            t_self = 1;
            return 1;
        }
        if (t_end) { why = "attributes on an end tag"; return -1; }
        if (anum >= 24) { why = "too many attributes"; return -1; }
        a_name[anum] = alen;
        while (c >= 0 && c != 61 && !is_space(c)) { if (put_byte(1, c) < 0) return -1; c = rgetc(); }
        if (put_byte(1, 0) < 0) return -1;
        while (c >= 0 && is_space(c)) c = rgetc();
        if (c != 61) { why = "an attribute without ="; return -1; }
        c = rgetc();
        while (c >= 0 && is_space(c)) c = rgetc();
        if (c != 34 && c != 39) { why = "an attribute without quotes"; return -1; }
        q = c;
        a_val[anum] = alen;
        c = rgetc();
        while (c != q) {
            if (c < 0) { why = "the file ends inside an attribute"; return -1; }
            if (c == 38) { if (entity(1) < 0) return -1; }
            else if (c == 60) { why = "a < inside an attribute"; return -1; }
            else { if (put_byte(1, c) < 0) return -1; }
            c = rgetc();
        }
        if (put_byte(1, 0) < 0) return -1;
        anum++;
        c = rgetc();
    }
    return -1;
}

char *aget(char *name)
{
    long i;
    i = 0;
    while (i < anum) {
        if (seq(abuf + a_name[i], name)) return abuf + a_val[i];
        i++;
    }
    return 0;
}

/* every attribute must be one of the allowed names (a space-separated list) */
long aonly(char *allowed)
{
    long i;
    long k;
    long m;
    long ok;
    char *n;
    i = 0;
    while (i < anum) {
        n = abuf + a_name[i];
        ok = 0;
        k = 0;
        while (allowed[k]) {
            m = 0;
            while (n[m] && n[m] == allowed[k + m]) m++;
            if (n[m] == 0 && (allowed[k + m] == 32 || allowed[k + m] == 0)) ok = 1;
            while (allowed[k] && allowed[k] != 32) k++;
            if (allowed[k] == 32) k++;
        }
        if (!ok) { why = "an attribute the plan has no place for"; return -1; }
        i++;
    }
    return 0;
}

long apool(char *name)
{
    char *v;
    v = aget(name);
    if (v == 0) return -1;
    return pput(v, slen(v));
}

long pos_code(char *v)
{
    if (v == 0 || v[0] == 0 || v[1] != 0) { why = "a part of speech that is not one letter"; return -1; }
    if (v[0] == 110 || v[0] == 118 || v[0] == 97 || v[0] == 115 || v[0] == 114) return v[0];
    why = "an unknown part of speech";
    return -1;
}

/* ---------------- what each element does ---------------- */
long cur_entry;
long cur_sense;
long cur_syn;
long text_kind;   /* 0 none, 1 pronunciation, 2 definition, 3 example, 4 ili definition */
long pend_var;
long pend_src;
long in_lexicon;
long nresource;

long start_text(long kind)
{
    text_kind = kind;
    tlen = 0;
    return 0;
}

long end_text(void)
{
    long t;
    long i;
    t = pput(tbuf, tlen);
    if (t < 0) return -1;
    if (text_kind == 1) {
        if (nprons >= PRONS) { why = "too many pronunciations"; return -1; }
        i = nprons; nprons++;
        pr_text[i] = t; pr_var[i] = pend_var; pr_next[i] = -1;
        if (e_pfirst[cur_entry] < 0) e_pfirst[cur_entry] = i; else pr_next[e_plast[cur_entry]] = i;
        e_plast[cur_entry] = i;
    } else if (text_kind == 2) {
        if (ndefs >= DEFS) { why = "too many definitions"; return -1; }
        i = ndefs; ndefs++;
        d_text[i] = t; d_next[i] = -1;
        if (y_dfirst[cur_syn] < 0) y_dfirst[cur_syn] = i; else d_next[y_dlast[cur_syn]] = i;
        y_dlast[cur_syn] = i;
    } else if (text_kind == 3) {
        if (nexs >= EXS) { why = "too many examples"; return -1; }
        i = nexs; nexs++;
        x_text[i] = t; x_src[i] = pend_src; x_next[i] = -1;
        if (y_xfirst[cur_syn] < 0) y_xfirst[cur_syn] = i; else x_next[y_xlast[cur_syn]] = i;
        y_xlast[cur_syn] = i;
    } else if (text_kind == 4) {
        if (y_ilidef[cur_syn] >= 0) { why = "a meaning with two ILI definitions"; return -1; }
        y_ilidef[cur_syn] = t;
    }
    text_kind = 0;
    return 0;
}

long on_start(void)
{
    char *v;
    long s;
    long y;
    long i;
    long node;
    if (seq(tname, "LexicalResource")) {
        if (aonly("xmlns:dc") < 0) return -1;
        nresource++;
        return 0;
    }
    if (seq(tname, "Lexicon")) {
        if (aonly("id label language email license version url") < 0) return -1;
        lx_id = apool("id"); lx_label = apool("label"); lx_lang = apool("language"); lx_email = apool("email");
        lx_license = apool("license"); lx_version = apool("version"); lx_url = apool("url");
        nlexicon++;
        in_lexicon = 1;
        return 0;
    }
    if (!in_lexicon) { why = "an element outside the Lexicon"; return -1; }
    if (seq(tname, "LexicalEntry")) {
        if (aonly("id") < 0) return -1;
        if (cur_entry >= 0) { why = "a LexicalEntry inside another"; return -1; }
        if (nents >= ENTS) { why = "too many entries"; return -1; }
        cur_entry = nents; nents++;
        e_id[cur_entry] = apool("id");
        if (e_id[cur_entry] < 0) { why = "a LexicalEntry without id"; return -1; }
        e_node[cur_entry] = -1; e_pos[cur_entry] = 0; e_next[cur_entry] = -1; e_k[cur_entry] = 0;
        e_sfirst[cur_entry] = -1; e_slast[cur_entry] = -1; e_pfirst[cur_entry] = -1; e_plast[cur_entry] = -1;
        e_ns[cur_entry] = 0;
        return 0;
    }
    if (seq(tname, "Lemma")) {
        if (aonly("writtenForm partOfSpeech") < 0) return -1;
        if (cur_entry < 0 || e_node[cur_entry] >= 0) { why = "a Lemma out of place"; return -1; }
        v = aget("writtenForm");
        if (v == 0) { why = "a Lemma without writtenForm"; return -1; }
        node = trie_insert(v);
        if (node < 0) return -1;
        e_node[cur_entry] = node;
        e_pos[cur_entry] = pos_code(aget("partOfSpeech"));
        if (e_pos[cur_entry] < 0) return -1;
        if (tent_first[node] < 0) tent_first[node] = cur_entry; else e_next[tent_last[node]] = cur_entry;
        tent_last[node] = cur_entry;
        return 0;
    }
    if (seq(tname, "Pronunciation")) {
        if (aonly("variety") < 0) return -1;
        if (cur_entry < 0) { why = "a Pronunciation out of place"; return -1; }
        pend_var = apool("variety");
        start_text(1);
        if (t_self) return end_text();
        return 0;
    }
    if (seq(tname, "Form")) {
        if (aonly("writtenForm") < 0) return -1;
        if (cur_entry < 0) { why = "a Form out of place"; return -1; }
        v = aget("writtenForm");
        if (v == 0) { why = "a Form without writtenForm"; return -1; }
        node = trie_insert(v);
        if (node < 0) return -1;
        if (nforms >= FORMS) { why = "too many inflected forms"; return -1; }
        i = nforms; nforms++;
        fo_node[i] = node; fo_entry[i] = cur_entry; fo_next[i] = -1;
        if (tfo_first[node] < 0) tfo_first[node] = i; else fo_next[tfo_last[node]] = i;
        tfo_last[node] = i;
        return 0;
    }
    if (seq(tname, "Sense")) {
        if (aonly("id synset adjposition subcat") < 0) return -1;
        if (cur_entry < 0) { why = "a Sense out of place"; return -1; }
        v = aget("id");
        if (v == 0) { why = "a Sense without id"; return -1; }
        s = sense_find(v, 1);
        if (s < 0) return -1;
        if (s_def[s]) { why = "a sense id used twice"; return -1; }
        s_def[s] = 1;
        s_entry[s] = cur_entry;
        e_ns[cur_entry]++;
        s_j[s] = e_ns[cur_entry];
        if (e_sfirst[cur_entry] < 0) e_sfirst[cur_entry] = s; else s_next[e_slast[cur_entry]] = s;
        e_slast[cur_entry] = s;
        v = aget("synset");
        if (v == 0) { why = "a Sense without synset"; return -1; }
        y = syn_find(v, 1);
        if (y < 0) return -1;
        s_syn[s] = y;
        if (y_home[y] < 0) y_home[y] = s;
        s_adj[s] = apool("adjposition");
        s_sub[s] = apool("subcat");
        if (!t_self) cur_sense = s;
        return 0;
    }
    if (seq(tname, "SenseRelation")) {
        if (aonly("relType target dc:type") < 0) return -1;
        if (cur_sense < 0) { why = "a SenseRelation out of place"; return -1; }
        if (nsrels >= SRELS) { why = "too many sense links"; return -1; }
        i = nsrels; nsrels++;
        v = aget("relType");
        if (v == 0) { why = "a SenseRelation without relType"; return -1; }
        sr_type[i] = rt_intern(v);
        if (sr_type[i] < 0) return -1;
        v = aget("dc:type");
        sr_kind[i] = -1;
        if (v) { sr_kind[i] = rt_intern(v); if (sr_kind[i] < 0) return -1; }
        v = aget("target");
        if (v == 0) { why = "a SenseRelation without target"; return -1; }
        sr_target[i] = sense_find(v, 1);
        if (sr_target[i] < 0) return -1;
        sr_next[i] = -1;
        if (s_rfirst[cur_sense] < 0) s_rfirst[cur_sense] = i; else sr_next[s_rlast[cur_sense]] = i;
        s_rlast[cur_sense] = i;
        return 0;
    }
    if (seq(tname, "Synset")) {
        if (aonly("id ili lexfile members partOfSpeech dc:source") < 0) return -1;
        if (cur_entry >= 0 || cur_syn >= 0) { why = "a Synset out of place"; return -1; }
        v = aget("id");
        if (v == 0) { why = "a Synset without id"; return -1; }
        y = syn_find(v, 1);
        if (y < 0) return -1;
        if (y_def[y]) { why = "a synset id used twice"; return -1; }
        y_def[y] = 1;
        y_ili[y] = apool("ili");
        y_lex[y] = apool("lexfile");
        y_src[y] = apool("dc:source");
        y_pos[y] = pos_code(aget("partOfSpeech"));
        if (y_pos[y] < 0) return -1;
        if (aget("members")) nmembers++;
        if (!t_self) cur_syn = y;
        return 0;
    }
    if (seq(tname, "Definition")) {
        if (aonly("") < 0) return -1;
        if (cur_syn < 0) { why = "a Definition out of place"; return -1; }
        start_text(2);
        if (t_self) return end_text();
        return 0;
    }
    if (seq(tname, "ILIDefinition")) {
        if (aonly("") < 0) return -1;
        if (cur_syn < 0) { why = "an ILIDefinition out of place"; return -1; }
        start_text(4);
        if (t_self) return end_text();
        return 0;
    }
    if (seq(tname, "Example")) {
        if (aonly("dc:source") < 0) return -1;
        if (cur_syn < 0) { why = "an Example out of place"; return -1; }
        pend_src = apool("dc:source");
        start_text(3);
        if (t_self) return end_text();
        return 0;
    }
    if (seq(tname, "SynsetRelation")) {
        if (aonly("relType target") < 0) return -1;
        if (cur_syn < 0) { why = "a SynsetRelation out of place"; return -1; }
        if (nyrels >= YRELS) { why = "too many meaning links"; return -1; }
        i = nyrels; nyrels++;
        v = aget("relType");
        if (v == 0) { why = "a SynsetRelation without relType"; return -1; }
        yr_type[i] = rt_intern(v);
        if (yr_type[i] < 0) return -1;
        v = aget("target");
        if (v == 0) { why = "a SynsetRelation without target"; return -1; }
        yr_target[i] = syn_find(v, 1);
        if (yr_target[i] < 0) return -1;
        yr_next[i] = -1;
        if (y_rfirst[cur_syn] < 0) y_rfirst[cur_syn] = i; else yr_next[y_rlast[cur_syn]] = i;
        y_rlast[cur_syn] = i;
        return 0;
    }
    if (seq(tname, "SyntacticBehaviour")) {
        if (aonly("id subcategorizationFrame") < 0) return -1;
        if (cur_entry >= 0 || cur_syn >= 0) { why = "a SyntacticBehaviour out of place"; return -1; }
        if (nframes >= 64) { why = "too many verb frames"; return -1; }
        f_id[nframes] = apool("id");
        f_text[nframes] = apool("subcategorizationFrame");
        if (f_id[nframes] < 0 || f_text[nframes] < 0) { why = "a verb frame without id or frame"; return -1; }
        nframes++;
        return 0;
    }
    why = "an element the plan has no place for";
    return -1;
}

long on_end(void)
{
    if (text_kind) {
        if ((text_kind == 1 && seq(tname, "Pronunciation")) || (text_kind == 2 && seq(tname, "Definition"))
            || (text_kind == 3 && seq(tname, "Example")) || (text_kind == 4 && seq(tname, "ILIDefinition")))
            return end_text();
        why = "an end tag inside a text element";
        return -1;
    }
    if (seq(tname, "LexicalEntry")) {
        if (cur_entry < 0 || e_node[cur_entry] < 0) { why = "a LexicalEntry without a Lemma"; return -1; }
        cur_entry = -1;
        return 0;
    }
    if (seq(tname, "Sense")) { cur_sense = -1; return 0; }
    if (seq(tname, "Synset")) { cur_syn = -1; return 0; }
    if (seq(tname, "Lexicon")) { in_lexicon = 0; return 0; }
    if (seq(tname, "Lemma") || seq(tname, "LexicalResource")) return 0;
    why = "an end tag the plan has no place for";
    return -1;
}

long parse(void)
{
    long c;
    long r;
    while (1) {
        c = rgetc();
        if (c < 0) return 0;
        if (c == 60) {
            r = read_tag();
            if (r < 0) return -1;
            if (r == 1) {
                if (t_end) { if (on_end() < 0) return -1; }
                else {
                    if (text_kind) { why = "a tag inside a text element"; return -1; }
                    if (on_start() < 0) return -1;
                }
            }
        } else if (text_kind) {
            if (c == 38) { if (entity(0) < 0) return -1; }
            else { if (put_byte(0, c) < 0) return -1; }
        } else if (!is_space(c)) {
            why = "text outside a text element";
            return -1;
        }
    }
    return -1;
}

/* ---------------- after reading: every link resolves, every meaning has a home ---------------- */
long ncheck_orphans;

long settle(void)
{
    long i;
    long n;
    long e;
    long k[6];
    if (nresource != 1 || nlexicon != 1) { why = "not exactly one LexicalResource and one Lexicon"; return -1; }
    i = 0;
    while (i < nsens) { if (!s_def[i]) { why = "a sense link to a sense that is not there"; return -1; } i++; }
    i = 0;
    while (i < nsyns) {
        if (!y_def[i]) { why = "a link to a meaning that is not there"; return -1; }
        if (y_home[i] < 0) { why = "a meaning no word holds"; return -1; }
        if (y_dfirst[i] < 0) { why = "a meaning without a definition"; return -1; }
        i++;
    }
    /* entry numbers k: per node, per part of speech, in the source's order */
    n = 0;
    while (n < nnodes) {
        if (tent_first[n] >= 0) {
            k[0] = 0; k[1] = 0; k[2] = 0; k[3] = 0; k[4] = 0;
            e = tent_first[n];
            while (e >= 0) {
                if (e_pos[e] == 110) { k[0]++; e_k[e] = k[0]; }
                else if (e_pos[e] == 118) { k[1]++; e_k[e] = k[1]; }
                else if (e_pos[e] == 97) { k[2]++; e_k[e] = k[2]; }
                else if (e_pos[e] == 115) { k[3]++; e_k[e] = k[3]; }
                else { k[4]++; e_k[e] = k[4]; }
                e = e_next[e];
            }
        }
        n++;
    }
    return 0;
}

/* ---------------- the writer ---------------- */
long ofd;
char ob[65536];
long olen;
long obytes;

long oflush(void)
{
    long off;
    long w;
    off = 0;
    while (off < olen) {
        w = sys_write(ofd, ob + off, olen - off);
        if (w <= 0) { why = "a write failed"; return -1; }
        off = off + w;
    }
    olen = 0;
    return 0;
}

long oc(long c)
{
    if (olen >= 65536) { if (oflush() < 0) return -1; }
    ob[olen] = c;
    olen++;
    obytes++;
    return 0;
}

long os(char *s)
{
    while (*s) { if (oc(*s & 255) < 0) return -1; s++; }
    return 0;
}

/* text inside an attribute value: & < > " escaped, every other byte as received */
long oesc(char *s)
{
    long c;
    while (*s) {
        c = *s & 255;
        if (c == 38) os("&amp;");
        else if (c == 60) os("&lt;");
        else if (c == 62) os("&gt;");
        else if (c == 34) os("&quot;");
        else if (c == 9) os("&#9;");
        else if (c == 10) os("&#10;");
        else if (c == 13) os("&#13;");
        else oc(c);
        s++;
    }
    return 0;
}

long onum(long v)
{
    char t[24];
    long n;
    n = 0;
    if (v == 0) return oc(48);
    while (v > 0) { t[n] = 48 + v % 10; v = v / 10; n++; }
    while (n > 0) { n--; oc(t[n]); }
    return 0;
}

/* one code point as UTF-8, escaped for an attribute; seg = 1 also encodes "/" and "%" for a path segment */
long ocp(long cp, long seg)
{
    if (seg && cp == 47) return os("%2F");
    if (seg && cp == 37) return os("%25");
    if (cp == 38) return os("&amp;");
    if (cp == 60) return os("&lt;");
    if (cp == 62) return os("&gt;");
    if (cp == 34) return os("&quot;");
    if (cp < 128) return oc(cp);
    if (cp < 2048) { oc(192 + cp / 64); return oc(128 + cp % 64); }
    if (cp < 65536) { oc(224 + cp / 4096); oc(128 + (cp / 64) % 64); return oc(128 + cp % 64); }
    oc(240 + cp / 262144); oc(128 + (cp / 4096) % 64); oc(128 + (cp / 64) % 64);
    return oc(128 + cp % 64);
}

long item_open(char *name)
{
    os("<item name=\""); os(name); return os("\">\n");
}

long item_close(void)
{
    return os("</item>\n");
}

long item_val(char *name, char *val)
{
    os("<item name=\""); os(name); os("\" value=\""); oesc(val); return os("\"/>\n");
}

long item_valn(long n, char *val)
{
    os("<item name=\""); onum(n); os("\" value=\""); oesc(val); return os("\"/>\n");
}

long item_openn(long n)
{
    os("<item name=\""); onum(n); return os("\">\n");
}

long item_valp(char *name, long off)
{
    if (off < 0) return 0;
    return item_val(name, pstr(off));
}

/* the path of a word node: /forms/<k>/<k>/.../end (written straight into the output) */
long path_keys[128];

long opath_node(long n)
{
    long d;
    d = 0;
    while (n > 0) {
        if (d >= 128) { why = "a word deeper than 128 keys"; return -1; }
        path_keys[d] = tch[n]; d++;
        n = tpar[n];
    }
    os("/forms");
    while (d > 0) { d--; oc(47); ocp(path_keys[d], 1); }
    return os("/end");
}

long opath_entry(long e)
{
    char p[2];
    if (opath_node(e_node[e]) < 0) return -1;
    p[0] = e_pos[e]; p[1] = 0;
    oc(47); os(p); oc(47);
    return onum(e_k[e]);
}

long opath_sense(long s)
{
    if (opath_entry(s_entry[s]) < 0) return -1;
    oc(47);
    return onum(s_j[s]);
}

long opath_meaning(long y)
{
    if (opath_sense(y_home[y]) < 0) return -1;
    return os("/meaning");
}

long ref_open(long n)
{
    os("<item name=\""); onum(n); return os("\" ref=\"");
}

/* the links of a sense, grouped by kind in the order each kind first appears */
long out_srels(long s)
{
    long r;
    long q;
    long seen;
    long i;
    r = s_rfirst[s];
    while (r >= 0) {
        seen = 0;
        q = s_rfirst[s];
        while (q != r) { if (sr_type[q] == sr_type[r]) seen = 1; q = sr_next[q]; }
        if (!seen) {
            item_open(pstr(rt_name[sr_type[r]]));
            i = 0;
            q = r;
            while (q >= 0) {
                if (sr_type[q] == sr_type[r]) {
                    i++;
                    ref_open(i);
                    if (opath_sense(sr_target[q]) < 0) return -1;
                    if (sr_kind[q] >= 0) {
                        os("\">\n");
                        item_val("kind", pstr(rt_name[sr_kind[q]]));
                        item_close();
                    } else os("\"/>\n");
                }
                q = sr_next[q];
            }
            item_close();
        }
        r = sr_next[r];
    }
    return 0;
}

long out_yrels(long y)
{
    long r;
    long q;
    long seen;
    long i;
    r = y_rfirst[y];
    while (r >= 0) {
        seen = 0;
        q = y_rfirst[y];
        while (q != r) { if (yr_type[q] == yr_type[r]) seen = 1; q = yr_next[q]; }
        if (!seen) {
            item_open(pstr(rt_name[yr_type[r]]));
            i = 0;
            q = r;
            while (q >= 0) {
                if (yr_type[q] == yr_type[r]) {
                    i++;
                    ref_open(i);
                    if (opath_meaning(yr_target[q]) < 0) return -1;
                    os("\"/>\n");
                }
                q = yr_next[q];
            }
            item_close();
        }
        r = yr_next[r];
    }
    return 0;
}

long out_meaning(long y)
{
    char p[2];
    long d;
    long i;
    item_open("meaning");
    item_valp("cite", y_id[y]);
    p[0] = y_pos[y]; p[1] = 0;
    item_val("pos", p);
    item_valp("lexfile", y_lex[y]);
    item_valp("ili", y_ili[y]);
    item_valp("source", y_src[y]);
    item_open("definition");
    i = 0;
    d = y_dfirst[y];
    while (d >= 0) { i++; item_valn(i, pstr(d_text[d])); d = d_next[d]; }
    item_close();
    item_valp("ili_definition", y_ilidef[y]);
    if (y_xfirst[y] >= 0) {
        item_open("example");
        i = 0;
        d = y_xfirst[y];
        while (d >= 0) {
            i++;
            if (x_src[d] >= 0) {
                os("<item name=\""); onum(i); os("\" value=\""); oesc(pstr(x_text[d])); os("\">\n");
                item_val("source", pstr(x_src[d]));
                item_close();
            } else item_valn(i, pstr(x_text[d]));
            d = x_next[d];
        }
        item_close();
    }
    if (out_yrels(y) < 0) return -1;
    return item_close();
}

long out_sense(long s)
{
    char *sub;
    long a;
    long b;
    long f;
    long i;
    item_openn(s_j[s]);
    item_valp("cite", s_id[s]);
    item_valp("adjposition", s_adj[s]);
    if (s_sub[s] >= 0) {
        sub = pstr(s_sub[s]);
        item_open("frame");
        i = 0;
        a = 0;
        while (sub[a]) {
            b = a;
            while (sub[b] && sub[b] != 32) b++;
            f = frame_find(sub + a, b - a);
            if (f < 0) { why = "a sense names a verb frame that is not there"; return -1; }
            i++;
            ref_open(i); os("/frames/"); oesc(pstr(f_id[f])); os("\"/>\n");
            a = b;
            while (sub[a] == 32) a++;
        }
        item_close();
    }
    if (y_home[s_syn[s]] == s) { if (out_meaning(s_syn[s]) < 0) return -1; }
    else {
        os("<item name=\"meaning\" ref=\"");
        if (opath_meaning(s_syn[s]) < 0) return -1;
        os("\"/>\n");
    }
    if (out_srels(s) < 0) return -1;
    return item_close();
}

long out_entry(long e)
{
    long p;
    long j;
    long s;
    item_openn(e_k[e]);
    item_valp("cite", e_id[e]);
    if (e_pfirst[e] >= 0) {
        item_open("pronunciation");
        j = 0;
        p = e_pfirst[e];
        while (p >= 0) {
            j++;
            if (pr_var[p] >= 0) {
                os("<item name=\""); onum(j); os("\" value=\""); oesc(pstr(pr_text[p])); os("\">\n");
                item_val("accent", pstr(pr_var[p]));
                item_close();
            } else item_valn(j, pstr(pr_text[p]));
            p = pr_next[p];
        }
        item_close();
    }
    s = e_sfirst[e];
    while (s >= 0) { if (out_sense(s) < 0) return -1; s = s_next[s]; }
    return item_close();
}

long out_end(long n)
{
    char *order;
    char p[2];
    long k;
    long e;
    long opened;
    long i;
    long f;
    item_open("end");
    order = "nvasr";
    k = 0;
    while (order[k]) {
        opened = 0;
        e = tent_first[n];
        while (e >= 0) {
            if (e_pos[e] == order[k]) {
                if (!opened) { p[0] = order[k]; p[1] = 0; item_open(p); opened = 1; }
                if (out_entry(e) < 0) return -1;
            }
            e = e_next[e];
        }
        if (opened) item_close();
        k++;
    }
    if (tfo_first[n] >= 0) {
        item_open("form_of");
        i = 0;
        f = tfo_first[n];
        while (f >= 0) {
            i++;
            ref_open(i);
            if (opath_entry(fo_entry[f]) < 0) return -1;
            os("\"/>\n");
            f = fo_next[f];
        }
        item_close();
    }
    return item_close();
}

long out_node(long n)
{
    long c;
    os("<item name=\"");
    ocp(tch[n], 0);
    os("\">\n");
    if (tent_first[n] >= 0 || tfo_first[n] >= 0) { if (out_end(n) < 0) return -1; }
    c = tfirst[n];
    while (c >= 0) { if (out_node(c) < 0) return -1; c = tnext[c]; }
    return item_close();
}

long render(void)
{
    long i;
    long c;
    os("<?xml version=\"1.0\" encoding=\"UTF-8\"?>\n");
    os("<!-- THE BIG DICTIONARY, rendered by kct_dictcml (our compiler) from Open English WordNet 2025 (CC BY 4.0;\n");
    os("     derived from Princeton WordNet - credit to both; see LICENSE.md beside the zipped source). One shape:\n");
    os("     every thing is an item with a name, a value or a ref (a path from the root), and its own items.\n");
    os("     A word is found by its spelling: /forms/<key>/.../end. The source's numbers are citations only. -->\n");
    item_open("dictionary");
    item_open("source");
    item_valp("id", lx_id); item_valp("label", lx_label); item_valp("language", lx_lang);
    item_valp("email", lx_email); item_valp("license", lx_license); item_valp("version", lx_version);
    item_valp("url", lx_url);
    item_close();
    item_open("frames");
    i = 0;
    while (i < nframes) { item_val(pstr(f_id[i]), pstr(f_text[i])); i++; }
    item_close();
    item_open("forms");
    c = tfirst[0];
    while (c >= 0) { if (out_node(c) < 0) return -1; c = tnext[c]; }
    item_close();
    item_close();
    return oflush();
}

/* ---------------- counts to standard output ---------------- */
char nb[32];
long say(char *label, long v)
{
    long n;
    long t;
    char d[24];
    sys_write(1, label, slen(label));
    n = 0;
    nb[n] = 32; n++;
    t = 0;
    if (v == 0) { d[0] = 48; t = 1; }
    while (v > 0) { d[t] = 48 + v % 10; v = v / 10; t++; }
    while (t > 0) { t--; nb[n] = d[t]; n++; }
    nb[n] = 10; n++;
    sys_write(1, nb, n);
    return 0;
}

long count_words(void)
{
    long n;
    long w;
    n = 0; w = 0;
    while (n < nnodes) { if (tent_first[n] >= 0 || tfo_first[n] >= 0) w++; n++; }
    return w;
}

long main(void)
{
    struct kct_obj o;
    if (kct_argc() != 3) return 2;
    o.base = in_path; o.cap = 4096;
    if (kct_arg(1, &o) <= 0 || in_path[0] != 47) return 2;
    o.base = out_path; o.cap = 4096;
    if (kct_arg(2, &o) <= 0 || out_path[0] != 47) return 2;
    why = "";
    pblk = 0; poff = 0; nnodes = 0;
    cur_entry = -1; cur_sense = -1; cur_syn = -1; text_kind = 0; rback = -1;
    if (new_node(0, -1) < 0) return 1;
    rfd = sys_open(in_path, 0, 0);
    if (rfd < 0) { why = "cannot open the input"; sys_write(2, why, slen(why)); sys_write(2, "\n", 1); return 1; }
    if (parse() < 0 || settle() < 0) {
        sys_close(rfd);
        sys_write(2, "refused: ", 9); sys_write(2, why, slen(why)); sys_write(2, "\n", 1);
        return 1;
    }
    sys_close(rfd);
    ofd = sys_open(out_path, 193, 420);
    if (ofd < 0) { sys_write(2, "refused: the out file exists or cannot be made\n", 48); return 1; }
    olen = 0; obytes = 0;
    if (render() < 0) {
        sys_close(ofd);
        sys_write(2, "refused: ", 9); sys_write(2, why, slen(why)); sys_write(2, "\n", 1);
        return 1;
    }
    sys_close(ofd);
    say("words", count_words());
    say("letter_nodes", nnodes - 1);
    say("entries", nents);
    say("pronunciations", nprons);
    say("inflected_forms", nforms);
    say("senses", nsens);
    say("sense_links", nsrels);
    say("meanings", nsyns);
    say("definitions", ndefs);
    say("examples", nexs);
    say("meaning_links", nyrels);
    say("verb_frames", nframes);
    say("link_kinds", nrt);
    say("members_lists_not_stored", nmembers);
    say("pool_bytes", pblk * BLK + poff);
    say("bytes_written", obytes);
    return 0;
}
