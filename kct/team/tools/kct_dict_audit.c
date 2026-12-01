/* kct_dict_audit.c - Independent pure KCT C99 CML auditor (A4).
 *
 * Streams DICTIONARY_2.cml.xml twice in 64 KB chunks:
 *   Pass 1: validates balanced <item>/<item/>/</item> nesting, builds full
 *           root-relative path for every item, records 64-bit FNV-1a path hash
 *           into an 8,388,608-slot table (8 x 1,048,576 arrays).
 *   Pass 2: verifies every ref="..." resolves to a recorded item path.
 *
 * Usage: kct_dict_audit <abs DICTIONARY_2.cml.xml>
 * Zero heap, zero float, zero standard headers, 100% frozen KCT chain.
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

#define HT_SEG 1048576

long ht0[HT_SEG];
long ht1[HT_SEG];
long ht2[HT_SEG];
long ht3[HT_SEG];
long ht4[HT_SEG];
long ht5[HT_SEG];
long ht6[HT_SEG];
long ht7[HT_SEG];

char fpath[4096];
char io[65536];
char tagbuf[65536];
char pathbuf[65536];
long depth_off[256];
long depth;

long slen(char *s) { long i; i = 0; while (s[i]) i++; return i; }
void out_str(char *s) { sys_write(1, s, slen(s)); }

void out_num(long v)
{
    char tmp[32];
    char rev[32];
    long n;
    long i;
    if (v == 0) { out_str("0"); return; }
    n = 0;
    while (v > 0 && n < 30) { tmp[n] = 48 + (v % 10); v = v / 10; n++; }
    i = 0;
    while (n > 0) { n--; rev[i] = tmp[n]; i++; }
    rev[i] = 0;
    out_str(rev);
}

long ht_get(long idx)
{
    long seg;
    long off;
    seg = (idx >> 20) & 7;
    off = idx & 1048575;
    if (seg == 0) return ht0[off];
    if (seg == 1) return ht1[off];
    if (seg == 2) return ht2[off];
    if (seg == 3) return ht3[off];
    if (seg == 4) return ht4[off];
    if (seg == 5) return ht5[off];
    if (seg == 6) return ht6[off];
    return ht7[off];
}

void ht_set(long idx, long v)
{
    long seg;
    long off;
    seg = (idx >> 20) & 7;
    off = idx & 1048575;
    if (seg == 0) { ht0[off] = v; return; }
    if (seg == 1) { ht1[off] = v; return; }
    if (seg == 2) { ht2[off] = v; return; }
    if (seg == 3) { ht3[off] = v; return; }
    if (seg == 4) { ht4[off] = v; return; }
    if (seg == 5) { ht5[off] = v; return; }
    if (seg == 6) { ht6[off] = v; return; }
    ht7[off] = v;
}

/* 64-bit FNV-1a; never returns 0 */
long fnv64(char *s, long n)
{
    unsigned long h;
    long i;
    h = 0xcbf29ce4;
    h = (h << 32) | 0x84222325;
    i = 0;
    while (i < n) {
        h = h ^ (s[i] & 255);
        h = h + (h << 1) + (h << 4) + (h << 5) + (h << 7) + (h << 8) + (h << 40);
        i++;
    }
    if (h == 0) h = 1;
    return h;
}

void ht_insert(long h)
{
    long idx;
    long cur;
    idx = h & 8388607;
    while (1) {
        cur = ht_get(idx);
        if (cur == 0) { ht_set(idx, h); return; }
        if (cur == h) return;
        idx = (idx + 1) & 8388607;
    }
}

long ht_has(long h)
{
    long idx;
    long cur;
    idx = h & 8388607;
    while (1) {
        cur = ht_get(idx);
        if (cur == 0) return 0;
        if (cur == h) return 1;
        idx = (idx + 1) & 8388607;
    }
}

long match_at(char *s, long pos, long n, char *p)
{
    long i;
    i = 0;
    while (p[i]) {
        if (pos + i >= n || s[pos + i] != p[i]) return 0;
        i++;
    }
    return 1;
}

/* Extract XML attribute value with &quot; &amp; &lt; &gt; &apos; unescaping */
long get_attr(char *tag, long tlen, char *attr, char *dst, long cap)
{
    long i;
    long alen;
    long o;
    alen = slen(attr);
    i = 0;
    while (i + alen + 2 < tlen) {
        if (match_at(tag, i, tlen, attr) && tag[i + alen] == 61 && tag[i + alen + 1] == 34) {
            if (i == 0 || tag[i - 1] == 32) {
                i = i + alen + 2;
                o = 0;
                while (i < tlen && tag[i] != 34) {
                    if (tag[i] == 38) {
                        if (match_at(tag, i, tlen, "&amp;")) { if (o < cap - 1) dst[o++] = 38; i += 5; continue; }
                        if (match_at(tag, i, tlen, "&lt;"))  { if (o < cap - 1) dst[o++] = 60; i += 4; continue; }
                        if (match_at(tag, i, tlen, "&gt;"))  { if (o < cap - 1) dst[o++] = 62; i += 4; continue; }
                        if (match_at(tag, i, tlen, "&quot;")){ if (o < cap - 1) dst[o++] = 34; i += 6; continue; }
                        if (match_at(tag, i, tlen, "&apos;")){ if (o < cap - 1) dst[o++] = 39; i += 6; continue; }
                    }
                    if (o < cap - 1) { dst[o] = tag[i]; o++; }
                    i++;
                }
                dst[o] = 0;
                return o;
            }
        }
        i++;
    }
    return -1;
}

long n_items;
long n_refs;
long n_unres;
char nm_buf[16384];
char ref_buf[16384];

long run_pass(long pass)
{
    long fd;
    long r;
    long i;
    long in_tag;
    long in_comment;
    long tlen;
    long c;
    long self_close;
    long plen;
    long nlen;
    long rlen;
    long h;

    fd = sys_open(fpath, 0, 0);
    if (fd < 0) return -1;
    depth = 0;
    depth_off[0] = 0;
    in_tag = 0;
    in_comment = 0;
    tlen = 0;
    if (pass == 1) n_items = 0;
    else { n_refs = 0; n_unres = 0; }

    while (1) {
        r = sys_read(fd, io, 65536);
        if (r < 0) { sys_close(fd); return -1; }
        if (r == 0) break;
        i = 0;
        while (i < r) {
            c = io[i] & 255;
            if (!in_tag) {
                if (c == 60) { in_tag = 1; tlen = 0; }
            } else {
                if (c == 62) {
                    tagbuf[tlen] = 0;
                    if (tlen >= 3 && tagbuf[0] == 33 && tagbuf[1] == 45 && tagbuf[2] == 45) {
                        /* comment */
                    } else if (tlen >= 1 && tagbuf[0] == 63) {
                        /* <?xml ...?> */
                    } else if (tlen >= 5 && match_at(tagbuf, 0, tlen, "/item")) {
                        if (depth <= 0) { sys_close(fd); return -1; }
                        depth--;
                    } else if (tlen >= 4 && match_at(tagbuf, 0, tlen, "item")) {
                        self_close = (tlen > 0 && tagbuf[tlen - 1] == 47);
                        nlen = get_attr(tagbuf, tlen, "name", nm_buf, 16384);
                        if (nlen <= 0) { sys_close(fd); return -1; }
                        plen = depth_off[depth];
                        if (depth > 0) {
                            pathbuf[plen] = 47;
                            plen++;
                        } else {
                            /* root <item name="dictionary"> maps to "" so children start with / */
                            nlen = 0;
                        }
                        if (plen + nlen >= 65535) { sys_close(fd); return -1; }
                        {
                            long j;
                            j = 0;
                            while (j < nlen) {
                                if (nm_buf[j] == 47) {
                                    if (plen + 3 >= 65535) { sys_close(fd); return -1; }
                                    pathbuf[plen++] = 37; pathbuf[plen++] = 50; pathbuf[plen++] = 70;
                                } else {
                                    if (plen + 1 >= 65535) { sys_close(fd); return -1; }
                                    pathbuf[plen++] = nm_buf[j];
                                }
                                j++;
                            }
                            pathbuf[plen] = 0;
                        }
                        if (pass == 1) {
                            n_items++;
                            if (depth > 0) {
                                h = fnv64(pathbuf, plen);
                                ht_insert(h);
                            }
                        } else {
                            rlen = get_attr(tagbuf, tlen, "ref", ref_buf, 16384);
                            if (rlen > 0) {
                                n_refs++;
                                h = fnv64(ref_buf, rlen);
                                if (!ht_has(h)) n_unres++;
                            }
                        }
                        if (!self_close) {
                            depth++;
                            if (depth >= 255) { sys_close(fd); return -1; }
                            depth_off[depth] = plen;
                        }
                    }
                    in_tag = 0;
                } else {
                    if (tlen < 65534) { tagbuf[tlen] = c; tlen++; }
                }
            }
            i++;
        }
    }
    sys_close(fd);
    if (depth != 0) return -1;
    return 0;
}

long main(void)
{
    struct kct_obj a1;
    if (kct_argc() != 2) return 2;
    a1.base = fpath; a1.cap = 4096;
    if (kct_arg(1, &a1) <= 0 || fpath[0] != 47) return 2;

    if (run_pass(1) < 0) { out_str("AUDIT FAIL pass 1\n"); return 1; }
    if (run_pass(2) < 0) { out_str("AUDIT FAIL pass 2\n"); return 1; }

    out_str("A4_AUDIT: items="); out_num(n_items);
    out_str(" refs="); out_num(n_refs);
    out_str(" unresolved="); out_num(n_unres);
    out_str("\n");
    if (n_unres != 0) return 1;
    return 0;
}
