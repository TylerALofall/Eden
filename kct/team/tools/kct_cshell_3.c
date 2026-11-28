/* NOTE 101 - THE TUNNEL MAP v1.2 | CLAYFIELD | kct_cshell.c - THE CSHELL 1. BY: Claude, 2026-11-27, on the Architect's word:
   "That's for the CShell" - "it's ran from your host but it's deterministic, not a std out, it's from the C script output."
   A clone of Shakti's own command reader (kct/receipts/mothership_2026_11_19/kernel/shell_line.c): one command per line,
   a line at most 128 characters, at most 4 words, a word at most 31 characters; the same status codes (0 ok, 2 empty,
   3 line too long, 4 word too long, 5 too many words, 6 unknown command, 7 bad argument, 8 not found); every answer a
   plain "OK:" or "ERR:" line a screen reader can speak. Differences from Shakti's: it runs on the host, reading its
   command lines on standard input; its answers end in a newline, not CR LF; and every answer is written WHOLE to its own
   file CSHELL_LOG.txt (appended) - the screen gets the same short line, never the work.
   COMMANDS
     help                 the command list
     zip <file>           our own unzip (stored and deflated; a member whose bytes begin like a zip is opened one level
                          down; every member's CRC-32 checked) -> ZIP_LIST.sha256, "<sha256>  <path>" per file
     check <manifest>     our own SHA-256 over every file a manifest names -> KCT_MANIFEST_REPORT.txt (changed, added,
                          missing, empty, text without a final newline). If MANIFEST_ADD.txt begins with the line RESEAL
                          (then paths to add), the manifest is rewritten whole, sorted, and MANIFEST_ADD.txt is emptied.
     copy <manifest> <from> <to>
                          every file the manifest names under <from> is copied to <to> + the rest of its path: pass 1
                          checks all (source fingerprint = the manifest's; an existing destination must be the same bytes,
                          else CONFLICT; its folder must exist) and stops at the first problem having written nothing;
                          pass 2 writes each new file (never over an existing one) and reads it back byte for byte
                          -> COPY_REPORT.txt, and MANIFEST_ADD.txt (RESEAL + each copied path) for the next check.
                          A path named, whole, on a line of COPY_HOLD.txt is HELD - not copied, named in the report
                          (quarantine: "quarantines and reports", SHAKTI_ORDERS_1).
     rulings <log>        every line of the chained log whose kind is ARCHITECT, RULING, RULES, DECISION or LAW, or that
                          quotes the Architect ruling, word for word with its line number -> RULINGS_LIST.txt (the list
                          the startup file CLAUDE.md loads; the Architect: "make the start up manifest load the list").
   Exit: 0 every command OK; 1 a check found changed or added files; 2 any ERR.
   KCT subset: no include, no library, no heap, no float, no cast; syscalls read, write, open, close. */

long sys_read(long fd, char *buf, long n);
long sys_write(long fd, char *buf, long n);
long sys_open(char *path, long flags, long mode);
long sys_close(long fd);

/* Gemini's renderer, a pure wr_ library, answered from our library (kct/lib/kct_world_render.c) */
#include "kct_world_render.c"

/* ---- turn ---- */
char plo[64];
char pmk[64];
long te_n;
long te_maker[512];
long te_kind[512];
long te_x[512];
long te_y[512];
long te_w[512];
long te_h[512];
long te_zh[512];
long te_r[512];
long te_g[512];
long te_b[512];
char te_name[16384];
long te_char[512];
long tv_n;
long tvfd;
long t_turn;
long t_seen[8];
long t_depth;
char tcont[64];
char tout[1048576];
long toutlen;
char tri[65536];
long trilen;
char tposb[65536];
long tposlen;
char tfn[64];
char trec[4096];
long treclen;
char tprev[72];
char thex[72];
char te_kw[12288];
long t_px;
long t_py;
char tpass[393216];
long tpl[8];
long t_quiet;

/* ---- shared ---- */
char ln[8192];
char ol[1024];
long olen2;
long logfd;
char hexd[17];
long crct[256];

/* ---- console (the Shakti clone) ---- */
char cin[65536];
long cinlen;
char av[128];
long ac;

/* ---- sha-256 ---- */
long kk[64];
long hh[8];
long ww[64];
char blk[64];
long blen;
long total;

/* ---- zip ---- */
char zin[1048576];
long zlen;
char zin2[1048576];
char zout[1048576];
char pth[8192];
long zrep;
long nfiles;
long nnested;
char *isrc;
long ipos;
long iend;
long bitbuf;
long bitcnt;
char *odst;
long olen;
long ocap;
long ierr;
long tcnt[48];
long tsym[960];
long lens[320];
long offs[16];
long lbase[29];
long lext[29];
long dbase[30];
long dext[30];
long clord[19];

/* ---- manifest check ---- */
char mf[1048576];
long mflen;
long p_off[16384];
long h_off[16384];
long nent;
long ord[16384];
char mg[1040000];
long mst[16384];
char mo[1048576];
long molen;
char fbuf[65536];
long f_size;
long f_last;
long f_nul;
long mrep;
long c_same;
long c_changed;
long c_added;
long c_missing;
long c_empty;
long c_nonl;
char mhex[72];

/* ---- copy ---- */
char cpath[8192];
char cbuf[1048576];
char dbuf[1048576];
long crep;
long cadd;
long cp_matched;
long cp_copied;
long cp_same;
long cp_stop;
long cp_held;
char *cp_why;
char hold[65536];
long holdlen;

/* ---- rulings ---- */
char lbuf[16384];
long rl_total;
long rl_sel;

/* ---- passed, folders, ours, tally ---- */
long ps_lines;
long ps_passed;
char lastf[8192];
long fo_n;
long ou_n;
long ta_files;
long ta_pass;
long ta_ref;

long rotr(long x, long n)
{
    return ((x >> n) | (x << (32 - n))) & 0xffffffff;
}

long k_init()
{
    kk[0] = 0x428a2f98; kk[1] = 0x71374491; kk[2] = 0xb5c0fbcf; kk[3] = 0xe9b5dba5;
    kk[4] = 0x3956c25b; kk[5] = 0x59f111f1; kk[6] = 0x923f82a4; kk[7] = 0xab1c5ed5;
    kk[8] = 0xd807aa98; kk[9] = 0x12835b01; kk[10] = 0x243185be; kk[11] = 0x550c7dc3;
    kk[12] = 0x72be5d74; kk[13] = 0x80deb1fe; kk[14] = 0x9bdc06a7; kk[15] = 0xc19bf174;
    kk[16] = 0xe49b69c1; kk[17] = 0xefbe4786; kk[18] = 0x0fc19dc6; kk[19] = 0x240ca1cc;
    kk[20] = 0x2de92c6f; kk[21] = 0x4a7484aa; kk[22] = 0x5cb0a9dc; kk[23] = 0x76f988da;
    kk[24] = 0x983e5152; kk[25] = 0xa831c66d; kk[26] = 0xb00327c8; kk[27] = 0xbf597fc7;
    kk[28] = 0xc6e00bf3; kk[29] = 0xd5a79147; kk[30] = 0x06ca6351; kk[31] = 0x14292967;
    kk[32] = 0x27b70a85; kk[33] = 0x2e1b2138; kk[34] = 0x4d2c6dfc; kk[35] = 0x53380d13;
    kk[36] = 0x650a7354; kk[37] = 0x766a0abb; kk[38] = 0x81c2c92e; kk[39] = 0x92722c85;
    kk[40] = 0xa2bfe8a1; kk[41] = 0xa81a664b; kk[42] = 0xc24b8b70; kk[43] = 0xc76c51a3;
    kk[44] = 0xd192e819; kk[45] = 0xd6990624; kk[46] = 0xf40e3585; kk[47] = 0x106aa070;
    kk[48] = 0x19a4c116; kk[49] = 0x1e376c08; kk[50] = 0x2748774c; kk[51] = 0x34b0bcb5;
    kk[52] = 0x391c0cb3; kk[53] = 0x4ed8aa4a; kk[54] = 0x5b9cca4f; kk[55] = 0x682e6ff3;
    kk[56] = 0x748f82ee; kk[57] = 0x78a5636f; kk[58] = 0x84c87814; kk[59] = 0x8cc70208;
    kk[60] = 0x90befffa; kk[61] = 0xa4506ceb; kk[62] = 0xbef9a3f7; kk[63] = 0xc67178f2;
    hexd[0] = '0'; hexd[1] = '1'; hexd[2] = '2'; hexd[3] = '3'; hexd[4] = '4'; hexd[5] = '5'; hexd[6] = '6';
    hexd[7] = '7'; hexd[8] = '8'; hexd[9] = '9'; hexd[10] = 'a'; hexd[11] = 'b'; hexd[12] = 'c'; hexd[13] = 'd';
    hexd[14] = 'e'; hexd[15] = 'f';
    return 0;
}

long sha_init()
{
    hh[0] = 0x6a09e667; hh[1] = 0xbb67ae85; hh[2] = 0x3c6ef372; hh[3] = 0xa54ff53a;
    hh[4] = 0x510e527f; hh[5] = 0x9b05688c; hh[6] = 0x1f83d9ab; hh[7] = 0x5be0cd19;
    blen = 0;
    total = 0;
    return 0;
}

long sha_block()
{
    long i;
    long a;
    long b;
    long c;
    long d;
    long e;
    long f;
    long g;
    long h;
    long t1;
    long t2;
    long s0;
    long s1;
    i = 0;
    while (i < 16) {
        ww[i] = ((blk[i * 4] & 255) << 24) | ((blk[i * 4 + 1] & 255) << 16) | ((blk[i * 4 + 2] & 255) << 8) | (blk[i * 4 + 3] & 255);
        i++;
    }
    while (i < 64) {
        s0 = rotr(ww[i - 15], 7) ^ rotr(ww[i - 15], 18) ^ (ww[i - 15] >> 3);
        s1 = rotr(ww[i - 2], 17) ^ rotr(ww[i - 2], 19) ^ (ww[i - 2] >> 10);
        ww[i] = (ww[i - 16] + s0 + ww[i - 7] + s1) & 0xffffffff;
        i++;
    }
    a = hh[0];
    b = hh[1];
    c = hh[2];
    d = hh[3];
    e = hh[4];
    f = hh[5];
    g = hh[6];
    h = hh[7];
    i = 0;
    while (i < 64) {
        s1 = rotr(e, 6) ^ rotr(e, 11) ^ rotr(e, 25);
        t1 = (h + s1 + ((e & f) ^ ((0xffffffff - e) & g)) + kk[i] + ww[i]) & 0xffffffff;
        s0 = rotr(a, 2) ^ rotr(a, 13) ^ rotr(a, 22);
        t2 = (s0 + ((a & b) ^ (a & c) ^ (b & c))) & 0xffffffff;
        h = g;
        g = f;
        f = e;
        e = (d + t1) & 0xffffffff;
        d = c;
        c = b;
        b = a;
        a = (t1 + t2) & 0xffffffff;
        i++;
    }
    hh[0] = (hh[0] + a) & 0xffffffff;
    hh[1] = (hh[1] + b) & 0xffffffff;
    hh[2] = (hh[2] + c) & 0xffffffff;
    hh[3] = (hh[3] + d) & 0xffffffff;
    hh[4] = (hh[4] + e) & 0xffffffff;
    hh[5] = (hh[5] + f) & 0xffffffff;
    hh[6] = (hh[6] + g) & 0xffffffff;
    hh[7] = (hh[7] + h) & 0xffffffff;
    return 0;
}

long sha_feed(char *p, long n)
{
    long i;
    i = 0;
    while (i < n) {
        blk[blen] = p[i];
        blen++;
        if (blen == 64) {
            sha_block();
            blen = 0;
        }
        i++;
    }
    total += n;
    return 0;
}

long sha_pad_byte(long v)
{
    blk[blen] = v;
    blen++;
    if (blen == 64) {
        sha_block();
        blen = 0;
    }
    return 0;
}

long sha_final(char *dst)
{
    long bits;
    long i;
    long j;
    bits = total * 8;
    sha_pad_byte(128);
    while (blen != 56) sha_pad_byte(0);
    i = 56;
    while (i >= 0) {
        sha_pad_byte((bits >> i) & 255);
        i -= 8;
    }
    i = 0;
    while (i < 8) {
        j = 0;
        while (j < 8) {
            dst[i * 8 + j] = hexd[(hh[i] >> (28 - 4 * j)) & 15];
            j++;
        }
        i++;
    }
    return 0;
}

long put_str(char *dst, long at, char *s)
{
    long i;
    i = 0;
    while (s[i] != 0) {
        dst[at] = s[i];
        at++;
        i++;
    }
    return at;
}

long put_num(char *dst, long at, long v)
{
    char tmp[24];
    long n;
    n = 0;
    if (v == 0) {
        tmp[0] = '0';
        n = 1;
    }
    while (v > 0) {
        tmp[n] = '0' + v % 10;
        v = v / 10;
        n++;
    }
    while (n > 0) {
        n--;
        dst[at] = tmp[n];
        at++;
    }
    return at;
}

long tables_init()
{
    long n;
    long c;
    long k;
    n = 0;
    while (n < 256) {
        c = n;
        k = 0;
        while (k < 8) {
            if (c & 1) c = 0xedb88320 ^ (c >> 1);
            else c = c >> 1;
            k++;
        }
        crct[n] = c;
        n++;
    }
    lbase[0] = 3; lbase[1] = 4; lbase[2] = 5; lbase[3] = 6; lbase[4] = 7; lbase[5] = 8; lbase[6] = 9; lbase[7] = 10;
    lbase[8] = 11; lbase[9] = 13; lbase[10] = 15; lbase[11] = 17; lbase[12] = 19; lbase[13] = 23; lbase[14] = 27;
    lbase[15] = 31; lbase[16] = 35; lbase[17] = 43; lbase[18] = 51; lbase[19] = 59; lbase[20] = 67; lbase[21] = 83;
    lbase[22] = 99; lbase[23] = 115; lbase[24] = 131; lbase[25] = 163; lbase[26] = 195; lbase[27] = 227; lbase[28] = 258;
    lext[0] = 0; lext[1] = 0; lext[2] = 0; lext[3] = 0; lext[4] = 0; lext[5] = 0; lext[6] = 0; lext[7] = 0;
    lext[8] = 1; lext[9] = 1; lext[10] = 1; lext[11] = 1; lext[12] = 2; lext[13] = 2; lext[14] = 2; lext[15] = 2;
    lext[16] = 3; lext[17] = 3; lext[18] = 3; lext[19] = 3; lext[20] = 4; lext[21] = 4; lext[22] = 4; lext[23] = 4;
    lext[24] = 5; lext[25] = 5; lext[26] = 5; lext[27] = 5; lext[28] = 0;
    dbase[0] = 1; dbase[1] = 2; dbase[2] = 3; dbase[3] = 4; dbase[4] = 5; dbase[5] = 7; dbase[6] = 9; dbase[7] = 13;
    dbase[8] = 17; dbase[9] = 25; dbase[10] = 33; dbase[11] = 49; dbase[12] = 65; dbase[13] = 97; dbase[14] = 129;
    dbase[15] = 193; dbase[16] = 257; dbase[17] = 385; dbase[18] = 513; dbase[19] = 769; dbase[20] = 1025;
    dbase[21] = 1537; dbase[22] = 2049; dbase[23] = 3073; dbase[24] = 4097; dbase[25] = 6145; dbase[26] = 8193;
    dbase[27] = 12289; dbase[28] = 16385; dbase[29] = 24577;
    dext[0] = 0; dext[1] = 0; dext[2] = 0; dext[3] = 0; dext[4] = 1; dext[5] = 1; dext[6] = 2; dext[7] = 2;
    dext[8] = 3; dext[9] = 3; dext[10] = 4; dext[11] = 4; dext[12] = 5; dext[13] = 5; dext[14] = 6; dext[15] = 6;
    dext[16] = 7; dext[17] = 7; dext[18] = 8; dext[19] = 8; dext[20] = 9; dext[21] = 9; dext[22] = 10; dext[23] = 10;
    dext[24] = 11; dext[25] = 11; dext[26] = 12; dext[27] = 12; dext[28] = 13; dext[29] = 13;
    clord[0] = 16; clord[1] = 17; clord[2] = 18; clord[3] = 0; clord[4] = 8; clord[5] = 7; clord[6] = 9;
    clord[7] = 6; clord[8] = 10; clord[9] = 5; clord[10] = 11; clord[11] = 4; clord[12] = 12; clord[13] = 3;
    clord[14] = 13; clord[15] = 2; clord[16] = 14; clord[17] = 1; clord[18] = 15;
    return 0;
}

long crc32(char *b, long n)
{
    long c;
    long i;
    c = 0xffffffff;
    i = 0;
    while (i < n) {
        c = crct[(c ^ b[i]) & 255] ^ (c >> 8);
        i++;
    }
    return c ^ 0xffffffff;
}

long rd16(char *b, long p)
{
    return (b[p] & 255) | ((b[p + 1] & 255) << 8);
}

long rd32(char *b, long p)
{
    return rd16(b, p) | (rd16(b, p + 2) << 16);
}

/* read a whole file into dst (room cap); its length, or -1 */
long read_file(char *path, char *dst, long cap)
{
    long fd;
    long n;
    long r;
    fd = sys_open(path, 0, 0);
    if (fd < 0) return -1;
    n = 0;
    r = sys_read(fd, dst, cap);
    while (r > 0) {
        n += r;
        if (n >= cap) {
            sys_close(fd);
            return -1;
        }
        r = sys_read(fd, dst + n, cap - n);
    }
    sys_close(fd);
    if (r < 0) return -1;
    return n;
}

/* ================= inflate (RFC 1951) ================= */

long bits(long need)
{
    long v;
    while (bitcnt < need) {
        if (ipos >= iend) {
            ierr = 1;
            return 0;
        }
        bitbuf = bitbuf | ((isrc[ipos] & 255) << bitcnt);
        ipos++;
        bitcnt += 8;
    }
    v = bitbuf & ((1 << need) - 1);
    bitbuf = bitbuf >> need;
    bitcnt -= need;
    return v;
}

long construct(long t, long base, long n)
{
    long len;
    long sym;
    long left;
    long x;
    len = 0;
    while (len < 16) {
        tcnt[t * 16 + len] = 0;
        len++;
    }
    sym = 0;
    while (sym < n) {
        x = t * 16 + lens[base + sym];
        tcnt[x] = tcnt[x] + 1;
        sym++;
    }
    if (tcnt[t * 16] == n) return 0;
    left = 1;
    len = 1;
    while (len < 16) {
        left = left << 1;
        left = left - tcnt[t * 16 + len];
        if (left < 0) return left;
        len++;
    }
    offs[1] = 0;
    len = 1;
    while (len < 15) {
        offs[len + 1] = offs[len] + tcnt[t * 16 + len];
        len++;
    }
    sym = 0;
    while (sym < n) {
        x = lens[base + sym];
        if (x != 0) {
            tsym[t * 320 + offs[x]] = sym;
            offs[x] = offs[x] + 1;
        }
        sym++;
    }
    return left;
}

long decode(long t)
{
    long code;
    long first;
    long index;
    long len;
    long count;
    code = 0;
    first = 0;
    index = 0;
    len = 1;
    while (len <= 15) {
        code = code | bits(1);
        if (ierr) return -1;
        count = tcnt[t * 16 + len];
        if (code - count < first) return tsym[t * 320 + index + (code - first)];
        index = index + count;
        first = first + count;
        first = first << 1;
        code = code << 1;
        len++;
    }
    ierr = 1;
    return -1;
}

long codes()
{
    long sym;
    long len;
    long dist;
    long k;
    while (1) {
        sym = decode(0);
        if (ierr) return -1;
        if (sym < 256) {
            if (olen >= ocap) {
                ierr = 1;
                return -1;
            }
            odst[olen] = sym;
            olen++;
        } else if (sym == 256) {
            return 0;
        } else {
            sym = sym - 257;
            if (sym >= 29) {
                ierr = 1;
                return -1;
            }
            len = lbase[sym] + bits(lext[sym]);
            sym = decode(1);
            if (ierr || sym < 0 || sym >= 30) {
                ierr = 1;
                return -1;
            }
            dist = dbase[sym] + bits(dext[sym]);
            if (ierr || dist > olen || olen + len > ocap) {
                ierr = 1;
                return -1;
            }
            k = 0;
            while (k < len) {
                odst[olen] = odst[olen - dist];
                olen++;
                k++;
            }
        }
    }
    return 0;
}

long fixed_block()
{
    long s;
    s = 0;
    while (s < 144) {
        lens[s] = 8;
        s++;
    }
    while (s < 256) {
        lens[s] = 9;
        s++;
    }
    while (s < 280) {
        lens[s] = 7;
        s++;
    }
    while (s < 288) {
        lens[s] = 8;
        s++;
    }
    construct(0, 0, 288);
    s = 0;
    while (s < 30) {
        lens[s] = 5;
        s++;
    }
    construct(1, 0, 30);
    return codes();
}

long dynamic_block()
{
    long nlen;
    long ndist;
    long ncode;
    long idx;
    long sym;
    long len;
    long rep;
    long err;
    nlen = bits(5) + 257;
    ndist = bits(5) + 1;
    ncode = bits(4) + 4;
    if (ierr || nlen > 286 || ndist > 30) {
        ierr = 1;
        return -1;
    }
    idx = 0;
    while (idx < ncode) {
        lens[clord[idx]] = bits(3);
        idx++;
    }
    while (idx < 19) {
        lens[clord[idx]] = 0;
        idx++;
    }
    if (ierr || construct(2, 0, 19) != 0) {
        ierr = 1;
        return -1;
    }
    idx = 0;
    while (idx < nlen + ndist) {
        sym = decode(2);
        if (ierr || sym < 0) {
            ierr = 1;
            return -1;
        }
        if (sym < 16) {
            lens[idx] = sym;
            idx++;
        } else {
            len = 0;
            if (sym == 16) {
                if (idx == 0) {
                    ierr = 1;
                    return -1;
                }
                len = lens[idx - 1];
                rep = 3 + bits(2);
            } else if (sym == 17) {
                rep = 3 + bits(3);
            } else {
                rep = 11 + bits(7);
            }
            if (ierr || idx + rep > nlen + ndist) {
                ierr = 1;
                return -1;
            }
            while (rep > 0) {
                lens[idx] = len;
                idx++;
                rep--;
            }
        }
    }
    if (lens[256] == 0) {
        ierr = 1;
        return -1;
    }
    err = construct(0, 0, nlen);
    if (err < 0 || (err > 0 && nlen - tcnt[0] != 1)) {
        ierr = 1;
        return -1;
    }
    err = construct(1, nlen, ndist);
    if (err < 0 || (err > 0 && ndist - tcnt[16] != 1)) {
        ierr = 1;
        return -1;
    }
    return codes();
}

long inflate_mem(char *src, long start, long end, char *dst, long cap)
{
    long last;
    long type;
    long n;
    long nn;
    long k;
    isrc = src;
    ipos = start;
    iend = end;
    bitbuf = 0;
    bitcnt = 0;
    odst = dst;
    olen = 0;
    ocap = cap;
    ierr = 0;
    last = 0;
    while (last == 0) {
        last = bits(1);
        type = bits(2);
        if (ierr) return -1;
        if (type == 0) {
            bitbuf = 0;
            bitcnt = 0;
            if (ipos + 4 > iend) return -1;
            n = rd16(isrc, ipos);
            nn = rd16(isrc, ipos + 2);
            ipos += 4;
            if (n != (nn ^ 0xffff)) return -1;
            if (ipos + n > iend || olen + n > ocap) return -1;
            k = 0;
            while (k < n) {
                odst[olen] = isrc[ipos];
                olen++;
                ipos++;
                k++;
            }
        } else if (type == 1) {
            if (fixed_block() < 0) return -1;
        } else if (type == 2) {
            if (dynamic_block() < 0) return -1;
        } else {
            return -1;
        }
        if (ierr) return -1;
    }
    return olen;
}

/* ================= zip ================= */

long zmember(char *z, long zl, long cd, char *dst, long cap)
{
    long method;
    long crc;
    long csize;
    long usize;
    long lho;
    long data;
    long n;
    long k;
    method = rd16(z, cd + 10);
    crc = rd32(z, cd + 16);
    csize = rd32(z, cd + 20);
    usize = rd32(z, cd + 24);
    lho = rd32(z, cd + 42);
    if (usize > cap || csize > zl || lho + 30 > zl) return -1;
    if (rd32(z, lho) != 0x04034b50) return -1;
    data = lho + 30 + rd16(z, lho + 26) + rd16(z, lho + 28);
    if (data + csize > zl) return -1;
    if (method == 0) {
        if (csize != usize) return -1;
        k = 0;
        while (k < csize) {
            dst[k] = z[data + k];
            k++;
        }
        n = csize;
    } else if (method == 8) {
        n = inflate_mem(z, data, data + csize, dst, cap);
    } else {
        return -1;
    }
    if (n != usize) return -1;
    if (crc32(dst, n) != crc) return -1;
    return n;
}

long zeocd(char *z, long zl)
{
    long p;
    long low;
    p = zl - 22;
    low = zl - 22 - 65535;
    if (low < 0) low = 0;
    while (p >= low) {
        if (rd32(z, p) == 0x06054b50) return p;
        p--;
    }
    return -1;
}

long zline(char *content, long n, long plen)
{
    long o;
    long i;
    sha_init();
    sha_feed(content, n);
    sha_final(ln);
    ln[64] = 32;
    ln[65] = 32;
    o = 66;
    i = 0;
    while (i < plen) {
        ln[o] = pth[i];
        o++;
        i++;
    }
    ln[o] = 10;
    o++;
    sys_write(zrep, ln, o);
    nfiles++;
    return 0;
}

long zwalk(char *z, long zl, long depth, long pre)
{
    long e;
    long cd;
    long count;
    long i;
    long nlen;
    long n;
    long len2;
    e = zeocd(z, zl);
    if (e < 0) return -1;
    count = rd16(z, e + 10);
    cd = rd32(z, e + 16);
    i = 0;
    while (i < count) {
        if (cd + 46 > zl || rd32(z, cd) != 0x02014b50) return -1;
        nlen = rd16(z, cd + 28);
        if (cd + 46 + nlen > zl || pre + nlen + 2 > 8000) return -1;
        n = 0;
        while (n < nlen) {
            pth[pre + n] = z[cd + 46 + n];
            n++;
        }
        if (nlen > 0 && pth[pre + nlen - 1] != '/') {
            if (depth == 0 && nlen > 4 && pth[pre + nlen - 4] == '.' && pth[pre + nlen - 3] == 'z' && pth[pre + nlen - 2] == 'i'
                && pth[pre + nlen - 1] == 'p') {
                len2 = zmember(z, zl, cd, zin2, 1000000);
                if (len2 < 0) return -1;
                if (len2 >= 4 && rd32(zin2, 0) == 0x04034b50) {
                    nnested++;
                    pth[pre + nlen] = '/';
                    if (zwalk(zin2, len2, 1, pre + nlen + 1) < 0) return -1;
                } else {
                    zline(zin2, len2, pre + nlen);
                }
            } else {
                n = zmember(z, zl, cd, zout, 1000000);
                if (n < 0) return -1;
                zline(zout, n, pre + nlen);
            }
        }
        cd = cd + 46 + nlen + rd16(z, cd + 30) + rd16(z, cd + 32);
        i++;
    }
    return 0;
}

/* zip <file>: 0 OK, 8 not found or too big, 7 not a zip or a member refused */
long cmd_zip(char *path)
{
    long r;
    zlen = read_file(path, zin, 1000000);
    if (zlen < 0) return 8;
    zrep = sys_open("ZIP_LIST.sha256", 577, 420);
    if (zrep < 0) return 8;
    nfiles = 0;
    nnested = 0;
    r = zwalk(zin, zlen, 0, 0);
    sys_close(zrep);
    if (r < 0) return 7;
    return 0;
}

/* ================= manifest check ================= */

long hash_file(char *path, char *dst)
{
    long fd;
    long r;
    long i;
    fd = sys_open(path, 0, 0);
    if (fd < 0) return -1;
    sha_init();
    f_size = 0;
    f_last = -1;
    f_nul = 0;
    r = sys_read(fd, fbuf, 65536);
    while (r > 0) {
        i = 0;
        while (i < r) {
            if (fbuf[i] == 0) f_nul = 1;
            i++;
        }
        sha_feed(fbuf, r);
        f_size += r;
        f_last = fbuf[r - 1] & 255;
        r = sys_read(fd, fbuf, 65536);
    }
    sys_close(fd);
    if (r < 0) return -1;
    sha_final(dst);
    return 0;
}

long mreport(char *word, long num, long e)
{
    long o;
    o = put_str(ln, 0, word);
    ln[o] = 32;
    o++;
    if (num >= 0) {
        o = put_num(ln, o, num);
        ln[o] = 32;
        o++;
    }
    o = put_str(ln, o, mf + p_off[e]);
    ln[o] = 10;
    o++;
    sys_write(mrep, ln, o);
    return 0;
}

long pcmp(long x, long y)
{
    long a;
    long b;
    while (1) {
        a = mf[x] & 255;
        b = mf[y] & 255;
        if (a != b) return a - b;
        if (a == 0) return 0;
        x++;
        y++;
    }
    return 0;
}

long is_hex(long c)
{
    if (c >= '0' && c <= '9') return 1;
    if (c >= 'a' && c <= 'f') return 1;
    return 0;
}

/* read a manifest into mf and index its lines: 0 ok, 7 a bad line or too many, 8 not found or too big */
long mparse(char *path)
{
    long i;
    long j;
    mflen = read_file(path, mf, 1000000);
    if (mflen < 0) return 8;
    nent = 0;
    i = 0;
    while (i < mflen) {
        if (nent >= 16000) return 7;
        j = 0;
        while (j < 64) {
            if (i + j >= mflen || is_hex(mf[i + j] & 255) == 0) return 7;
            j++;
        }
        if (i + 66 >= mflen || mf[i + 64] != 32 || mf[i + 65] != 32) return 7;
        h_off[nent] = i;
        p_off[nent] = i + 66;
        i = i + 66;
        while (i < mflen && mf[i] != 10) i++;
        if (i >= mflen) return 7;
        mf[i] = 0;
        i++;
        nent++;
    }
    return 0;
}

/* check <manifest>: 0 all the same, 1 changed or added (resealed if asked), 2 a file missing, 7 bad manifest, 8 not found */
long cmd_check(char *path)
{
    long r;
    long i;
    long j;
    long e;
    long fd;
    long update;
    long code;
    long o;
    long t;
    long diff;
    r = mparse(path);
    if (r != 0) return r;
    update = 0;
    fd = sys_open("MANIFEST_ADD.txt", 0, 0);
    if (fd >= 0) {
        i = mflen + 1;
        r = sys_read(fd, mf + i, 1048000 - i);
        while (r > 0) {
            i += r;
            if (i >= 1048000) {
                sys_close(fd);
                return 7;
            }
            r = sys_read(fd, mf + i, 1048000 - i);
        }
        sys_close(fd);
        if (r < 0) return 7;
        j = mflen + 1;
        if (i - j >= 7 && mf[j] == 'R' && mf[j + 1] == 'E' && mf[j + 2] == 'S' && mf[j + 3] == 'E' && mf[j + 4] == 'A'
            && mf[j + 5] == 'L' && mf[j + 6] == 10) {
            update = 1;
            j = j + 7;
        } else {
            j = i;
        }
        while (j < i) {
            if (mf[j] == 10) {
                j++;
            } else {
                if (nent >= 16000) return 7;
                h_off[nent] = -1;
                p_off[nent] = j;
                while (j < i && mf[j] != 10) j++;
                mf[j] = 0;
                j++;
                nent++;
            }
        }
    }
    mrep = sys_open("KCT_MANIFEST_REPORT.txt", 577, 420);
    if (mrep < 0) return 8;
    c_same = 0;
    c_changed = 0;
    c_added = 0;
    c_missing = 0;
    c_empty = 0;
    c_nonl = 0;
    e = 0;
    while (e < nent) {
        if (hash_file(mf + p_off[e], mg + e * 65) < 0) {
            mst[e] = 3;
            c_missing++;
            mreport("MISSING", -1, e);
        } else {
            mg[e * 65 + 64] = 0;
            if (h_off[e] < 0) {
                mst[e] = 2;
                c_added++;
                mreport("ADDED", -1, e);
            } else {
                diff = 0;
                j = 0;
                while (j < 64) {
                    if (mf[h_off[e] + j] != mg[e * 65 + j]) diff = 1;
                    j++;
                }
                if (diff) {
                    mst[e] = 1;
                    c_changed++;
                    mreport("CHANGED", -1, e);
                } else {
                    mst[e] = 0;
                    c_same++;
                }
            }
            if (f_size == 0) {
                c_empty++;
                mreport("EMPTY", 0, e);
            } else if (f_nul == 0 && f_last != 10) {
                c_nonl++;
                mreport("TEXT_NO_FINAL_NEWLINE", f_size, e);
            }
        }
        e++;
    }
    o = put_str(ln, 0, "TOTALS files ");
    o = put_num(ln, o, nent);
    o = put_str(ln, o, " same ");
    o = put_num(ln, o, c_same);
    o = put_str(ln, o, " changed ");
    o = put_num(ln, o, c_changed);
    o = put_str(ln, o, " added ");
    o = put_num(ln, o, c_added);
    o = put_str(ln, o, " missing ");
    o = put_num(ln, o, c_missing);
    o = put_str(ln, o, " empty ");
    o = put_num(ln, o, c_empty);
    o = put_str(ln, o, " text_no_final_newline ");
    o = put_num(ln, o, c_nonl);
    ln[o] = 10;
    o++;
    sys_write(mrep, ln, o);
    sys_close(mrep);
    code = 0;
    if (c_changed > 0 || c_added > 0) code = 1;
    if (c_missing > 0) code = 2;
    mhex[0] = 0;
    if (update && c_missing == 0) {
        i = 0;
        while (i < nent) {
            ord[i] = i;
            i++;
        }
        i = 1;
        while (i < nent) {
            t = ord[i];
            j = i - 1;
            while (j >= 0 && pcmp(p_off[ord[j]], p_off[t]) > 0) {
                ord[j + 1] = ord[j];
                j--;
            }
            ord[j + 1] = t;
            if (j >= 0 && pcmp(p_off[ord[j]], p_off[t]) == 0) return 7;
            i++;
        }
        molen = 0;
        i = 0;
        while (i < nent) {
            e = ord[i];
            j = 0;
            while (j < 64) {
                mo[molen] = mg[e * 65 + j];
                molen++;
                j++;
            }
            mo[molen] = 32;
            molen++;
            mo[molen] = 32;
            molen++;
            molen = put_str(mo, molen, mf + p_off[e]);
            mo[molen] = 10;
            molen++;
            if (molen > 1044000) return 7;
            i++;
        }
        fd = sys_open(path, 577, 420);
        if (fd < 0) return 8;
        i = 0;
        while (i < molen) {
            r = sys_write(fd, mo + i, molen - i);
            if (r <= 0) return 8;
            i += r;
        }
        sys_close(fd);
        fd = sys_open("MANIFEST_ADD.txt", 577, 420);
        if (fd >= 0) sys_close(fd);
        sha_init();
        sha_feed(mo, molen);
        sha_final(mhex);
        mhex[64] = 0;
    }
    return code;
}

/* ================= copy: a manifest's files from one folder into another, whole and checked ================= */

long starts_with(long off, char *pre)
{
    long i;
    i = 0;
    while (pre[i] != 0) {
        if (mf[off + i] != pre[i]) return 0;
        i++;
    }
    return i;
}

long same_bytes(char *a, char *b, long n)
{
    long i;
    i = 0;
    while (i < n) {
        if (a[i] != b[i]) return 0;
        i++;
    }
    return 1;
}

/* the destination of entry e (to + the rest of its path after the from part) into cpath; its length, or -1 */
long cp_dest(long e, long flen, char *to)
{
    long o;
    long i;
    o = put_str(cpath, 0, to);
    i = p_off[e] + flen;
    while (mf[i] != 0) {
        if (o >= 8000) return -1;
        cpath[o] = mf[i];
        o++;
        i++;
    }
    cpath[o] = 0;
    return o;
}

/* does the folder of cpath exist? 1 yes, 0 no */
long dir_ok(long n)
{
    long i;
    long fd;
    i = n - 1;
    while (i >= 0 && cpath[i] != '/') i--;
    if (i < 0) return 1;
    cpath[i] = 0;
    fd = sys_open(cpath, 0, 0);
    cpath[i] = '/';
    if (fd < 0) return 0;
    sys_close(fd);
    return 1;
}

/* is the manifest path at mf[off] named, whole, on a line of COPY_HOLD.txt? 1 yes, 0 no */
long is_held(long off)
{
    long i;
    long k;
    i = 0;
    while (i < holdlen) {
        k = 0;
        while (i + k < holdlen && hold[i + k] != 10 && mf[off + k] == hold[i + k]) k++;
        if ((i + k >= holdlen || hold[i + k] == 10) && mf[off + k] == 0 && k > 0) return 1;
        while (i < holdlen && hold[i] != 10) i++;
        i++;
    }
    return 0;
}

long cline(char *word, char *path)
{
    long o;
    o = put_str(ln, 0, word);
    ln[o] = 32;
    o++;
    o = put_str(ln, o, path);
    ln[o] = 10;
    o++;
    sys_write(crep, ln, o);
    return 0;
}

/* copy <manifest> <from> <to>: every manifest path that begins with <from> is copied to <to> + the rest of its path.
   Pass 1 checks every one (the source matches its manifest fingerprint; a file already at the destination is the same
   bytes, or it is a CONFLICT; the destination folder exists) and stops at the first problem, having written nothing.
   Pass 2 writes each new file (never over an existing one), reads it back and compares it byte for byte. Writes
   COPY_REPORT.txt, and MANIFEST_ADD.txt ("RESEAL", then each copied destination path) for the next check to reseal. */
long cmd_copy(char *man, char *from, char *to)
{
    long r;
    long e;
    long flen;
    long n;
    long m;
    long k;
    long fd;
    long pass;
    long dl;
    long o;
    char sh[72];
    r = mparse(man);
    if (r != 0) return r;
    holdlen = read_file("COPY_HOLD.txt", hold, 65000);
    if (holdlen < 0) holdlen = 0;
    crep = sys_open("COPY_REPORT.txt", 577, 420);
    if (crep < 0) return 8;
    cp_matched = 0;
    cp_copied = 0;
    cp_same = 0;
    cp_held = 0;
    cp_stop = 0;
    cp_why = "";
    pass = 1;
    while (pass <= 2 && cp_stop == 0) {
        if (pass == 2) {
            cadd = sys_open("MANIFEST_ADD.txt", 577, 420);
            if (cadd < 0) {
                cp_stop = 8;
                cp_why = "MANIFEST_ADD.txt could not be written";
            } else {
                sys_write(cadd, "RESEAL\n", 7);
            }
        }
        e = 0;
        while (e < nent && cp_stop == 0) {
            flen = starts_with(p_off[e], from);
            if (flen > 0 && is_held(p_off[e])) {
                if (pass == 1) cp_matched++;
                if (pass == 2) {
                    cp_held++;
                    cline("HELD", mf + p_off[e]);
                }
            } else if (flen > 0) {
                if (pass == 1) cp_matched++;
                dl = cp_dest(e, flen, to);
                n = read_file(mf + p_off[e], cbuf, 1048000);
                if (dl < 0) {
                    cp_stop = 7;
                    cp_why = "PATH_TOO_LONG";
                    cline(cp_why, mf + p_off[e]);
                } else if (n < 0) {
                    cp_stop = 8;
                    cp_why = "SOURCE_UNREADABLE_OR_OVER_1MB";
                    cline(cp_why, mf + p_off[e]);
                } else {
                    sha_init();
                    sha_feed(cbuf, n);
                    sha_final(sh);
                    m = read_file(cpath, dbuf, 1048000);
                    if (same_bytes(sh, mf + h_off[e], 64) == 0) {
                        cp_stop = 9;
                        cp_why = "SOURCE_CHANGED";
                        cline(cp_why, mf + p_off[e]);
                    } else if (m >= 0) {
                        if (m == n && same_bytes(cbuf, dbuf, n)) {
                            if (pass == 2) {
                                cp_same++;
                                cline("SAME", cpath);
                            }
                        } else {
                            cp_stop = 10;
                            cp_why = "CONFLICT";
                            cline(cp_why, cpath);
                        }
                    } else if (pass == 1) {
                        if (dir_ok(dl) == 0) {
                            cp_stop = 11;
                            cp_why = "NO_FOLDER";
                            cline(cp_why, cpath);
                        }
                    } else {
                        fd = sys_open(cpath, 193, 420);
                        if (fd < 0) {
                            cp_stop = 12;
                            cp_why = "CANNOT_WRITE";
                            cline(cp_why, cpath);
                        } else {
                            k = 0;
                            while (k < n && cp_stop == 0) {
                                r = sys_write(fd, cbuf + k, n - k);
                                if (r <= 0) cp_stop = 12;
                                else k += r;
                            }
                            sys_close(fd);
                            m = read_file(cpath, dbuf, 1048000);
                            if (cp_stop != 0 || m != n || same_bytes(cbuf, dbuf, n) == 0) {
                                cp_stop = 12;
                                cp_why = "WRITE_MISMATCH";
                                cline(cp_why, cpath);
                            } else {
                                cp_copied++;
                                cline("COPIED", cpath);
                                o = put_str(ln, 0, cpath);
                                ln[o] = 10;
                                o++;
                                sys_write(cadd, ln, o);
                            }
                        }
                    }
                }
            }
            e++;
        }
        if (pass == 2 && cadd >= 0) sys_close(cadd);
        pass++;
    }
    o = put_str(ln, 0, "TOTALS matched ");
    o = put_num(ln, o, cp_matched);
    o = put_str(ln, o, " copied ");
    o = put_num(ln, o, cp_copied);
    o = put_str(ln, o, " same ");
    o = put_num(ln, o, cp_same);
    o = put_str(ln, o, " held ");
    o = put_num(ln, o, cp_held);
    o = put_str(ln, o, " stopped ");
    o = put_num(ln, o, cp_stop);
    ln[o] = 10;
    o++;
    sys_write(crep, ln, o);
    sys_close(crep);
    return cp_stop;
}

/* ================= rulings: the Architect's rulings and words, out of the chained log ================= */

long lower(long c)
{
    if (c >= 'A' && c <= 'Z') return c + 32;
    return c;
}

/* does lbuf[0..n) hold the lowercase phrase p, case ignored? */
long has_phrase(long n, char *p)
{
    long i;
    long k;
    i = 0;
    while (i < n) {
        k = 0;
        while (p[k] != 0 && i + k < n && lower(lbuf[i + k] & 255) == p[k]) k++;
        if (p[k] == 0) return 1;
        i++;
    }
    return 0;
}

/* is the line's kind - between its first " | " and the next, trailing spaces dropped - exactly w? */
long kind_is(long n, char *w)
{
    long i;
    long s;
    long e;
    long k;
    i = 0;
    while (i + 2 < n && !(lbuf[i] == ' ' && lbuf[i + 1] == '|' && lbuf[i + 2] == ' ')) i++;
    if (i + 2 >= n) return 0;
    s = i + 3;
    e = s;
    while (e + 2 < n && !(lbuf[e] == ' ' && lbuf[e + 1] == '|' && lbuf[e + 2] == ' ')) e++;
    if (e + 2 >= n) return 0;
    while (e > s && lbuf[e - 1] == ' ') e--;
    k = 0;
    while (w[k] != 0) {
        if (s + k >= e || lbuf[s + k] != w[k]) return 0;
        k++;
    }
    if (s + k == e) return 1;
    return 0;
}

long rl_line(long n, long lineno, long outfd)
{
    long o;
    if (kind_is(n, "ARCHITECT") || kind_is(n, "RULING") || kind_is(n, "RULES") || kind_is(n, "DECISION") || kind_is(n, "LAW")
        || has_phrase(n, "the architect:") || has_phrase(n, "architect ruled") || has_phrase(n, "ruled by the architect")) {
        o = put_str(ln, 0, "LOG ");
        o = put_num(ln, o, lineno);
        o = put_str(ln, o, " | ");
        sys_write(outfd, ln, o);
        sys_write(outfd, lbuf, n);
        sys_write(outfd, "\n", 1);
        rl_sel++;
    }
    return 0;
}

/* rulings <log>: every line of the log whose kind is ARCHITECT, RULING, RULES, DECISION or LAW, or that quotes him ruling,
   word for word with its line number -> RULINGS_LIST.txt. The log is read in pieces, so it may grow without limit. */
long cmd_rulings(char *path)
{
    long fd;
    long out;
    long r;
    long i;
    long n;
    long lineno;
    long o;
    fd = sys_open(path, 0, 0);
    if (fd < 0) return 8;
    out = sys_open("RULINGS_LIST.txt", 577, 420);
    if (out < 0) {
        sys_close(fd);
        return 8;
    }
    o = put_str(ln, 0, "THE ARCHITECT'S RULINGS AND WORDS, word for word: every line of ");
    o = put_str(ln, o, path);
    o = put_str(ln, o, " whose kind is ARCHITECT, RULING, RULES, DECISION or LAW, or that quotes him ruling (\"the Architect:\", ");
    o = put_str(ln, o, "\"Architect ruled\", \"ruled by the Architect\"). Made by kct_cshell's rulings command from the chained log; ");
    o = put_str(ln, o, "never edited by hand. LOG n = the line's number in the log. Act on these; do not re-ask what they settle.\n");
    sys_write(out, ln, o);
    rl_total = 0;
    rl_sel = 0;
    n = 0;
    lineno = 0;
    r = sys_read(fd, fbuf, 65536);
    while (r > 0) {
        i = 0;
        while (i < r) {
            if (fbuf[i] == 10) {
                lineno++;
                rl_line(n, lineno, out);
                n = 0;
            } else {
                if (n >= 16000) {
                    sys_close(fd);
                    sys_close(out);
                    return 7;
                }
                lbuf[n] = fbuf[i];
                n++;
            }
            i++;
        }
        r = sys_read(fd, fbuf, 65536);
    }
    if (n > 0) {
        lineno++;
        rl_line(n, lineno, out);
    }
    sys_close(fd);
    sys_close(out);
    rl_total = lineno;
    if (r < 0) return 8;
    return 0;
}

/* ================= passed, folders, ours, tally: the load-all pieces ================= */

/* stream the lines of a file through one handler: 1 passed, 2 tally. 0 ok, 7 a line over 16,000 bytes, 8 unreadable */
long each_line(char *path, long which, long out)
{
    long fd;
    long r;
    long i;
    long n;
    fd = sys_open(path, 0, 0);
    if (fd < 0) return 8;
    n = 0;
    r = sys_read(fd, fbuf, 65536);
    while (r > 0) {
        i = 0;
        while (i < r) {
            if (fbuf[i] == 10) {
                if (which == 1) ps_line(n, out);
                else ta_line(n, out);
                n = 0;
            } else {
                if (n >= 16000) {
                    sys_close(fd);
                    return 7;
                }
                lbuf[n] = fbuf[i];
                n++;
            }
            i++;
        }
        r = sys_read(fd, fbuf, 65536);
    }
    if (n > 0) {
        if (which == 1) ps_line(n, out);
        else ta_line(n, out);
    }
    sys_close(fd);
    if (r < 0) return 8;
    return 0;
}

/* a pour row "path kcc=A m0=B missing=X": the path is taken when the compiler passed it (kcc=0 m0=0) */
long ps_line(long n, long out)
{
    long k;
    ps_lines++;
    if (has_phrase(n, " kcc=0 m0=0 ")) {
        k = 0;
        while (k < n && lbuf[k] != ' ') k++;
        sys_write(out, lbuf, k);
        sys_write(out, "\n", 1);
        ps_passed++;
    }
    return 0;
}

/* passed <rows>: append every path the compiler passed to MANIFEST_ADD.txt (for a check to fingerprint) */
long cmd_passed(char *path)
{
    long out;
    long r;
    out = sys_open("MANIFEST_ADD.txt", 1089, 420);
    if (out < 0) return 8;
    ps_lines = 0;
    ps_passed = 0;
    r = each_line(path, 1, out);
    sys_close(out);
    return r;
}

/* folders <manifest> <from> <to>: every folder the copy to <to> needs -> FOLDERS_NEEDED.txt, one per line */
long cmd_folders(char *man, char *from, char *to)
{
    long r;
    long e;
    long flen;
    long dl;
    long i;
    long k;
    long out;
    long lastlen;
    r = mparse(man);
    if (r != 0) return r;
    out = sys_open("FOLDERS_NEEDED.txt", 577, 420);
    if (out < 0) return 8;
    fo_n = 0;
    lastlen = -1;
    e = 0;
    while (e < nent) {
        flen = starts_with(p_off[e], from);
        if (flen > 0) {
            dl = cp_dest(e, flen, to);
            if (dl < 0) {
                sys_close(out);
                return 7;
            }
            i = dl - 1;
            while (i >= 0 && cpath[i] != '/') i--;
            if (i > 0 && (i != lastlen || same_bytes(cpath, lastf, i) == 0)) {
                sys_write(out, cpath, i);
                sys_write(out, "\n", 1);
                k = 0;
                while (k < i) {
                    lastf[k] = cpath[k];
                    k++;
                }
                lastlen = i;
                fo_n++;
            }
        }
        e++;
    }
    sys_close(out);
    return 0;
}

/* ours <manifest>: the permanent list - every .c and .h under kct/lib/ and kct/gnu/ -> KCT_LOAD_LIST.txt */
long cmd_ours(char *man)
{
    long r;
    long e;
    long off;
    long n;
    long out;
    r = mparse(man);
    if (r != 0) return r;
    out = sys_open("KCT_LOAD_LIST.txt", 577, 420);
    if (out < 0) return 8;
    ou_n = 0;
    e = 0;
    while (e < nent) {
        off = p_off[e];
        if (starts_with(off, "kct/lib/") || starts_with(off, "kct/gnu/")) {
            n = 0;
            while (mf[off + n] != 0) n++;
            if (n > 2 && mf[off + n - 2] == '.' && (mf[off + n - 1] == 'c' || mf[off + n - 1] == 'h')) {
                sys_write(out, mf + off, n);
                sys_write(out, "\n", 1);
                ou_n++;
            }
        }
        e++;
    }
    sys_close(out);
    return 0;
}

/* a result line "<lane exit> <m0 exit or -> <path>": compiled when both are exactly 0; every other line is reported */
long ta_line(long n, long out)
{
    if (n == 0) return 0;
    ta_files++;
    if (n > 4 && lbuf[0] == '0' && lbuf[1] == ' ' && lbuf[2] == '0' && lbuf[3] == ' ') {
        ta_pass++;
    } else {
        ta_ref++;
        sys_write(out, lbuf, n);
        sys_write(out, "\n", 1);
    }
    return 0;
}

/* tally <results>: count the compiler's verdicts -> KCT_LOAD_REPORT.txt (every file not compiled, then the totals) */
long cmd_tally(char *path)
{
    long out;
    long r;
    long o;
    out = sys_open("KCT_LOAD_REPORT.txt", 577, 420);
    if (out < 0) return 8;
    ta_files = 0;
    ta_pass = 0;
    ta_ref = 0;
    r = each_line(path, 2, out);
    o = put_str(ln, 0, "TOTALS files ");
    o = put_num(ln, o, ta_files);
    o = put_str(ln, o, " compiled ");
    o = put_num(ln, o, ta_pass);
    o = put_str(ln, o, " not_compiled ");
    o = put_num(ln, o, ta_ref);
    ln[o] = 10;
    o++;
    sys_write(out, ln, o);
    sys_close(out);
    return r;
}

/* ================= turn: the shared world from the Architect's one zip, with no model's hand ================= */
/* The Architect: "NO MODEL MANUALLY DOES ANY OF THIS". One command reads the zip, takes each player's pass through its own
   door, moves the characters, writes the world, draws it with Gemini's renderer, files the receipt and chains the turn. */

long set_str(char *dst, long at, char *s)
{
    long e;
    e = put_str(dst, at, s);
    dst[e] = 0;
    return e;
}

long t_init()
{
    long i;
    set_str(plo, 0, "gemini");
    set_str(plo, 8, "opus");
    set_str(plo, 16, "kimi");
    set_str(plo, 24, "sol");
    set_str(plo, 32, "astra");
    set_str(plo, 40, "tyler");
    set_str(pmk, 0, "Gemini");
    set_str(pmk, 8, "Opus");
    set_str(pmk, 16, "Kimi");
    set_str(pmk, 24, "Sol");
    set_str(pmk, 32, "Astra");
    set_str(pmk, 40, "Tyler");
    te_n = 0;
    tv_n = 0;
    i = 0;
    while (i < 8) {
        t_seen[i] = 0;
        i++;
    }
    return 0;
}

long pl_len(long p)
{
    long k;
    k = 0;
    while (plo[p * 8 + k] != 0) k++;
    return k;
}

long tviol(char *a, char *b)
{
    long o;
    if (t_quiet) return 0;
    o = put_str(ln, 0, a);
    o = put_str(ln, o, b);
    ln[o] = 10;
    o++;
    sys_write(tvfd, ln, o);
    tv_n++;
    return 0;
}

/* the offset of the value of key="..." in s[0..n), just after the opening quote, or -1 */
long attr_at(char *s, long n, char *key)
{
    long i;
    long k;
    i = 0;
    while (i < n) {
        if (s[i] == ' ' || s[i] == 9 || s[i] == 10) {
            k = 0;
            while (key[k] != 0 && i + 1 + k < n && s[i + 1 + k] == key[k]) k++;
            if (key[k] == 0 && i + 2 + k < n && s[i + 1 + k] == '=' && s[i + 2 + k] == '"') return i + 3 + k;
        }
        i++;
    }
    return -1;
}

long attr_num(char *s, long n, char *key)
{
    long p;
    long v;
    p = attr_at(s, n, key);
    if (p < 0) return 0;
    v = 0;
    while (p < n && s[p] >= '0' && s[p] <= '9') {
        v = v * 10 + (s[p] - '0');
        p++;
    }
    return v;
}

long attr_is(char *s, long n, char *key, char *w)
{
    long p;
    long k;
    p = attr_at(s, n, key);
    if (p < 0) return 0;
    k = 0;
    while (w[k] != 0) {
        if (p + k >= n || s[p + k] != w[k]) return 0;
        k++;
    }
    if (p + k < n && s[p + k] == '"') return 1;
    return 0;
}

long attr_copy(char *s, long n, char *key, char *dst, long cap)
{
    long p;
    long k;
    p = attr_at(s, n, key);
    k = 0;
    if (p >= 0) {
        while (p + k < n && s[p + k] != '"' && k < cap - 1) {
            dst[k] = s[p + k];
            k++;
        }
    }
    dst[k] = 0;
    return k;
}

long hexv(long c)
{
    if (c >= '0' && c <= '9') return c - '0';
    if (c >= 'a' && c <= 'f') return c - 'a' + 10;
    if (c >= 'A' && c <= 'F') return c - 'A' + 10;
    return 0;
}

long kind_letter(char *s, long n)
{
    if (attr_is(s, n, "kind", "character")) return 'C';
    if (attr_is(s, n, "kind", "house")) return 'H';
    if (attr_is(s, n, "kind", "tree")) return 'T';
    if (attr_is(s, n, "kind", "flower")) return 'F';
    if (attr_is(s, n, "kind", "dining_wiener")) return 'W';
    return 'O';
}

/* one <entity .../> of player p's pass; the door: its maker must be p */
long t_add(char *s, long n, long p)
{
    long e;
    long c;
    if (te_n >= 512) {
        tviol("REFUSED: more than 512 entities in the world; dropped one of ", pmk + p * 8);
        return 0;
    }
    if (attr_is(s, n, "maker", pmk + p * 8) == 0) {
        tviol("REFUSED: an entity line whose maker is not the pass owner, in the pass of ", pmk + p * 8);
        return 0;
    }
    e = te_n;
    attr_copy(s, n, "name", te_name + e * 32, 32);
    if (te_name[e * 32] == 0) {
        tviol("REFUSED: an entity line with no name, in the pass of ", pmk + p * 8);
        return 0;
    }
    te_maker[e] = p;
    te_kind[e] = kind_letter(s, n);
    attr_copy(s, n, "kind", te_kw + e * 24, 24);
    te_char[e] = 0;
    if (te_kind[e] == 'C') te_char[e] = 1;
    te_x[e] = attr_num(s, n, "x");
    te_y[e] = attr_num(s, n, "y");
    te_w[e] = attr_num(s, n, "w");
    te_h[e] = attr_num(s, n, "h");
    te_zh[e] = attr_num(s, n, "zh");
    te_r[e] = 128;
    te_g[e] = 128;
    te_b[e] = 128;
    c = attr_at(s, n, "color");
    if (c >= 0 && c + 7 <= n && s[c] == '#') {
        te_r[e] = hexv(s[c + 1]) * 16 + hexv(s[c + 2]);
        te_g[e] = hexv(s[c + 3]) * 16 + hexv(s[c + 4]);
        te_b[e] = hexv(s[c + 5]) * 16 + hexv(s[c + 6]);
    }
    te_n++;
    return 0;
}

long t_pass(char *c, long n, long p)
{
    long i;
    long e;
    i = 0;
    while (i + 7 < n) {
        if (c[i] == '<' && c[i + 1] == 'e' && c[i + 2] == 'n' && c[i + 3] == 't' && c[i + 4] == 'i' && c[i + 5] == 't'
            && c[i + 6] == 'y' && (c[i + 7] == ' ' || c[i + 7] == 9 || c[i + 7] == 10)) {
            e = i;
            while (e + 1 < n && !(c[e] == '/' && c[e + 1] == '>')) e++;
            if (e + 1 >= n) return 0;
            t_add(c + i, e - i, p);
            i = e + 2;
        } else {
            i++;
        }
    }
    return 0;
}

/* a file of the zip at pth[0..plen): a pass file is <player>.cml.xml inside that player's own bundle */
long t_file(char *c, long n, long plen)
{
    long b;
    long p;
    long k;
    long ok;
    long fs;
    long fe;
    b = plen;
    while (b > 0 && pth[b - 1] != '/') b--;
    p = 0;
    while (p < 6) {
        k = 0;
        while (plo[p * 8 + k] != 0 && b + k < plen && pth[b + k] == plo[p * 8 + k]) k++;
        if (plo[p * 8 + k] == 0 && plen - (b + k) == 8 && pth[b + k] == '.' && pth[b + k + 1] == 'c' && pth[b + k + 2] == 'm'
            && pth[b + k + 3] == 'l' && pth[b + k + 4] == '.' && pth[b + k + 5] == 'x' && pth[b + k + 6] == 'm'
            && pth[b + k + 7] == 'l') {
            ok = 0;
            if (t_depth == 1) {
                ok = str_eq(tcont, plo + p * 8);
            } else {
                fe = b - 1;
                fs = fe;
                while (fs > 0 && pth[fs - 1] != '/') fs--;
                if (fe > fs && fe - fs == pl_len(p) && same_bytes(pth + fs, plo + p * 8, fe - fs)) ok = 1;
            }
            pth[plen] = 0;
            if (ok == 0) {
                tviol("REFUSED: a pass file not inside its owner's own bundle: ", pth);
                return 0;
            }
            if (t_seen[p]) {
                tviol("REFUSED: a second pass file for one player: ", pth);
                return 0;
            }
            if (n > 65000) {
                tviol("REFUSED: a pass file over 65,000 bytes: ", pth);
                return 0;
            }
            t_seen[p] = 1;
            k = 0;
            while (k < n) {
                tpass[p * 65536 + k] = c[k];
                k++;
            }
            tpl[p] = n;
            return 0;
        }
        p++;
    }
    return 0;
}

long twalk(char *z, long zl, long depth, long pre)
{
    long e;
    long cd;
    long count;
    long i;
    long nlen;
    long n;
    long len2;
    long s;
    long k;
    e = zeocd(z, zl);
    if (e < 0) return -1;
    count = rd16(z, e + 10);
    cd = rd32(z, e + 16);
    i = 0;
    while (i < count) {
        if (cd + 46 > zl || rd32(z, cd) != 0x02014b50) return -1;
        nlen = rd16(z, cd + 28);
        if (cd + 46 + nlen > zl || pre + nlen + 2 > 8000) return -1;
        n = 0;
        while (n < nlen) {
            pth[pre + n] = z[cd + 46 + n];
            n++;
        }
        if (nlen > 0 && pth[pre + nlen - 1] != '/') {
            if (depth == 0 && nlen > 4 && pth[pre + nlen - 4] == '.' && pth[pre + nlen - 3] == 'z' && pth[pre + nlen - 2] == 'i'
                && pth[pre + nlen - 1] == 'p') {
                len2 = zmember(z, zl, cd, zin2, 1000000);
                if (len2 < 0) return -1;
                if (len2 >= 4 && rd32(zin2, 0) == 0x04034b50) {
                    s = pre + nlen - 4;
                    while (s > pre && pth[s - 1] != '/') s--;
                    k = 0;
                    while (s + k < pre + nlen - 4 && k < 60) {
                        tcont[k] = pth[s + k];
                        k++;
                    }
                    tcont[k] = 0;
                    nnested++;
                    pth[pre + nlen] = '/';
                    t_depth = 1;
                    if (twalk(zin2, len2, 1, pre + nlen + 1) < 0) return -1;
                    t_depth = 0;
                } else {
                    t_file(zin2, len2, pre + nlen);
                }
            } else {
                n = zmember(z, zl, cd, zout, 1000000);
                if (n < 0) return -1;
                nfiles++;
                t_file(zout, n, pre + nlen);
            }
        }
        cd = cd + 46 + nlen + rd16(z, cd + 30) + rd16(z, cd + 32);
        i++;
    }
    return 0;
}

long pos_find(long e)
{
    long i;
    long k;
    i = 0;
    while (i < tposlen) {
        k = 0;
        while (te_name[e * 32 + k] != 0 && i + k < tposlen && tposb[i + k] == te_name[e * 32 + k]) k++;
        if (te_name[e * 32 + k] == 0 && i + k < tposlen && tposb[i + k] == ' ') {
            i = i + k + 1;
            t_px = 0;
            while (i < tposlen && tposb[i] >= '0' && tposb[i] <= '9') {
                t_px = t_px * 10 + tposb[i] - '0';
                i++;
            }
            i++;
            t_py = 0;
            while (i < tposlen && tposb[i] >= '0' && tposb[i] <= '9') {
                t_py = t_py * 10 + tposb[i] - '0';
                i++;
            }
            return 1;
        }
        while (i < tposlen && tposb[i] != 10) i++;
        i++;
    }
    return 0;
}

long step_toward(long now, long want, long most)
{
    if (want > now) {
        if (want - now > most) return now + most;
        return want;
    }
    if (now - want > most) return now - most;
    return want;
}

long clampv(long v, long hi)
{
    if (v < 0) return 0;
    if (v > hi) return hi;
    return v;
}

long t_name(char *suffix)
{
    long o;
    o = put_str(tfn, 0, "T");
    tfn[o] = '0' + (t_turn / 100) % 10;
    o++;
    tfn[o] = '0' + (t_turn / 10) % 10;
    o++;
    tfn[o] = '0' + t_turn % 10;
    o++;
    o = set_str(tfn, o, suffix);
    return o;
}

long wfile(char *path, char *b, long n)
{
    long fd;
    long i;
    long r;
    fd = sys_open(path, 577, 420);
    if (fd < 0) return -1;
    i = 0;
    while (i < n) {
        r = sys_write(fd, b + i, n - i);
        if (r <= 0) {
            sys_close(fd);
            return -1;
        }
        i += r;
    }
    sys_close(fd);
    return 0;
}

/* one receipt line: the sha256 of b[0..n) and the name in tfn */
long rec_add(char *b, long n)
{
    long k;
    sha_init();
    sha_feed(b, n);
    sha_final(thex);
    k = 0;
    while (k < 64) {
        trec[treclen] = thex[k];
        treclen++;
        k++;
    }
    trec[treclen] = ' ';
    treclen++;
    trec[treclen] = ' ';
    treclen++;
    treclen = put_str(trec, treclen, tfn);
    trec[treclen] = 10;
    treclen++;
    return 0;
}

long put_hex2(char *dst, long at, long v)
{
    dst[at] = hexd[(v >> 4) & 15];
    dst[at + 1] = hexd[v & 15];
    return at + 2;
}

long cmd_turn(char *zipname)
{
    long r;
    long e;
    long o;
    long k;
    long i;
    long nl;
    long pk;
    long p;
    t_init();
    t_quiet = 0;
    r = read_file("TURN_CHAIN.txt", tout, 1000000);
    t_turn = 1;
    set_str(tprev, 0, "none");
    if (r > 0) {
        nl = 0;
        i = 0;
        while (i < r) {
            if (tout[i] == 10) nl++;
            i++;
        }
        t_turn = nl + 1;
        if (r >= 65 && tout[r - 1] == 10) {
            k = 0;
            while (k < 64) {
                tprev[k] = tout[r - 65 + k];
                k++;
            }
            tprev[64] = 0;
        }
    }
    zlen = read_file(zipname, zin, 1000000);
    if (zlen < 0) return 8;
    t_name("_VIOLATIONS.txt");
    tvfd = sys_open(tfn, 577, 420);
    if (tvfd < 0) return 8;
    nfiles = 0;
    nnested = 0;
    t_depth = 0;
    if (twalk(zin, zlen, 0, 0) < 0) {
        tviol("REFUSED: the zip (not a zip, a method other than stored or deflate, or a CRC or size mismatch): ", zipname);
        sys_close(tvfd);
        return 7;
    }
    /* every player in a fixed order: this turn's pass if one came (and it is kept as PASS_<player>.cml.xml),
       else the pass kept from an earlier turn - the world persists between turns */
    p = 0;
    while (p < 6) {
        o = put_str(tfn, 0, "PASS_");
        o = put_str(tfn, o, plo + p * 8);
        set_str(tfn, o, ".cml.xml");
        if (t_seen[p]) {
            if (wfile(tfn, tpass + p * 65536, tpl[p]) < 0) {
                sys_close(tvfd);
                return 8;
            }
            t_pass(tpass + p * 65536, tpl[p], p);
        } else {
            r = read_file(tfn, tpass + p * 65536, 65000);
            if (r > 0) {
                t_quiet = 1;
                t_pass(tpass + p * 65536, r, p);
                t_quiet = 0;
            }
        }
        p++;
    }
    sys_close(tvfd);
    /* move each character at most 40 feet per axis toward where its pass wants it, inside the 200 x 140 world */
    tposlen = read_file("POSITIONS.txt", tposb, 60000);
    if (tposlen < 0) tposlen = 0;
    pk = 0;
    e = 0;
    while (e < te_n) {
        if (te_char[e]) {
            if (pos_find(e) == 0) {
                t_px = te_x[e];
                t_py = te_y[e];
            }
            te_x[e] = clampv(step_toward(t_px, te_x[e], 40), 199);
            te_y[e] = clampv(step_toward(t_py, te_y[e], 40), 139);
            pk = put_str(dbuf, pk, te_name + e * 32);
            dbuf[pk] = ' ';
            pk++;
            pk = put_num(dbuf, pk, te_x[e]);
            dbuf[pk] = ' ';
            pk++;
            pk = put_num(dbuf, pk, te_y[e]);
            dbuf[pk] = 10;
            pk++;
        }
        e++;
    }
    /* the world, one normalized line per entity */
    toutlen = 0;
    e = 0;
    while (e < te_n) {
        o = put_str(tout, toutlen, "<entity name=\"");
        o = put_str(tout, o, te_name + e * 32);
        o = put_str(tout, o, "\" maker=\"");
        o = put_str(tout, o, pmk + te_maker[e] * 8);
        o = put_str(tout, o, "\" kind=\"");
        o = put_str(tout, o, te_kw + e * 24);
        o = put_str(tout, o, "\" x=\"");
        o = put_num(tout, o, te_x[e]);
        o = put_str(tout, o, "\" y=\"");
        o = put_num(tout, o, te_y[e]);
        o = put_str(tout, o, "\" w=\"");
        o = put_num(tout, o, te_w[e]);
        o = put_str(tout, o, "\" h=\"");
        o = put_num(tout, o, te_h[e]);
        o = put_str(tout, o, "\" zh=\"");
        o = put_num(tout, o, te_zh[e]);
        o = put_str(tout, o, "\" color=\"#");
        o = put_hex2(tout, o, te_r[e]);
        o = put_hex2(tout, o, te_g[e]);
        o = put_hex2(tout, o, te_b[e]);
        o = put_str(tout, o, "\" />\n");
        toutlen = o;
        e++;
    }
    /* the renderer's input: ENTITY <kind> <x> <y> <w> <h> <zh> <r> <g> <b> <name> */
    trilen = 0;
    e = 0;
    while (e < te_n && trilen < 60000) {
        o = put_str(tri, trilen, "ENTITY ");
        tri[o] = te_kind[e];
        o++;
        tri[o] = ' ';
        o++;
        o = put_num(tri, o, te_x[e]);
        tri[o] = ' ';
        o++;
        o = put_num(tri, o, te_y[e]);
        tri[o] = ' ';
        o++;
        o = put_num(tri, o, te_w[e]);
        tri[o] = ' ';
        o++;
        o = put_num(tri, o, te_h[e]);
        tri[o] = ' ';
        o++;
        o = put_num(tri, o, te_zh[e]);
        tri[o] = ' ';
        o++;
        o = put_num(tri, o, te_r[e]);
        tri[o] = ' ';
        o++;
        o = put_num(tri, o, te_g[e]);
        tri[o] = ' ';
        o++;
        o = put_num(tri, o, te_b[e]);
        tri[o] = ' ';
        o++;
        o = put_str(tri, o, te_name + e * 32);
        tri[o] = 10;
        o++;
        trilen = o;
        e++;
    }
    treclen = 0;
    t_name("_WORLD.cml.xml");
    if (wfile(tfn, tout, toutlen) < 0) return 8;
    rec_add(tout, toutlen);
    r = wr_run(tri, trilen, 112);
    t_name("_WORLD.ppm");
    if (wfile(tfn, wr_ob, r) < 0) return 8;
    rec_add(wr_ob, r);
    r = wr_run(tri, trilen, 109);
    t_name("_MINIMAP.txt");
    if (wfile(tfn, wr_ob, r) < 0) return 8;
    rec_add(wr_ob, r);
    r = wr_run(tri, trilen, 115);
    t_name("_SPOKEN.txt");
    if (wfile(tfn, wr_ob, r) < 0) return 8;
    rec_add(wr_ob, r);
    if (wfile("POSITIONS.txt", dbuf, pk) < 0) return 8;
    set_str(tfn, 0, "POSITIONS.txt");
    rec_add(dbuf, pk);
    t_name("_VIOLATIONS.txt");
    r = read_file(tfn, cbuf, 1000000);
    if (r < 0) r = 0;
    rec_add(cbuf, r);
    t_name("_RECEIPT.sha256");
    if (wfile(tfn, trec, treclen) < 0) return 8;
    /* the chain: sha256 of "<previous chain> <this receipt's sha256>" */
    sha_init();
    sha_feed(trec, treclen);
    sha_final(thex);
    thex[64] = 0;
    o = put_str(ln, 0, tprev);
    ln[o] = ' ';
    o++;
    o = put_str(ln, o, thex);
    sha_init();
    sha_feed(ln, o);
    sha_final(mhex);
    mhex[64] = 0;
    o = put_str(ln, 0, "turn ");
    ln[o] = '0' + (t_turn / 100) % 10;
    o++;
    ln[o] = '0' + (t_turn / 10) % 10;
    o++;
    ln[o] = '0' + t_turn % 10;
    o++;
    o = put_str(ln, o, " receipt ");
    o = put_str(ln, o, thex);
    ln[o] = ' ';
    o++;
    o = put_str(ln, o, mhex);
    ln[o] = 10;
    o++;
    k = sys_open("TURN_CHAIN.txt", 1089, 420);
    if (k < 0) return 8;
    sys_write(k, ln, o);
    sys_close(k);
    return 0;
}

/* ================= the console: a clone of Shakti's shell_line.c ================= */

long is_ws(long c)
{
    if (c == ' ' || c == 9 || c == 13 || c == 10) return 1;
    return 0;
}

long str_eq(char *a, char *b)
{
    long i;
    i = 0;
    while (i < 32) {
        if (a[i] != b[i]) return 0;
        if (a[i] == 0) return 1;
        i++;
    }
    return 0;
}

/* the line starting at cin[at]: words into av (4 x 32); Shakti's codes */
long parse_line(long at)
{
    long i;
    long j;
    long lim;
    long found;
    long tl;
    ac = 0;
    i = 0;
    while (i < 128) {
        av[i] = 0;
        i++;
    }
    lim = cinlen - at;
    if (lim > 128) lim = 128;
    i = 0;
    found = 0;
    while (i < lim) {
        tl = 0;
        if (cin[at + i] == 0 || cin[at + i] == 10 || cin[at + i] == 13) {
            found = 1;
            i = lim;
        } else {
            while (i < lim && (cin[at + i] == ' ' || cin[at + i] == 9)) i++;
            if (i < lim) {
                if (cin[at + i] == 0 || cin[at + i] == 10 || cin[at + i] == 13) {
                    found = 1;
                    i = lim;
                } else {
                    if (ac >= 4) return 5;
                    while (i < lim && is_ws(cin[at + i]) == 0 && cin[at + i] != 0) {
                        if (tl >= 31) return 4;
                        av[ac * 32 + tl] = cin[at + i];
                        tl++;
                        i++;
                    }
                    av[ac * 32 + tl] = 0;
                    ac++;
                }
            }
        }
    }
    j = at + lim;
    if (found == 0 && lim == 128 && j < cinlen) return 3;
    if (ac == 0) return 2;
    return 0;
}

/* one answer line: to the screen and, whole, to CSHELL_LOG.txt */
long say(char *s)
{
    long o;
    o = put_str(ol, 0, s);
    ol[o] = 10;
    o++;
    sys_write(1, ol, o);
    if (logfd >= 0) sys_write(logfd, ol, o);
    return 0;
}

/* ================= pack: our own zip writer (House Law Notice 2 - no host tool writes a package) =================
   pack <manifest> <front> <out>: first the front files, one per line of <front> as "<name in the zip> <file>", each
   file also a line of the manifest; then every file the manifest names, in its order, opened as <the manifest's
   folder><path> and stored under that same name - except the old package archives at the manifest's top level (a
   name with no '/' ending .zip or .tar.gz: history copies, named LEFT_OUT in the report); then the manifest itself;
   last PACKAGE_MANIFEST.sha256 (the SHA-256 of every entry before it). Pass 1 reads every file and checks it against
   its manifest fingerprint, and writes nothing if one differs; pass 2 writes the zip (stored, no compression, every
   entry dated 2026-11-27 00:00, so the same trunk gives the same bytes) and re-checks each file's CRC-32 as it copies.
   Programs (ELF) and #! scripts get mode 755, the rest 644. The output must not exist: it is never overwritten.
   -> <out> and PACK_REPORT.txt. 0 ok; 2 a file missing or unreadable; 3 a fingerprint differs (nothing written);
   4 the output exists or a write failed; 5 a file changed between the passes; 7 bad manifest or front list; 8 too big */

char pk_dir[256];
long pk_dirlen;
char pk_names[1000000];
long pk_nlen;
long pk_n;
long pk_noff[8192];
long pk_soff[8192];
long pk_hoff[8192];
long pk_crc[8192];
long pk_size[8192];
long pk_mode[8192];
long pk_loc[8192];
char pk_hexs[524288];
char pk_front[65536];
char pk_man[1048000];
long pk_mlen;
char pk_hb[4096];
long pk_fd;
long pk_at;
long pk_bad;
long pk_left;
long pk_rep;
long pk_chk;

long pk_put(char *a, char *b)
{
    long start;
    long i;
    start = pk_nlen;
    i = 0;
    while (a[i] != 0) {
        if (pk_nlen >= 999000) return -1;
        pk_names[pk_nlen] = a[i];
        pk_nlen++;
        i++;
    }
    i = 0;
    while (b[i] != 0) {
        if (pk_nlen >= 999000) return -1;
        pk_names[pk_nlen] = b[i];
        pk_nlen++;
        i++;
    }
    pk_names[pk_nlen] = 0;
    pk_nlen++;
    return start;
}

long pk_slen(char *s)
{
    long n;
    n = 0;
    while (s[n] != 0) n++;
    return n;
}

/* equal strings of any length (str_eq stops at 32 - it is for command words) */
long pk_eq(char *a, char *b)
{
    long i;
    i = 0;
    while (a[i] == b[i]) {
        if (a[i] == 0) return 1;
        i++;
    }
    return 0;
}

long pk_ends(char *s, char *suf)
{
    long a;
    long b;
    a = pk_slen(s);
    b = pk_slen(suf);
    if (b > a) return 0;
    return pk_eq(s + a - b, suf);
}

/* an old package archive at the manifest's top level? */
long pk_archive(char *p)
{
    long i;
    i = 0;
    while (p[i] != 0) {
        if (p[i] == '/') return 0;
        i++;
    }
    if (pk_ends(p, ".zip")) return 1;
    if (pk_ends(p, ".tar.gz")) return 1;
    return 0;
}

long pk_line(char *word, char *what)
{
    long o;
    o = put_str(ln, 0, word);
    ln[o] = 32;
    o++;
    o = put_str(ln, o, what);
    ln[o] = 10;
    o++;
    sys_write(pk_rep, ln, o);
    return 0;
}

long pk_le(char *b, long at, long v, long n)
{
    long i;
    i = 0;
    while (i < n) {
        b[at + i] = (v >> (8 * i)) & 255;
        i++;
    }
    return at + n;
}

long pk_w(char *b, long n)
{
    long sent;
    long r;
    sent = 0;
    while (sent < n) {
        r = sys_write(pk_fd, b + sent, n - sent);
        if (r <= 0) {
            pk_bad = 1;
            return -1;
        }
        sent += r;
    }
    pk_at += n;
    return 0;
}

/* the 30-byte local header (central 0) or 46-byte central header (central 1) of entry e, and its name */
long pk_head(long e, long central)
{
    long o;
    long nl;
    char *nm;
    nm = pk_names + pk_noff[e];
    nl = pk_slen(nm);
    o = 0;
    if (central == 0) {
        o = pk_le(pk_hb, o, 0x04034b50, 4);
    } else {
        o = pk_le(pk_hb, o, 0x02014b50, 4);
        o = pk_le(pk_hb, o, 798, 2);
    }
    o = pk_le(pk_hb, o, 20, 2);
    o = pk_le(pk_hb, o, 0, 2);
    o = pk_le(pk_hb, o, 0, 2);
    o = pk_le(pk_hb, o, 0, 2);
    o = pk_le(pk_hb, o, 23931, 2);
    o = pk_le(pk_hb, o, pk_crc[e], 4);
    o = pk_le(pk_hb, o, pk_size[e], 4);
    o = pk_le(pk_hb, o, pk_size[e], 4);
    o = pk_le(pk_hb, o, nl, 2);
    o = pk_le(pk_hb, o, 0, 2);
    if (central == 1) {
        o = pk_le(pk_hb, o, 0, 2);
        o = pk_le(pk_hb, o, 0, 2);
        o = pk_le(pk_hb, o, 0, 2);
        if (pk_mode[e] == 755) o = pk_le(pk_hb, o, 0x81ed0000, 4);
        else o = pk_le(pk_hb, o, 0x81a40000, 4);
        o = pk_le(pk_hb, o, pk_loc[e], 4);
    }
    o = put_str(pk_hb, o, nm);
    return pk_w(pk_hb, o);
}

/* read entry e's file: its CRC-32, size, mode and SHA-256 (hex at pk_hexs + 64 e); copy 1 also writes it out */
long pk_scan(long e, long copy)
{
    long fd;
    long r;
    long c;
    long i;
    long size;
    fd = sys_open(pk_names + pk_soff[e], 0, 0);
    if (fd < 0) return 2;
    sha_init();
    c = 0xffffffff;
    size = 0;
    r = sys_read(fd, fbuf, 65536);
    if (r > 0 && copy == 0) {
        pk_mode[e] = 644;
        if (r >= 4 && (fbuf[0] & 255) == 127 && fbuf[1] == 'E' && fbuf[2] == 'L' && fbuf[3] == 'F') pk_mode[e] = 755;
        if (r >= 2 && fbuf[0] == '#' && fbuf[1] == '!') pk_mode[e] = 755;
    }
    if (r == 0 && copy == 0) pk_mode[e] = 644;
    while (r > 0) {
        i = 0;
        while (i < r) {
            c = crct[(c ^ fbuf[i]) & 255] ^ (c >> 8);
            i++;
        }
        if (copy == 0) sha_feed(fbuf, r);
        if (copy == 1 && pk_w(fbuf, r) < 0) {
            sys_close(fd);
            return 4;
        }
        size += r;
        r = sys_read(fd, fbuf, 65536);
    }
    sys_close(fd);
    if (r < 0) return 2;
    c = c ^ 0xffffffff;
    if (copy == 0) {
        sha_final(pk_hexs + 64 * e);
        pk_crc[e] = c;
        pk_size[e] = size;
        return 0;
    }
    if (c != pk_crc[e] || size != pk_size[e]) return 5;
    return 0;
}

long pk_same64(char *a, char *b)
{
    long i;
    i = 0;
    while (i < 64) {
        if (a[i] != b[i]) return 0;
        i++;
    }
    return 1;
}

long cmd_pack(char *man, char *front, char *out)
{
    long i;
    long j;
    long e;
    long k;
    long flen;
    long rc;
    long nfront;
    long checked;
    long cd;
    long cdsize;
    char *nm;
    char *src;
    pk_rep = sys_open("PACK_REPORT.txt", 577, 420);
    if (pk_rep < 0) return 4;
    if (mparse(man) != 0) {
        pk_line("BAD_MANIFEST", man);
        sys_close(pk_rep);
        return 7;
    }
    pk_dirlen = 0;
    i = 0;
    while (man[i] != 0) {
        if (man[i] == '/') pk_dirlen = i + 1;
        i++;
    }
    if (pk_dirlen > 200) return 7;
    i = 0;
    while (i < pk_dirlen) {
        pk_dir[i] = man[i];
        i++;
    }
    pk_dir[pk_dirlen] = 0;
    pk_nlen = 0;
    pk_n = 0;
    pk_left = 0;
    pk_mlen = 0;
    /* the front files */
    flen = read_file(front, pk_front, 65000);
    if (flen < 0) {
        pk_line("BAD_FRONT", front);
        sys_close(pk_rep);
        return 7;
    }
    i = 0;
    nfront = 0;
    while (i < flen) {
        j = i;
        while (j < flen && pk_front[j] != 32 && pk_front[j] != 10) j++;
        if (j >= flen || pk_front[j] != 32) return 7;
        pk_front[j] = 0;
        nm = pk_front + i;
        i = j + 1;
        j = i;
        while (j < flen && pk_front[j] != 10) j++;
        if (j >= flen) return 7;
        pk_front[j] = 0;
        src = pk_front + i;
        i = j + 1;
        e = -1;
        k = 0;
        while (k < nent && e < 0) {
            if (pk_slen(src) > pk_dirlen && pk_eq(src + pk_dirlen, mf + p_off[k])) e = k;
            k++;
        }
        if (e < 0) {
            pk_line("FRONT_NOT_IN_MANIFEST", src);
            sys_close(pk_rep);
            return 7;
        }
        pk_noff[pk_n] = pk_put(nm, "");
        pk_soff[pk_n] = pk_put(src, "");
        pk_hoff[pk_n] = h_off[e];
        pk_n++;
        nfront++;
    }
    /* every file the manifest names, but the old archives at its top */
    e = 0;
    while (e < nent) {
        if (pk_archive(mf + p_off[e])) {
            pk_line("LEFT_OUT", mf + p_off[e]);
            pk_left++;
        } else {
            if (pk_n >= 8180) return 8;
            pk_noff[pk_n] = pk_put(pk_dir, mf + p_off[e]);
            if (pk_noff[pk_n] < 0) return 8;
            pk_soff[pk_n] = pk_noff[pk_n];
            pk_hoff[pk_n] = h_off[e];
            pk_n++;
        }
        e++;
    }
    /* the manifest itself (no fingerprint to check it against) */
    pk_noff[pk_n] = pk_put(man, "");
    pk_soff[pk_n] = pk_noff[pk_n];
    pk_hoff[pk_n] = -1;
    pk_n++;
    /* pass 1: read and check everything; nothing is written yet */
    checked = 0;
    e = 0;
    while (e < pk_n) {
        rc = pk_scan(e, 0);
        if (rc != 0) {
            pk_line("UNREADABLE", pk_names + pk_soff[e]);
            sys_close(pk_rep);
            return rc;
        }
        if (pk_hoff[e] >= 0) {
            if (pk_same64(pk_hexs + 64 * e, mf + pk_hoff[e]) == 0) {
                pk_line("FINGERPRINT_DIFFERS", pk_names + pk_soff[e]);
                sys_close(pk_rep);
                return 3;
            }
            checked++;
        }
        e++;
    }
    /* the package manifest: every entry's SHA-256 and name */
    e = 0;
    while (e < pk_n) {
        nm = pk_names + pk_noff[e];
        if (pk_mlen + 80 + pk_slen(nm) > 1047000) return 8;
        i = 0;
        while (i < 64) {
            pk_man[pk_mlen] = pk_hexs[64 * e + i];
            pk_mlen++;
            i++;
        }
        pk_man[pk_mlen] = 32;
        pk_man[pk_mlen + 1] = 32;
        pk_mlen += 2;
        pk_mlen = put_str(pk_man, pk_mlen, nm);
        pk_man[pk_mlen] = 10;
        pk_mlen++;
        e++;
    }
    /* pass 2: write the zip */
    pk_fd = sys_open(out, 193, 420);
    if (pk_fd < 0) {
        pk_line("OUTPUT_EXISTS_OR_CANNOT_WRITE", out);
        sys_close(pk_rep);
        return 4;
    }
    pk_at = 0;
    pk_bad = 0;
    e = 0;
    while (e < pk_n) {
        pk_loc[e] = pk_at;
        if (pk_head(e, 0) < 0) return 4;
        rc = pk_scan(e, 1);
        if (rc != 0) {
            pk_line("CHANGED_WHILE_PACKING", pk_names + pk_soff[e]);
            sys_close(pk_fd);
            sys_close(pk_rep);
            return rc;
        }
        pk_line("PACKED", pk_names + pk_noff[e]);
        if (pk_at > 4000000000) return 8;
        e++;
    }
    pk_noff[pk_n] = pk_put("PACKAGE_MANIFEST.sha256", "");
    pk_crc[pk_n] = crc32(pk_man, pk_mlen);
    pk_size[pk_n] = pk_mlen;
    pk_mode[pk_n] = 644;
    pk_loc[pk_n] = pk_at;
    if (pk_head(pk_n, 0) < 0) return 4;
    if (pk_w(pk_man, pk_mlen) < 0) return 4;
    pk_line("PACKED", "PACKAGE_MANIFEST.sha256");
    pk_n++;
    /* the central directory and its end */
    cd = pk_at;
    e = 0;
    while (e < pk_n) {
        if (pk_head(e, 1) < 0) return 4;
        e++;
    }
    cdsize = pk_at - cd;
    i = 0;
    i = pk_le(pk_hb, i, 0x06054b50, 4);
    i = pk_le(pk_hb, i, 0, 2);
    i = pk_le(pk_hb, i, 0, 2);
    i = pk_le(pk_hb, i, pk_n, 2);
    i = pk_le(pk_hb, i, pk_n, 2);
    i = pk_le(pk_hb, i, cdsize, 4);
    i = pk_le(pk_hb, i, cd, 4);
    i = pk_le(pk_hb, i, 0, 2);
    if (pk_w(pk_hb, i) < 0) return 4;
    if (sys_close(pk_fd) < 0) return 4;
    i = put_str(ln, 0, "TOTALS entries ");
    i = put_num(ln, i, pk_n);
    i = put_str(ln, i, " front ");
    i = put_num(ln, i, nfront);
    i = put_str(ln, i, " fingerprints_checked ");
    i = put_num(ln, i, checked);
    i = put_str(ln, i, " left_out ");
    i = put_num(ln, i, pk_left);
    i = put_str(ln, i, " bytes ");
    i = put_num(ln, i, pk_at);
    ln[i] = 10;
    i++;
    sys_write(pk_rep, ln, i);
    sys_close(pk_rep);
    pk_chk = checked;
    return 0;
}

long exec_line(long at)
{
    long rc;
    long o;
    long k;
    rc = parse_line(at);
    if (rc != 0) {
        if (rc == 2) say("ERR: empty command");
        else if (rc == 3) say("ERR: line too long");
        else if (rc == 4) say("ERR: token too long");
        else if (rc == 5) say("ERR: too many arguments");
        else say("ERR: invalid command input");
        return 2;
    }
    if (str_eq(av, "help")) {
        if (ac != 1) {
            say("ERR: help takes no arguments");
            return 2;
        }
        say("OK: commands: help | zip <file> | check <manifest> | copy <manifest> <from> <to> | rulings <log> | passed <rows> | folders <manifest> <from> <to> | ours <manifest> | tally <results> | turn <zip> | pack <manifest> <front> <out>");
        return 0;
    }
    if (str_eq(av, "pack")) {
        if (ac != 4) {
            say("ERR: usage: pack <manifest> <front> <out>");
            return 2;
        }
        rc = cmd_pack(av + 32, av + 64, av + 96);
        if (rc != 0) {
            o = put_str(ln, 0, "ERR: pack stopped with code ");
            o = put_num(ln, o, rc);
            o = put_str(ln, o, " (2 unreadable, 3 fingerprint differs, 4 output exists or write failed, 5 changed while packing, 7 bad list, 8 too big) - see PACK_REPORT.txt");
            ln[o] = 0;
            say(ln);
            return 2;
        }
        o = put_str(ln, 0, "OK: pack ");
        o = put_str(ln, o, av + 96);
        o = put_str(ln, o, " entries ");
        o = put_num(ln, o, pk_n);
        o = put_str(ln, o, " fingerprints_checked ");
        o = put_num(ln, o, pk_chk);
        o = put_str(ln, o, " left_out ");
        o = put_num(ln, o, pk_left);
        o = put_str(ln, o, " bytes ");
        o = put_num(ln, o, pk_at);
        o = put_str(ln, o, " -> PACK_REPORT.txt");
        ln[o] = 0;
        say(ln);
        return 0;
    }
    if (str_eq(av, "passed") || str_eq(av, "ours") || str_eq(av, "tally")) {
        if (ac != 2) {
            say("ERR: usage: passed <rows> | ours <manifest> | tally <results>");
            return 2;
        }
        if (str_eq(av, "passed")) rc = cmd_passed(av + 32);
        else if (str_eq(av, "ours")) rc = cmd_ours(av + 32);
        else rc = cmd_tally(av + 32);
        if (rc != 0) {
            o = put_str(ln, 0, "ERR: ");
            o = put_str(ln, o, av);
            o = put_str(ln, o, " ");
            o = put_str(ln, o, av + 32);
            o = put_str(ln, o, ": not found, a bad line, or the output could not be written");
            ln[o] = 0;
            say(ln);
            return 2;
        }
        o = put_str(ln, 0, "OK: ");
        o = put_str(ln, o, av);
        o = put_str(ln, o, " ");
        o = put_str(ln, o, av + 32);
        if (str_eq(av, "passed")) {
            o = put_str(ln, o, " rows ");
            o = put_num(ln, o, ps_lines);
            o = put_str(ln, o, " passed ");
            o = put_num(ln, o, ps_passed);
            o = put_str(ln, o, " -> appended to MANIFEST_ADD.txt");
        } else if (str_eq(av, "ours")) {
            o = put_str(ln, o, " files ");
            o = put_num(ln, o, ou_n);
            o = put_str(ln, o, " -> KCT_LOAD_LIST.txt");
        } else {
            o = put_str(ln, o, " files ");
            o = put_num(ln, o, ta_files);
            o = put_str(ln, o, " compiled ");
            o = put_num(ln, o, ta_pass);
            o = put_str(ln, o, " not_compiled ");
            o = put_num(ln, o, ta_ref);
            o = put_str(ln, o, " -> KCT_LOAD_REPORT.txt");
        }
        ln[o] = 0;
        say(ln);
        return 0;
    }
    if (str_eq(av, "turn")) {
        if (ac != 2) {
            say("ERR: usage: turn <zip>");
            return 2;
        }
        rc = cmd_turn(av + 32);
        if (rc != 0) {
            say("ERR: turn: the zip is missing or refused, or a file could not be written - see the turn's VIOLATIONS file");
            return 2;
        }
        o = put_str(ln, 0, "OK: turn ");
        o = put_num(ln, o, t_turn);
        o = put_str(ln, o, " players ");
        o = put_num(ln, o, t_seen[0] + t_seen[1] + t_seen[2] + t_seen[3] + t_seen[4] + t_seen[5]);
        o = put_str(ln, o, " entities ");
        o = put_num(ln, o, te_n);
        o = put_str(ln, o, " violations ");
        o = put_num(ln, o, tv_n);
        o = put_str(ln, o, " receipt ");
        k = 0;
        while (k < 16) {
            ln[o] = thex[k];
            o++;
            k++;
        }
        o = put_str(ln, o, " chain ");
        k = 0;
        while (k < 16) {
            ln[o] = mhex[k];
            o++;
            k++;
        }
        o = put_str(ln, o, " -> T___WORLD.cml.xml WORLD.ppm MINIMAP.txt SPOKEN.txt RECEIPT.sha256 VIOLATIONS.txt");
        ln[o] = 0;
        say(ln);
        return 0;
    }
    if (str_eq(av, "folders")) {
        if (ac != 4) {
            say("ERR: usage: folders <manifest> <from> <to>");
            return 2;
        }
        rc = cmd_folders(av + 32, av + 64, av + 96);
        if (rc != 0) {
            say("ERR: folders: manifest not found or bad, a path too long, or FOLDERS_NEEDED.txt not written");
            return 2;
        }
        o = put_str(ln, 0, "OK: folders ");
        o = put_str(ln, o, av + 32);
        o = put_str(ln, o, " folders ");
        o = put_num(ln, o, fo_n);
        o = put_str(ln, o, " -> FOLDERS_NEEDED.txt");
        ln[o] = 0;
        say(ln);
        return 0;
    }
    if (str_eq(av, "rulings")) {
        if (ac != 2) {
            say("ERR: usage: rulings <log>");
            return 2;
        }
        rc = cmd_rulings(av + 32);
        if (rc != 0) {
            say("ERR: rulings: the log could not be read, a line is over 16,000 bytes, or RULINGS_LIST.txt could not be written");
            return 2;
        }
        o = put_str(ln, 0, "OK: rulings ");
        o = put_str(ln, o, av + 32);
        o = put_str(ln, o, " lines ");
        o = put_num(ln, o, rl_total);
        o = put_str(ln, o, " selected ");
        o = put_num(ln, o, rl_sel);
        o = put_str(ln, o, " -> RULINGS_LIST.txt");
        ln[o] = 0;
        say(ln);
        return 0;
    }
    if (str_eq(av, "copy")) {
        if (ac != 4) {
            say("ERR: usage: copy <manifest> <from> <to>");
            return 2;
        }
        rc = cmd_copy(av + 32, av + 64, av + 96);
        if (rc == 0) o = put_str(ln, 0, "OK: copy ");
        else o = put_str(ln, 0, "ERR: copy stopped ");
        if (rc != 0) {
            o = put_str(ln, o, cp_why);
            o = put_str(ln, o, " ");
        }
        o = put_str(ln, o, av + 32);
        o = put_str(ln, o, " matched ");
        o = put_num(ln, o, cp_matched);
        o = put_str(ln, o, " copied ");
        o = put_num(ln, o, cp_copied);
        o = put_str(ln, o, " same ");
        o = put_num(ln, o, cp_same);
        o = put_str(ln, o, " held ");
        o = put_num(ln, o, cp_held);
        o = put_str(ln, o, " -> COPY_REPORT.txt");
        if (rc == 0) o = put_str(ln, o, " MANIFEST_ADD.txt");
        ln[o] = 0;
        say(ln);
        if (rc != 0) return 2;
        return 0;
    }
    if (str_eq(av, "zip")) {
        if (ac != 2) {
            say("ERR: usage: zip <file>");
            return 2;
        }
        rc = cmd_zip(av + 32);
        if (rc == 8) {
            say("ERR: zip file not found or over 1,000,000 bytes");
            return 2;
        }
        if (rc == 7) {
            say("ERR: zip refused (not a zip, a method other than stored or deflate, or a CRC or size mismatch)");
            return 2;
        }
        o = put_str(ln, 0, "OK: zip ");
        o = put_str(ln, o, av + 32);
        o = put_str(ln, o, " files ");
        o = put_num(ln, o, nfiles);
        o = put_str(ln, o, " nested_zips ");
        o = put_num(ln, o, nnested);
        o = put_str(ln, o, " bytes ");
        o = put_num(ln, o, zlen);
        o = put_str(ln, o, " -> ZIP_LIST.sha256");
        ln[o] = 0;
        say(ln);
        return 0;
    }
    if (str_eq(av, "check")) {
        if (ac != 2) {
            say("ERR: usage: check <manifest>");
            return 2;
        }
        rc = cmd_check(av + 32);
        if (rc == 8) {
            say("ERR: manifest not found, too big, or a file could not be written");
            return 2;
        }
        if (rc == 7) {
            say("ERR: manifest refused (a line is not <64 hex>  <path>, too many files, or a path twice)");
            return 2;
        }
        if (rc == 2) o = put_str(ln, 0, "ERR: check ");
        else o = put_str(ln, 0, "OK: check ");
        o = put_str(ln, o, av + 32);
        o = put_str(ln, o, " files ");
        o = put_num(ln, o, nent);
        o = put_str(ln, o, " same ");
        o = put_num(ln, o, c_same);
        o = put_str(ln, o, " changed ");
        o = put_num(ln, o, c_changed);
        o = put_str(ln, o, " added ");
        o = put_num(ln, o, c_added);
        o = put_str(ln, o, " missing ");
        o = put_num(ln, o, c_missing);
        o = put_str(ln, o, " empty ");
        o = put_num(ln, o, c_empty);
        o = put_str(ln, o, " text_no_final_newline ");
        o = put_num(ln, o, c_nonl);
        if (mhex[0] != 0) {
            o = put_str(ln, o, " resealed ");
            o = put_str(ln, o, mhex);
        }
        o = put_str(ln, o, " -> KCT_MANIFEST_REPORT.txt");
        ln[o] = 0;
        say(ln);
        return rc;
    }
    o = put_str(ln, 0, "ERR: unknown command '");
    o = put_str(ln, o, av);
    o = put_str(ln, o, "'; try 'help'");
    ln[o] = 0;
    say(ln);
    return 2;
}

long main()
{
    long r;
    long at;
    long rc;
    long worst;
    k_init();
    tables_init();
    logfd = sys_open("CSHELL_LOG.txt", 1089, 420);
    cinlen = 0;
    r = sys_read(0, cin, 65000);
    while (r > 0) {
        cinlen += r;
        if (cinlen >= 65000) {
            say("ERR: more than 65,000 bytes of commands");
            return 2;
        }
        r = sys_read(0, cin + cinlen, 65000 - cinlen);
    }
    worst = 0;
    at = 0;
    while (at < cinlen) {
        rc = exec_line(at);
        if (rc > worst) worst = rc;
        while (at < cinlen && cin[at] != 10) at++;
        at++;
    }
    if (logfd >= 0) sys_close(logfd);
    return worst;
}
