/* CShell 17 (Claude, 2026-11-30, log 952): CShell 16 + back pay - an object handed in again, the same record as the kept
   one, is submitted too (CShell 16 skipped it, so an object kept before 16 was never paid); an ID already on
   REGISTER.txt is not submitted again.
   CShell 16 (Claude, 2026-11-30, log 951): CShell 15 + object pay - a 3d_item kept in a turn, its picture in the bundle,
   its script built and steady, is submitted to the counter as an OBJECT (kct/team/OBJECT_PAY_PLAN_1.txt).
   CShell 15 (Claude, 2026-11-29, log 942): CShell 14 + a script that never built and ran does not keep its name.
   CShell 14 (Claude, 2026-11-29, log 941): CShell 13 + the player's name in all capitals too ("KIMI_2.zip").
   CShell 13 (Claude, 2026-11-28, log 937): CShell 12 (Astra's) + gather takes the numbered copies a phone makes
   ("gemini 2.zip") and plays only a bundle it has never seen - see the gather section.
   CShell 12 review candidate: scoped turn rows, streamed event history, menu mint eligibility and whole register. */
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
   KCT subset: no include, no library, no heap, no float, no cast; syscalls read, write, open, close.
   CSHELL 11 (2026-11-28, kct/team/HOSTING_DESIGN_1.txt ADDENDA 11-12; the Architect: "Go go !"):
     codes <manifest>     every .c and .h the manifest names, in its order -> KCT_CODE_LIST.txt
     atoms <raw>          the compiler's own words for each file (kct/team/tools/kct_atoms.sh keeps them) -> KCT_ATOM_LIST.txt:
                          ATOM (it compiles and takes in no other file - the Architect, log 925), MOLECULE n (it compiles
                          and the compiler took in n files), REFUSED (it does not compile)
     settle <old> <new>   the publish job's check of a state the play job made -> SETTLE_REPORT.txt (exit 0 settled)
     and every turn and coin safe to play again after a stop: the turn reads its start from TURN<n-1>_POSITIONS.txt and
     writes the coin's hand-offs before its chain line; the coin rebuilds EVENTS.txt whole from the turns' own event files
     and keeps the gather's fingerprints before its chain line; gather answers 4 when a turn waits for its coin. */

long sys_read(long fd, char *buf, long n);
long sys_write(long fd, char *buf, long n);
long sys_open(char *path, long flags, long mode);
long sys_close(long fd);

/* Gemini's renderer, a pure wr_ library, answered from our library (kct/lib/kct_world_render.c) */
#include "kct_world_render.c"
#include "kct_autocount_core.c"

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
char tpnm[64];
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

/* ---- manifest check (streaming, 327,680 entries, 24 MB path store, 32 MB+ manifests) ---- */
char ps00[1048576]; char ps01[1048576]; char ps02[1048576]; char ps03[1048576];
char ps04[1048576]; char ps05[1048576]; char ps06[1048576]; char ps07[1048576];
char ps08[1048576]; char ps09[1048576]; char ps10[1048576]; char ps11[1048576];
char ps12[1048576]; char ps13[1048576]; char ps14[1048576]; char ps15[1048576];
char ps16[1048576]; char ps17[1048576]; char ps18[1048576]; char ps19[1048576];
char ps20[1048576]; char ps21[1048576]; char ps22[1048576]; char ps23[1048576];
long ps_cur_blk;
long ps_cur_off;

char ho0[1048576]; char ho1[1048576]; char ho2[1048576]; char ho3[1048576]; char ho4[1048576];
char ho5[1048576]; char ho6[1048576]; char ho7[1048576]; char ho8[1048576]; char ho9[1048576];
char hn0[1048576]; char hn1[1048576]; char hn2[1048576]; char hn3[1048576]; char hn4[1048576];
char hn5[1048576]; char hn6[1048576]; char hn7[1048576]; char hn8[1048576]; char hn9[1048576];

long p_blk[327680];
long p_off[327680];
char m_has_old[327680];
long nent;
long ord[327680];
char mst[327680];
char mo[65536];
long molen;
char mline[8192];
char m_htmp[72];
char m_ntmp[72];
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

/* MESSAGE TABLES (CShell 11): our compiler holds at most 1,024 string literals in one program (m2 error 27) and CShell 10
   already used about 940, so CShell 11's words live in a few long strings, their pieces split by '|'; msg_put copies
   piece n (0, 1, ...) of a table into dst at o. Set once in main by msg_init. */
char *st_tab;
char *sr_tab;
char *at_tab;
char *ds_tab;

long msg_put(char *dst, long o, char *tab, long n)
{
    long i;
    i = 0;
    while (n > 0 && tab[i] != 0) {
        if (tab[i] == '|') n--;
        i++;
    }
    while (tab[i] != 0 && tab[i] != '|') {
        dst[o] = tab[i];
        o++;
        i++;
    }
    return o;
}

long msg_init()
{
    /* settle's reasons, 1 ... 16 (piece n-1) */
    st_tab = "the old TURN_CHAIN.txt is longer than this CShell reads|the new TURN_CHAIN.txt is longer than this CShell reads|the new chain is shorter than the old one|the new chain does not begin with the old one, byte for byte|the old chain does not end with a whole line|a line without its end|not a turn or coin line|a turn out of order|a coin that does not follow its own turn|a receipt the chain names is not in the new state|a receipt in the new state is not the one its chain line names|the chain does not add up|the new chain ends with a turn whose coin has not run|more than one turn added at once|a file the last turn's receipt names does not have its fingerprint|a file the last coin's receipt names does not have its fingerprint";
    /* settle's report words */
    sr_tab = "# SETTLE - written whole by kct_cshell settle | (kct/team/HOSTING_DESIGN_1.txt ADDENDA 11-12): the publish job's check of the state the play job made\n|old chain lines |\nnew chain lines checked |, added |\nVERDICT: SETTLED - the new state may be kept\n|\nVERDICT: REFUSED - | (chain line |)| - nothing may be kept\n|TURN_CHAIN.txt|_RECEIPT.sha256|_COIN_RECEIPT.sha256|SETTLE_REPORT.txt";
    /* the atom list's words */
    at_tab = "ATOM |MOLECULE | includes |REFUSED | lane | m0 |# files | atoms | molecules | refused |# made with MANIFEST.sha256 |# KCT_ATOM_LIST - written whole by kct_cshell atoms from the compiler's own words (kct/team/tools/kct_atoms.sh): every .c and .h the trunk's MANIFEST.sha256 names, judged by our compiler (kct/lane_fixed/kct_cc_lane, then layer5_m0/m0).\n# ATOM = it compiles and our compiler took in no other file (the Architect, log 925: an atom is a file - or a function - that includes no other input file). MOLECULE n = it compiles and the compiler took in n files (its own count, nested ones too). REFUSED = it does not compile (the lane's and m0's exit codes; - = m0 not run).\n|KCT_ATOM_LIST.txt|MANIFEST.sha256|@@KCT_FILE |kct_cc: report includes |KCT_CODE_LIST.txt";
    /* the console's answers for codes, atoms and settle */
    ds_tab = "ERR: usage: codes <manifest> - every .c and .h it names -> KCT_CODE_LIST.txt|ERR: codes: the manifest is not found, has a bad line, or KCT_CODE_LIST.txt could not be written|OK: codes | files | -> KCT_CODE_LIST.txt|ERR: usage: atoms <raw> - the compiler's words kept by kct/team/tools/kct_atoms.sh -> KCT_ATOM_LIST.txt|ERR: atoms: the raw file is not found, a line is too long, or KCT_ATOM_LIST.txt could not be written|OK: atoms | atoms | molecules | refused | -> KCT_ATOM_LIST.txt|ERR: usage: settle <old-state> <new-state> - the publish job's check (kct/team/HOSTING_DESIGN_1.txt ADDENDA 11-12)|ERR: settle: SETTLE_REPORT.txt could not be written|ERR: settle: REFUSED - | (chain line |)| -> SETTLE_REPORT.txt|OK: settle | | old_lines | lines | added | SETTLED -> SETTLE_REPORT.txt";
    return 0;
}

/* piece n of table tab, alone, into ln: for say() */
long msg_say(char *tab, long n)
{
    long o;
    o = msg_put(ln, 0, tab, n);
    ln[o] = 0;
    say(ln);
    return 0;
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

char *ps_arr(long b)
{
    if (b == 0) return ps00;
    if (b == 1) return ps01;
    if (b == 2) return ps02;
    if (b == 3) return ps03;
    if (b == 4) return ps04;
    if (b == 5) return ps05;
    if (b == 6) return ps06;
    if (b == 7) return ps07;
    if (b == 8) return ps08;
    if (b == 9) return ps09;
    if (b == 10) return ps10;
    if (b == 11) return ps11;
    if (b == 12) return ps12;
    if (b == 13) return ps13;
    if (b == 14) return ps14;
    if (b == 15) return ps15;
    if (b == 16) return ps16;
    if (b == 17) return ps17;
    if (b == 18) return ps18;
    if (b == 19) return ps19;
    if (b == 20) return ps20;
    if (b == 21) return ps21;
    if (b == 22) return ps22;
    return ps23;
}

char *ho_arr(long b)
{
    if (b == 0) return ho0;
    if (b == 1) return ho1;
    if (b == 2) return ho2;
    if (b == 3) return ho3;
    if (b == 4) return ho4;
    if (b == 5) return ho5;
    if (b == 6) return ho6;
    if (b == 7) return ho7;
    if (b == 8) return ho8;
    return ho9;
}

char *hn_arr(long b)
{
    if (b == 0) return hn0;
    if (b == 1) return hn1;
    if (b == 2) return hn2;
    if (b == 3) return hn3;
    if (b == 4) return hn4;
    if (b == 5) return hn5;
    if (b == 6) return hn6;
    if (b == 7) return hn7;
    if (b == 8) return hn8;
    return hn9;
}

char *m_path(long e)
{
    return ps_arr(p_blk[e]) + p_off[e];
}

char *m_old_raw(long e)
{
    return ho_arr(e / 32768) + (e % 32768) * 32;
}

char *m_new_raw(long e)
{
    return hn_arr(e / 32768) + (e % 32768) * 32;
}

long m_hval(long c)
{
    if (c >= '0' && c <= '9') return c - '0';
    if (c >= 'a' && c <= 'f') return c - 'a' + 10;
    return -1;
}

long m_hex_to_raw(char *hx, char *raw)
{
    long i;
    long a;
    long b;
    i = 0;
    while (i < 32) {
        a = m_hval(hx[2 * i] & 255);
        b = m_hval(hx[2 * i + 1] & 255);
        if (a < 0 || b < 0) return -1;
        raw[i] = a * 16 + b;
        i++;
    }
    return 0;
}

void m_raw_to_hex(char *raw, char *hx)
{
    long i;
    long v;
    long hi;
    long lo;
    i = 0;
    while (i < 32) {
        v = raw[i] & 255;
        hi = v / 16;
        lo = v % 16;
        if (hi < 10) hx[2 * i] = 48 + hi;
        else hx[2 * i] = 87 + hi;
        if (lo < 10) hx[2 * i + 1] = 48 + lo;
        else hx[2 * i + 1] = 87 + lo;
        i++;
    }
    hx[64] = 0;
}

long m_store_path(long e, char *s, long len)
{
    char *dst;
    long i;
    if (len <= 0 || len >= 8000) return -1;
    if (ps_cur_off + len + 1 > 1048576) {
        ps_cur_blk++;
        ps_cur_off = 0;
    }
    if (ps_cur_blk >= 24) return -1;
    p_blk[e] = ps_cur_blk;
    p_off[e] = ps_cur_off;
    dst = ps_arr(ps_cur_blk) + ps_cur_off;
    i = 0;
    while (i < len) {
        dst[i] = s[i];
        i++;
    }
    dst[len] = 0;
    ps_cur_off += len + 1;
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
    o = put_str(ln, o, m_path(e));
    ln[o] = 10;
    o++;
    sys_write(mrep, ln, o);
    return 0;
}

long pcmp_e(long ea, long eb)
{
    char *pa;
    char *pb;
    long i;
    long a;
    long b;
    pa = m_path(ea);
    pb = m_path(eb);
    i = 0;
    while (1) {
        a = pa[i] & 255;
        b = pb[i] & 255;
        if (a != b) return a - b;
        if (a == 0) return 0;
        i++;
    }
    return 0;
}

long is_hex(long c)
{
    if (c >= '0' && c <= '9') return 1;
    if (c >= 'a' && c <= 'f') return 1;
    return 0;
}

/* Streaming manifest reader: reads in 64 KB chunks, stores 32-byte raw hash + path in 1 MB blocks.
 * Returns: 0 ok, 7 bad line or too many, 8 not found or read error. */
long mparse(char *path)
{
    long fd;
    long r;
    long i;
    long llen;
    fd = sys_open(path, 0, 0);
    if (fd < 0) return 8;
    nent = 0;
    ps_cur_blk = 0;
    ps_cur_off = 0;
    llen = 0;
    r = sys_read(fd, fbuf, 65536);
    while (r > 0) {
        i = 0;
        while (i < r) {
            if (fbuf[i] == 10) {
                if (nent >= 327680 || llen < 67 || mline[64] != 32 || mline[65] != 32) {
                    sys_close(fd);
                    return 7;
                }
                if (m_hex_to_raw(mline, m_old_raw(nent)) < 0) {
                    sys_close(fd);
                    return 7;
                }
                m_has_old[nent] = 1;
                if (m_store_path(nent, mline + 66, llen - 66) < 0) {
                    sys_close(fd);
                    return 7;
                }
                nent++;
                llen = 0;
            } else {
                if (llen >= 8190) {
                    sys_close(fd);
                    return 7;
                }
                mline[llen] = fbuf[i];
                llen++;
            }
            i++;
        }
        r = sys_read(fd, fbuf, 65536);
    }
    sys_close(fd);
    if (r < 0) return 8;
    if (llen != 0) return 7;
    return 0;
}

void m_sift(long start, long end)
{
    long root;
    long child;
    long swap;
    long tmp;
    root = start;
    while (root * 2 + 1 <= end) {
        child = root * 2 + 1;
        swap = root;
        if (pcmp_e(ord[swap], ord[child]) < 0) swap = child;
        if (child + 1 <= end && pcmp_e(ord[swap], ord[child + 1]) < 0) swap = child + 1;
        if (swap == root) return;
        tmp = ord[root];
        ord[root] = ord[swap];
        ord[swap] = tmp;
        root = swap;
    }
}

/* O(N log N) heapsort of ord[0..nent-1]; returns 1 if duplicate path found, 0 otherwise */
long m_sort_check_dups(void)
{
    long i;
    long end;
    long tmp;
    i = 0;
    while (i < nent) {
        ord[i] = i;
        i++;
    }
    if (nent < 2) return 0;
    i = (nent - 2) / 2;
    while (i >= 0) {
        m_sift(i, nent - 1);
        i--;
    }
    end = nent - 1;
    while (end > 0) {
        tmp = ord[end];
        ord[end] = ord[0];
        ord[0] = tmp;
        end--;
        m_sift(0, end);
    }
    i = 1;
    while (i < nent) {
        if (pcmp_e(ord[i - 1], ord[i]) == 0) return 1;
        i++;
    }
    return 0;
}

long m_flush(long fd)
{
    long i;
    long r;
    if (molen <= 0) return 0;
    sha_feed(mo, molen);
    i = 0;
    while (i < molen) {
        r = sys_write(fd, mo + i, molen - i);
        if (r <= 0) return -1;
        i += r;
    }
    molen = 0;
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
    long diff;
    long llen;
    long first_line;
    char *oraw;
    char *nraw;
    r = mparse(path);
    if (r != 0) return r;
    update = 0;
    fd = sys_open("MANIFEST_ADD.txt", 0, 0);
    if (fd >= 0) {
        llen = 0;
        first_line = 1;
        r = sys_read(fd, fbuf, 65536);
        while (r > 0) {
            i = 0;
            while (i < r) {
                if (fbuf[i] == 10) {
                    if (first_line) {
                        first_line = 0;
                        if (llen == 6 && mline[0] == 'R' && mline[1] == 'E' && mline[2] == 'S' &&
                            mline[3] == 'E' && mline[4] == 'A' && mline[5] == 'L') {
                            update = 1;
                        } else {
                            sys_close(fd);
                            fd = -1;
                            break;
                        }
                    } else if (llen > 0) {
                        if (nent >= 327680) { sys_close(fd); return 7; }
                        m_has_old[nent] = 0;
                        if (m_store_path(nent, mline, llen) < 0) { sys_close(fd); return 7; }
                        nent++;
                    }
                    llen = 0;
                } else {
                    if (llen >= 8190) { sys_close(fd); return 7; }
                    mline[llen] = fbuf[i];
                    llen++;
                }
                i++;
            }
            if (fd < 0) break;
            r = sys_read(fd, fbuf, 65536);
        }
        if (fd >= 0) {
            sys_close(fd);
            if (r < 0) return 7;
            if (update && llen > 0) {
                if (nent >= 327680) return 7;
                m_has_old[nent] = 0;
                if (m_store_path(nent, mline, llen) < 0) return 7;
                nent++;
            }
        }
    }
    if (m_sort_check_dups()) return 7;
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
        if (hash_file(m_path(e), m_ntmp) < 0) {
            mst[e] = 3;
            c_missing++;
            mreport("MISSING", -1, e);
        } else {
            m_ntmp[64] = 0;
            nraw = m_new_raw(e);
            m_hex_to_raw(m_ntmp, nraw);
            if (m_has_old[e] == 0) {
                mst[e] = 2;
                c_added++;
                mreport("ADDED", -1, e);
            } else {
                oraw = m_old_raw(e);
                diff = 0;
                j = 0;
                while (j < 32) {
                    if (oraw[j] != nraw[j]) diff = 1;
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
        fd = sys_open(path, 577, 420);
        if (fd < 0) return 8;
        sha_init();
        molen = 0;
        i = 0;
        while (i < nent) {
            e = ord[i];
            m_raw_to_hex(m_new_raw(e), m_ntmp);
            j = 0;
            while (j < 64) {
                mo[molen] = m_ntmp[j];
                molen++;
                j++;
            }
            mo[molen] = 32;
            molen++;
            mo[molen] = 32;
            molen++;
            molen = put_str(mo, molen, m_path(e));
            mo[molen] = 10;
            molen++;
            if (molen > 57000) {
                if (m_flush(fd) < 0) { sys_close(fd); return 8; }
            }
            i++;
        }
        if (m_flush(fd) < 0) { sys_close(fd); return 8; }
        sys_close(fd);
        fd = sys_open("MANIFEST_ADD.txt", 577, 420);
        if (fd >= 0) sys_close(fd);
        sha_final(mhex);
        mhex[64] = 0;
    }
    return code;
}

/* ================= copy: a manifest's files from one folder into another, whole and checked ================= */

long starts_with(char *p, char *pre)
{
    long i;
    i = 0;
    while (pre[i] != 0) {
        if (p[i] != pre[i]) return 0;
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
    char *src;
    o = put_str(cpath, 0, to);
    src = m_path(e) + flen;
    i = 0;
    while (src[i] != 0) {
        if (o >= 8000) return -1;
        cpath[o] = src[i];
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
long is_held(char *p)
{
    long i;
    long k;
    i = 0;
    while (i < holdlen) {
        k = 0;
        while (i + k < holdlen && hold[i + k] != 10 && p[k] == hold[i + k]) k++;
        if ((i + k >= holdlen || hold[i + k] == 10) && p[k] == 0 && k > 0) return 1;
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
            flen = starts_with(m_path(e), from);
            if (flen > 0 && is_held(m_path(e))) {
                if (pass == 1) cp_matched++;
                if (pass == 2) {
                    cp_held++;
                    cline("HELD", m_path(e));
                }
            } else if (flen > 0) {
                if (pass == 1) cp_matched++;
                dl = cp_dest(e, flen, to);
                n = read_file(m_path(e), cbuf, 1048000);
                if (dl < 0) {
                    cp_stop = 7;
                    cp_why = "PATH_TOO_LONG";
                    cline(cp_why, m_path(e));
                } else if (n < 0) {
                    cp_stop = 8;
                    cp_why = "SOURCE_UNREADABLE_OR_OVER_1MB";
                    cline(cp_why, m_path(e));
                } else {
                    sha_init();
                    sha_feed(cbuf, n);
                    sha_final(sh);
                    m = read_file(cpath, dbuf, 1048000);
                    m_raw_to_hex(m_old_raw(e), m_htmp);
                    if (same_bytes(sh, m_htmp, 64) == 0) {
                        cp_stop = 9;
                        cp_why = "SOURCE_CHANGED";
                        cline(cp_why, m_path(e));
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
                else if (which == 3) at_line(n, out);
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
        else if (which == 3) at_line(n, out);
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
        flen = starts_with(m_path(e), from);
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
    long r; long e; long n; long out; char *mp;
    r = mparse(man);
    if (r != 0) return r;
    out = sys_open("KCT_LOAD_LIST.txt", 577, 420);
    if (out < 0) return 8;
    ou_n = 0; e = 0;
    while (e < nent) {
        mp = m_path(e);
        if (starts_with(mp, "kct/lib/") || starts_with(mp, "kct/gnu/")) {
            n = 0;
            while (mp[n] != 0) n++;
            if (n > 2 && mp[n - 2] == '.' && (mp[n - 1] == 'c' || mp[n - 1] == 'h')) {
                sys_write(out, mp, n);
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

/* ================= the atom list (CShell 11): our compiler says which files are atoms =================
   The Architect, 2026-11-28 (log 925): "An atom is a file that #includes no other file" - "It could be a function ! If it
   includes no other input files". codes <manifest> lists every .c and .h the manifest names; kct/team/tools/kct_atoms.sh
   runs each through the frozen chain and keeps the compiler's own words whole, behind a line "@@KCT_FILE <lane> <m0 or ->
   <path>", in KCT_ATOM_RAW.txt; atoms <raw> reads them and writes one line a file. The compiler is the judge: an include
   it took in (nested ones too) is counted in its own line "kct_cc: report includes N ..."; no such line, nothing taken in.
   Never a text search (log 359). */
long cd_n;
long at_have;
long at_lane;
long at_m0;
long at_inc;
char at_path[4200];
long at_files;
long at_atoms;
long at_mols;
long at_refs;
char atb[8400];
char at_mhex[72];

long cmd_codes(char *man)
{
    long r;
    long e;
    long off;
    long n;
    long out;
    r = mparse(man);
    if (r != 0) return r;
    n = msg_put(atb, 0, at_tab, 16);
    atb[n] = 0;
    out = sys_open(atb, 577, 420);
    if (out < 0) return 8;
    cd_n = 0;
    e = 0;
    while (e < nent) {
        /* streaming path */
        n = 0;
            while (m_path(e)[n] != 0) n++;
        if (n > 2 && m_path(e)[n - 2] == '.' && (m_path(e)[n - 1] == 'c' || m_path(e)[n - 1] == 'h')) {
                sys_write(out, m_path(e), n);
            sys_write(out, "\n", 1);
            cd_n++;
        }
        e++;
    }
    sys_close(out);
    return 0;
}

/* lbuf[*at..) up to a space or n: its digits as a number; "-" (m0 not run) is -1 */
long at_word;
long at_num(long n)
{
    long v;
    long any;
    v = 0;
    any = 0;
    if (at_word < n && lbuf[at_word] == '-') {
        at_word++;
        v = -1;
        any = 1;
    }
    while (at_word < n && lbuf[at_word] >= '0' && lbuf[at_word] <= '9') {
        v = v * 10 + (lbuf[at_word] - '0');
        at_word++;
        any = 1;
    }
    if (any == 0) return -2;
    if (at_word < n && lbuf[at_word] == ' ') at_word++;
    return v;
}

long at_emit(long out)
{
    long o;
    if (at_have == 0) return 0;
    at_files++;
    if (at_lane == 0 && at_m0 == 0 && at_inc == 0) {
        o = msg_put(atb, 0, at_tab, 0);
        o = put_str(atb, o, at_path);
        at_atoms++;
    } else if (at_lane == 0 && at_m0 == 0) {
        o = msg_put(atb, 0, at_tab, 1);
        o = put_str(atb, o, at_path);
        o = msg_put(atb, o, at_tab, 2);
        o = put_num(atb, o, at_inc);
        at_mols++;
    } else {
        o = msg_put(atb, 0, at_tab, 3);
        o = put_str(atb, o, at_path);
        o = msg_put(atb, o, at_tab, 4);
        o = put_num(atb, o, at_lane);
        o = msg_put(atb, o, at_tab, 5);
        if (at_m0 < 0) {
            atb[o] = '-';
            o++;
        } else {
            o = put_num(atb, o, at_m0);
        }
        at_refs++;
    }
    atb[o] = 10;
    o++;
    sys_write(out, atb, o);
    at_have = 0;
    return 0;
}

/* one line of KCT_ATOM_RAW.txt: a file's marker line, or one of the compiler's own lines about it */
long at_line(long n, long out)
{
    long k;
    if (n > 11 && same_bytes(lbuf, "@@KCT_FILE ", 11)) {
        at_emit(out);
        at_word = 11;
        at_lane = at_num(n);
        at_m0 = at_num(n);
        k = 0;
        while (at_word + k < n && k < 4100) {
            at_path[k] = lbuf[at_word + k];
            k++;
        }
        at_path[k] = 0;
        at_inc = 0;
        at_have = 1;
        if (at_lane < 0 || at_m0 < -1 || k == 0) at_lane = 999;
        return 0;
    }
    if (at_have && n > 24 && same_bytes(lbuf, "kct_cc: report includes ", 24)) {
        at_word = 24;
        k = at_num(n);
        if (k >= 0) at_inc = k;
    }
    return 0;
}

long cmd_atoms(char *raw)
{
    long out;
    long r;
    long o;
    long fd;
    long k;
    fd = sys_open(raw, 0, 0);
    if (fd < 0) return 6;
    sys_close(fd);
    o = msg_put(atb, 0, at_tab, 12);
    atb[o] = 0;
    out = sys_open(atb, 577, 420);
    if (out < 0) return 8;
    o = msg_put(atb, 0, at_tab, 13);
    atb[o] = 0;
    k = hash_file(atb, at_mhex);
    o = msg_put(atb, 0, at_tab, 11);
    if (k == 0) {
        at_mhex[64] = 0;
        o = msg_put(atb, o, at_tab, 10);
        o = put_str(atb, o, at_mhex);
        atb[o] = 10;
        o++;
    }
    sys_write(out, atb, o);
    at_have = 0;
    at_files = 0;
    at_atoms = 0;
    at_mols = 0;
    at_refs = 0;
    r = each_line(raw, 3, out);
    at_emit(out);
    o = msg_put(atb, 0, at_tab, 6);
    o = put_num(atb, o, at_files);
    o = msg_put(atb, o, at_tab, 7);
    o = put_num(atb, o, at_atoms);
    o = msg_put(atb, o, at_tab, 8);
    o = put_num(atb, o, at_mols);
    o = msg_put(atb, o, at_tab, 9);
    o = put_num(atb, o, at_refs);
    atb[o] = 10;
    o++;
    sys_write(out, atb, o);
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
/* ===== the coin, step 1 (COIN_WIRING_DESIGN_1): scripts/<name>.c and market.txt, each only in its owner's bundle ===== */
char tsub[65536];
long tsublen;
char tmk[65536];
long tmklen;
char tacc[8192];
long tacclen;
long tmseen[8];
long tbuild;
long tsubn;
long tacn;

long tc_add(char *dst, long at, long cap, char *s, long n)
{
    long i;
    i = 0;
    while (i < n && at < cap - 2) {
        dst[at] = s[i];
        at++;
        i++;
    }
    return at;
}

long tc_slen(char *s)
{
    long n;
    n = 0;
    while (s[n] != 0) n++;
    return n;
}

/* the player whose folder name is s[0..len), or -1 */
long tc_player(char *s, long len)
{
    long p;
    p = 0;
    while (p < 6) {
        if (len == pl_len(p) && same_bytes(s, plo + p * 8, len)) return p;
        p++;
    }
    return -1;
}

/* the owner of the item at pth: the bundle it sits in - inside a bundle zip, the bundle named for that zip (tcont);
   else the FIRST folder of its path (gemini/... is Gemini's bundle, whatever folders lie deeper); -1 if none */
long tc_owner()
{
    long fe;
    if (t_depth == 1) return tc_player(tcont, tc_slen(tcont));
    fe = 0;
    while (pth[fe] != 0 && pth[fe] != '/') fe++;
    if (pth[fe] != '/' || fe == 0) return -1;
    return tc_player(pth, fe);
}

/* an entity name: a lowercase letter, then lowercase letters, digits or _, at most 24 */
long tc_name_ok(char *s, long n)
{
    long i;
    if (n < 1 || n > 24) return 0;
    if (s[0] < 'a' || s[0] > 'z') return 0;
    i = 1;
    while (i < n) {
        if (!((s[i] >= 'a' && s[i] <= 'z') || (s[i] >= '0' && s[i] <= '9') || s[i] == '_')) return 0;
        i++;
    }
    return 1;
}

/* the probe unit build/unit_<name>.c from lbuf[0..len), written whole */
long k_unit(char *nm, long nl, long len)
{
    long o;
    long fd;
    o = put_str(cpath, 0, "build/unit_");
    o = tc_add(cpath, o, 8192, nm, nl);
    o = put_str(cpath, o, ".c");
    cpath[o] = 0;
    fd = sys_open(cpath, 577, 420);
    if (fd < 0) return -1;
    sys_write(fd, lbuf, len);
    sys_close(fd);
    return 0;
}

/* dbuf[o..): the name, then s */
long k_nm(long o, char *nm, long nl, char *s)
{
    o = tc_add(dbuf, o, 1048576, nm, nl);
    o = put_str(dbuf, o, s);
    return o;
}

/* the three stages of one build (ab "_a" or "_b") of script nm, as lines of build/BUILD.sh */
long k_build(long o, char *nm, long nl, char *ab)
{
    o = put_str(dbuf, o, "\"$K\" < unit_");
    o = k_nm(o, nm, nl, ".c > ");
    o = k_nm(o, nm, nl, ab);
    o = put_str(dbuf, o, ".m1 2> ");
    o = k_nm(o, nm, nl, ab);
    o = put_str(dbuf, o, ".lane.txt; echo $? > ");
    o = k_nm(o, nm, nl, ab);
    o = put_str(dbuf, o, ".lane.rc\n\"$M\" < ");
    o = k_nm(o, nm, nl, ab);
    o = put_str(dbuf, o, ".m1 > ");
    o = k_nm(o, nm, nl, ab);
    o = put_str(dbuf, o, ".hex2 2> ");
    o = k_nm(o, nm, nl, ab);
    o = put_str(dbuf, o, ".m0.txt; echo $? > ");
    o = k_nm(o, nm, nl, ab);
    o = put_str(dbuf, o, ".m0.rc\n\"$H\" < ");
    o = k_nm(o, nm, nl, ab);
    o = put_str(dbuf, o, ".hex2 > ");
    o = k_nm(o, nm, nl, ab);
    o = put_str(dbuf, o, ".elf 2> ");
    o = k_nm(o, nm, nl, ab);
    o = put_str(dbuf, o, ".hex2.txt; echo $? > ");
    o = k_nm(o, nm, nl, ab);
    o = put_str(dbuf, o, ".hex2.rc\n");
    return o;
}

long tc_market(char *c, long n, long b)
{
    long p;
    long i;
    long j;
    long k;
    p = tc_owner();
    if (p < 0) {
        tviol("REFUSED: a market.txt not inside a player's own bundle: ", pth);
        return 0;
    }
    if (tmseen[p]) {
        tviol("REFUSED: a second market.txt for one player: ", pth);
        return 0;
    }
    tmseen[p] = 1;
    if (n > 8000) {
        tviol("REFUSED: a market.txt over 8,000 bytes: ", pth);
        return 0;
    }
    i = 0;
    while (i < n) {
        j = i;
        while (j < n && c[j] != 10 && c[j] != 13) j++;
        k = 0;
        if (j - i > 7 && same_bytes(c + i, "ACCUSE ", 7)) {
            k = i + 7;
            while (k < j && c[k] != ' ') k++;
            if (tc_name_ok(c + i + 7, k - i - 7) == 0) k = 0;
        }
        if (k > 0 && tacn >= 64) {
            /* the cap keeps the accusations and their fresh runs in step: the line is filed here and goes no further */
            tviol("REFUSED: more than 64 accusations in one turn; this one dropped, from the market of ", pmk + p * 8);
        } else if (j > i) {
            tmklen = tc_add(tmk, tmklen, 65536, pmk + p * 8, tc_slen(pmk + p * 8));
            tmklen = tc_add(tmk, tmklen, 65536, " ", 1);
            tmklen = tc_add(tmk, tmklen, 65536, c + i, j - i);
            tmklen = tc_add(tmk, tmklen, 65536, "\n", 1);
            if (k > 0) {
                tacclen = tc_add(tacc, tacclen, 8192, c + i + 7, k - i - 7);
                tacclen = tc_add(tacc, tacclen, 8192, "\n", 1);
                tacn++;
            }
        }
        i = j + 1;
    }
    return 0;
}

/* CShell 15 (the Architect, log 942: a script that never built does not keep its name): 1 when the name nm[0..nl) is
   held - it is on REGISTER.txt (it built and ran in an earlier turn), another script of this turn has it, or the
   register exists but cannot be read whole; 0 when its old kct_sub_ file is only a failed script's and may be replaced */
char treg[1048576];
long tc_held(char *nm, long nl)
{
    long r;
    long i;
    long j;
    i = 0;
    while (i < tsublen) {
        j = i;
        while (j < tsublen && tsub[j] != 32) j++;
        j++;
        if (j + nl < tsublen && same_bytes(tsub + j, nm, nl) && tsub[j + nl] == 10) return 1;
        while (j < tsublen && tsub[j] != 10) j++;
        i = j + 1;
    }
    r = read_file("REGISTER.txt", treg, 1048000);
    if (r < 0) {
        r = sys_open("REGISTER.txt", 0, 0);
        if (r >= 0) {
            sys_close(r);
            return 1;
        }
        return 0;
    }
    i = 0;
    while (i < r) {
        if (i + nl + 1 < r && same_bytes(treg + i, nm, nl) && treg[i + nl] == 32 && treg[i + nl + 1] == 124) return 1;
        while (i < r && treg[i] != 10) i++;
        i++;
    }
    return 0;
}

long tc_script(char *c, long n, long b, long plen)
{
    long p;
    long nl;
    long o;
    long fd;
    p = tc_owner();
    if (p < 0) {
        tviol("REFUSED: a script not inside a player's own bundle: ", pth);
        return 0;
    }
    if (p == 5) {
        tviol("REFUSED: the Architect does not play for coin: ", pth);
        return 0;
    }
    if (tbuild == 0) {
        tviol("REFUSED: no build folder (build/kct/lib) in the state folder - run the turn with kct_turn.sh: ", pth);
        return 0;
    }
    nl = plen - 2 - b;
    if (tc_name_ok(pth + b, nl) == 0) {
        tviol("REFUSED: a script name must be a lowercase letter then letters, digits or _, at most 24: ", pth);
        return 0;
    }
    if (n > 65000) {
        tviol("REFUSED: a script over 65,000 bytes: ", pth);
        return 0;
    }
    if (tsubn >= 64) {
        tviol("REFUSED: more than 64 scripts in one turn: ", pth);
        return 0;
    }
    o = put_str(cpath, 0, "build/kct/lib/kct_sub_");
    o = tc_add(cpath, o, 8192, pth + b, nl);
    o = put_str(cpath, o, ".c");
    cpath[o] = 0;
    fd = sys_open(cpath, 193, 420);
    if (fd < 0 && tc_held(pth + b, nl) == 0) fd = sys_open(cpath, 577, 420);
    if (fd < 0) {
        tviol("REFUSED: that script name is already taken (first come, first served): ", pth);
        return 0;
    }
    if (n > 0) sys_write(fd, c, n);
    sys_close(fd);
    o = put_str(lbuf, 0, "#include \"kct_sub_");
    o = tc_add(lbuf, o, 16384, pth + b, nl);
    o = put_str(lbuf, o, ".c\"\nlong sol_eval(long x)\n{\n    return fn_");
    o = tc_add(lbuf, o, 16384, pth + b, nl);
    o = put_str(lbuf, o, "(x);\n}\n#include \"kct_shared_probe.c\"\n");
    if (k_unit(pth + b, nl, o) < 0) {
        tviol("NOT BUILT: the probe unit could not be written in build/ (the state folder's fault, not the player's): ", pth);
        return 0;
    }
    tsubn++;
    tsublen = tc_add(tsub, tsublen, 65536, pmk + p * 8, tc_slen(pmk + p * 8));
    tsublen = tc_add(tsub, tsublen, 65536, " ", 1);
    tsublen = tc_add(tsub, tsublen, 65536, pth + b, nl);
    tsublen = tc_add(tsub, tsublen, 65536, "\n", 1);
    return 0;
}

/* ================= the menu (kct/team/MENU_WIRING_DESIGN_1.txt and its ADDENDUM 1 - PROPOSED for Captain Astra) =================
   <player>/menu.cml.xml in a player's own bundle: records (each thing once - an ID, a name, a type, its files) and place
   lines (an item by its ID, and where it stands). Each record and each place is checked on its own; what fails is filed in
   TURN<n>_VIOLATIONS.txt, the rest is kept as MENU_<player>.cml.xml, written whole. A place may stand another player's item
   (the Architect: "You don't have to ban on ID you can charge on ID per unit"): the copies beyond those its player owns
   are bought, at the price the item's maker posted in an earlier turn - UNIT lines for the coin; what each player owns is
   the owned list, OWNED.txt (the Architect: "make an owned list and they get to use the owned list").
   SIZED FOR THOUSANDS (ADDENDUM 3): a menu handed in ADDS to the player's kept menu - a record with a new ID is kept, one
   the same as a kept record is nothing new, one that differs from a kept record of its ID is refused (an ID is
   permanent); the places of a menu that holds <world> or <place> replace the player's places. An ID is a letter and a
   number: three digits below 1000, from 1000 up no leading 0, at most six digits. */
/* each player's kept menu, up to 1,048,576 bytes - one array a player, because our compiler takes at most 1,048,576
   elements in one array (m2, die 22) */
char km0[1048576];
char km1[1048576];
char km2[1048576];
char km3[1048576];
char km4[1048576];
char km5[1048576];
long tmnl[8];
long tmn_new[8];
/* the menu each player handed in this turn */
char thand[393216];
long thnl[8];
char tpaths[262144];
long tpathslen;
long tpre;
char mnb[1048576];
long mnblen;
char mfb[1048576];
/* the record table: every kept record of every player; msrc 0 a record of the kept menu (km_base), 1 handed in (thand) */
char mid[65536];
long mown[8192];
long mtyp[8192];
long mfrm[8192];
long mpx[8192];
long mpy[8192];
long mpz[8192];
char mnam[262144];
long mrs[8192];
long msrc[8192];
long msrc_cur;
long mn_n;
/* CShell 16 (object pay, kct/team/OBJECT_PAY_PLAN_1.txt): every file of this turn's zip with its SHA-256 ("<sha> <path>"
   lines, the path as tpaths writes it), and the objects kept this turn ("<Player> <ID> <script> <picture sha or ->") */
char tfp[524288];
long tfplen;
char tfphex[72];
char tob[65536];
long toblen;
long tpathsat;
/* the price list (ITEM_PRICES.txt) and the owned list (OWNED.txt) */
char ipid[65536];
long ippr[8192];
long ipn;
long owpl[16384];
char owid[131072];
long owc[16384];
long ow_n;
/* this turn's copies bought, as UNIT lines; one player's needs while its places are read */
char tun[262144];
long tunlen;
long nid[1024];
long ncnt[1024];
long nneed;
/* the record or place being read; rsame: the kept record a handed-in record repeats, or -1 */
long rsame;
char rid[8];
long ridl;
long rnm;
long rnml;
long rtype;
long rform;
long rpx;
long rpy;
long rpz;
long rpo[16];
long rpl[16];
long rpk[16];
long rnp;
long rdo;
long rdl;
long rmo;
long rml;
long rseen;
long rbad;
char rwb[256];
char rwm[256];
long tga;
long tgb;
long tva;
long tvb;
long tk_e;
long pit;
long plx;
long ply;
long plz;

/* player p's kept menu text */
char *km_base(long p)
{
    if (p == 0) return km0;
    if (p == 1) return km1;
    if (p == 2) return km2;
    if (p == 3) return km3;
    if (p == 4) return km4;
    return km5;
}

/* the letter of player p's IDs: G Gemini, O Opus, K Kimi, S Sol, A Astra, T the Architect */
long ml_letter(long p)
{
    if (p == 0) return 'G';
    if (p == 1) return 'O';
    if (p == 2) return 'K';
    if (p == 3) return 'S';
    if (p == 4) return 'A';
    if (p == 5) return 'T';
    return 0;
}

/* 1 when q[0..n) is wholly one ID: a capital letter and a number - three digits below 1000 (O002), from 1000 up the
   number with no leading 0 (O1000), at most six digits - so every item has exactly one spelling (ADDENDUM 3) */
long mp_idok(char *q, long n)
{
    long k;
    if (n < 4 || n > 7) return 0;
    if (q[0] < 'A' || q[0] > 'Z') return 0;
    k = 1;
    while (k < n) {
        if (q[k] < '0' || q[k] > '9') return 0;
        k++;
    }
    if (n > 4 && q[1] == '0') return 0;
    return 1;
}

/* the length of the ID at q: its letter and the digits after it (in a text an ID ends where its digits end) */
long mp_idspan(char *q)
{
    long k;
    if (q[0] < 'A' || q[0] > 'Z') return 0;
    k = 1;
    while (k < 8 && q[k] >= '0' && q[k] <= '9') k++;
    return k;
}

/* 1 when the kept ID a (in its slot, ending in 0) is the ID at q */
long id_same(char *a, char *q)
{
    long k;
    k = 0;
    while (k < 8 && a[k] != 0 && a[k] == q[k]) k++;
    if (k == 0 || a[k] != 0) return 0;
    if (q[k] >= '0' && q[k] <= '9') return 0;
    return 1;
}

/* every file of this turn's zip as <owner>/<its path in the bundle>, one a line: what a new menu's paths are checked
   against (inside a bundle zip, the bundle's folder name is put in front unless the path already begins with it) */
long tm_path(long plen)
{
    long p;
    long s;
    long ol;
    p = tc_owner();
    if (p < 0) return 0;
    if (tpathslen + plen + 80 > 262000) return 0;
    tpathsat = tpathslen;
    if (t_depth == 1) {
        s = tpre;
        ol = pl_len(p);
        if (!(plen - s > ol && same_bytes(pth + s, plo + p * 8, ol) && pth[s + ol] == '/')) {
            tpathslen = tc_add(tpaths, tpathslen, 262144, plo + p * 8, ol);
            tpaths[tpathslen] = '/';
            tpathslen++;
        }
        tpathslen = tc_add(tpaths, tpathslen, 262144, pth + s, plen - s);
    } else {
        tpathslen = tc_add(tpaths, tpathslen, 262144, pth, plen);
    }
    tpaths[tpathslen] = 10;
    tpathslen++;
    return 1;
}

/* CShell 16: the file just listed by tm_path (tpaths[tpathsat .. tpathslen-1)), fingerprinted into tfp */
long tm_fp(char *c, long n)
{
    long pl;
    pl = tpathslen - 1 - tpathsat;
    if (tfplen + pl + 80 > 524000) return 0;
    sha_init();
    sha_feed(c, n);
    sha_final(tfphex);
    tfplen = tc_add(tfp, tfplen, 524288, tfphex, 64);
    tfp[tfplen] = 32;
    tfplen++;
    tfplen = tc_add(tfp, tfplen, 524288, tpaths + tpathsat, pl);
    tfp[tfplen] = 10;
    tfplen++;
    return 0;
}

/* a menu.cml.xml: kept for the end of the turn - at most one a player, in its own bundle, 65,000 bytes of printable
   7-bit text */
long tm_menu(char *c, long n)
{
    long p;
    long k;
    p = tc_owner();
    if (p < 0) {
        tviol("REFUSED: a menu.cml.xml not inside a player's own bundle: ", pth);
        return 0;
    }
    if (tmn_new[p]) {
        tviol("REFUSED: a second menu.cml.xml for one player: ", pth);
        return 0;
    }
    if (n > 65000) {
        tviol("REFUSED: a menu.cml.xml over 65,000 bytes: ", pth);
        return 0;
    }
    k = 0;
    while (k < n) {
        if (c[k] > 126 || (c[k] < 32 && c[k] != 9 && c[k] != 10 && c[k] != 13)) {
            tviol("REFUSED: a menu.cml.xml holding a byte that is not printable 7-bit text: ", pth);
            return 0;
        }
        k++;
    }
    tmn_new[p] = 1;
    k = 0;
    while (k < n) {
        thand[p * 65536 + k] = c[k];
        k++;
    }
    thnl[p] = n;
    return 0;
}

long mp_isws(long c)
{
    if (c == 32 || c == 9 || c == 10 || c == 13) return 1;
    return 0;
}

long mp_ws(char *s, long i, long n)
{
    while (i < n && mp_isws(s[i])) i++;
    return i;
}

/* 1 when the text w stands at s[i], wholly before n */
long mp_at(char *s, long i, long n, char *w)
{
    long k;
    k = 0;
    while (w[k] != 0) {
        if (i + k >= n || s[i + k] != w[k]) return 0;
        k++;
    }
    return 1;
}

/* the first place at or after i where w stands, or -1 */
long mp_find(char *s, long i, long n, char *w)
{
    while (i < n) {
        if (mp_at(s, i, n, w)) return i;
        i++;
    }
    return -1;
}

/* comments <!-- --> and <? ?> made blank in place, so nothing inside them is read; -1 when one has no end */
long mp_blank(char *s, long n)
{
    long i;
    long j;
    i = 0;
    while (i + 1 < n) {
        if (s[i] == '<' && i + 3 < n && s[i + 1] == '!' && s[i + 2] == '-' && s[i + 3] == '-') {
            j = mp_find(s, i + 4, n, "-->");
            if (j < 0) return -1;
            j = j + 3;
            while (i < j) {
                s[i] = ' ';
                i++;
            }
        } else if (s[i] == '<' && s[i + 1] == '?') {
            j = mp_find(s, i + 2, n, "?>");
            if (j < 0) return -1;
            j = j + 2;
            while (i < j) {
                s[i] = ' ';
                i++;
            }
        } else {
            i++;
        }
    }
    return 0;
}

/* the first reason a record or place fails: a, then b[0..bl) (at most 60 characters of it) */
long mp_why(char *a, char *b, long bl)
{
    long o;
    if (rbad) return 0;
    rbad = 1;
    o = put_str(rwb, 0, a);
    if (bl > 60) bl = 60;
    if (bl < 0) bl = 0;
    o = tc_add(rwb, o, 250, b, bl);
    rwb[o] = 0;
    return 0;
}

/* the whole number s[a..e): 1 to 7 digits, else -1 */
long mp_num(char *s, long a, long e)
{
    long v;
    if (e - a < 1 || e - a > 7) return -1;
    v = 0;
    while (a < e) {
        if (s[a] < '0' || s[a] > '9') return -1;
        v = v * 10 + s[a] - '0';
        a++;
    }
    return v;
}

/* 1 when s[a..e) is one line of printable text with no < > or | (a value is plain words; | parts the central menu) */
long mp_text(char *s, long a, long e)
{
    while (a < e) {
        if (s[a] < 32 || s[a] > 126 || s[a] == '<' || s[a] == '>' || s[a] == '|') return 0;
        a++;
    }
    return 1;
}

/* 1 when s[a..e) is longer than w and ends with it */
long mp_end(char *s, long a, long e, char *w)
{
    long k;
    k = tc_slen(w);
    if (e - a <= k) return 0;
    return mp_at(s, e - k, e, w);
}

/* 1 when q[0..n) is a file of this turn's zip */
long mp_inzip(char *q, long n)
{
    long i;
    long j;
    i = 0;
    while (i < tpathslen) {
        j = i;
        while (j < tpathslen && tpaths[j] != 10) j++;
        if (j - i == n && same_bytes(tpaths + i, q, n)) return 1;
        i = j + 1;
    }
    return 0;
}

/* a path s[a..e) in a record of player p: inside p's own bundle, plain characters, no .. or //, the right ending for its
   kind ('c' C, 'x' XML, 'n' not C or C++) and - for a menu handed in this turn - a file of this turn's zip */
long mp_path(char *s, long a, long e, long p, long kind, long checkfiles)
{
    long ol;
    long k;
    long n;
    n = e - a;
    ol = pl_len(p);
    if (n < ol + 2 || n > 120) return mp_why("a path must be 1 to 120 characters inside its maker's own folder: ", s + a, n);
    if (!(same_bytes(s + a, plo + p * 8, ol) && s[a + ol] == '/')) return mp_why("a path outside its maker's own bundle: ", s + a, n);
    k = a;
    while (k < e) {
        if (!((s[k] >= 'a' && s[k] <= 'z') || (s[k] >= 'A' && s[k] <= 'Z') || (s[k] >= '0' && s[k] <= '9') || s[k] == '_'
              || s[k] == '-' || s[k] == '.' || s[k] == '/')) {
            return mp_why("a path holds only letters, digits and _ - . /: ", s + a, n);
        }
        if (k + 1 < e && s[k] == '.' && s[k + 1] == '.') return mp_why("a path with ..: ", s + a, n);
        if (k + 1 < e && s[k] == '/' && s[k + 1] == '/') return mp_why("a path with //: ", s + a, n);
        k++;
    }
    if (s[e - 1] == '/') return mp_why("a path to a folder, not a file: ", s + a, n);
    if (kind == 'c' && mp_end(s, a, e, ".c") == 0) return mp_why("this file must be C, ending .c: ", s + a, n);
    if (kind == 'x' && mp_end(s, a, e, ".xml") == 0) return mp_why("this file must be XML, ending .xml: ", s + a, n);
    if (kind == 'n' && (mp_end(s, a, e, ".c") || mp_end(s, a, e, ".h") || mp_end(s, a, e, ".cpp") || mp_end(s, a, e, ".hpp"))) {
        return mp_why("this file may not be C or C++ (C is an atom's file or a script): ", s + a, n);
    }
    if (checkfiles && mp_inzip(s + a, n) == 0) return mp_why("a path to a file that is not in this turn's zip: ", s + a, n);
    return 0;
}

/* the table index of the kept record with the ID at q, or -1 */
long mt_find(char *q)
{
    long k;
    k = 0;
    while (k < mn_n) {
        if (id_same(mid + k * 8, q)) return k;
        k++;
    }
    return -1;
}

/* the price list's index of the ID at q, or -1 */
long ip_find(char *q)
{
    long k;
    k = 0;
    while (k < ipn) {
        if (id_same(ipid + k * 8, q)) return k;
        k++;
    }
    return -1;
}

/* the copies of the item at q that player p has bought and owns */
long ow_get(long p, char *q)
{
    long k;
    k = 0;
    while (k < ow_n) {
        if (owpl[k] == p && id_same(owid + k * 8, q)) return owc[k];
        k++;
    }
    return 0;
}

/* c more copies of the item at q owned by player p */
long ow_add(long p, char *q, long c)
{
    long k;
    long n;
    k = 0;
    while (k < ow_n) {
        if (owpl[k] == p && id_same(owid + k * 8, q)) {
            owc[k] = owc[k] + c;
            return 0;
        }
        k++;
    }
    if (ow_n >= 16384) return -1;
    owpl[ow_n] = p;
    n = mp_idspan(q);
    k = 0;
    while (k < n) {
        owid[ow_n * 8 + k] = q[k];
        k++;
    }
    owid[ow_n * 8 + n] = 0;
    owc[ow_n] = c;
    ow_n++;
    return 0;
}

/* one field of a record or place, s[k] at its "<": the tag goes to tga..tgb, the value to tva..tvb, and the answer is
   where the next field may start; a field that is not <tag>value</tag> gives a reason (rbad) and re */
long mp_tag(char *s, long k, long re)
{
    long t;
    long ve;
    long tl;
    t = re - k;
    if (t > 20) t = 20;
    if (s[k] != '<') {
        mp_why("text outside a field: ", s + k, t);
        return re;
    }
    t = k + 1;
    while (t < re && ((s[t] >= 'a' && s[t] <= 'z') || s[t] == '_')) t++;
    if (t == k + 1 || t >= re || s[t] != '>') {
        t = re - k;
        if (t > 20) t = 20;
        mp_why("a field must open as <name>: ", s + k, t);
        return re;
    }
    tga = k + 1;
    tgb = t;
    tl = tgb - tga;
    tva = t + 1;
    ve = tva;
    while (ve < re && s[ve] != '<') ve++;
    tvb = ve;
    if (!(ve + 3 + tl <= re && s[ve + 1] == '/' && same_bytes(s + ve + 2, s + tga, tl) && s[ve + 2 + tl] == '>')) {
        mp_why("a field with no closing tag: ", s + tga, tl);
        return re;
    }
    return ve + 3 + tl;
}

/* one field of a record (MENU_WIRING_DESIGN_1): name, type, form, file, script, image, physical_x y z, description,
   metadata - each once, but file, script and image may repeat */
long mp_field(char *s)
{
    long tl;
    long vl;
    long v;
    long k;
    tl = tgb - tga;
    vl = tvb - tva;
    if (tl == 4 && mp_at(s, tga, tgb, "name")) {
        if (rseen & 1) return mp_why("a field given twice: name", "", 0);
        rseen = rseen | 1;
        if (vl < 1 || vl > 31) return mp_why("a name must be 1 to 31 letters, digits or _: ", s + tva, vl);
        k = tva;
        while (k < tvb) {
            if (!((s[k] >= 'a' && s[k] <= 'z') || (s[k] >= 'A' && s[k] <= 'Z') || (s[k] >= '0' && s[k] <= '9') || s[k] == '_')) {
                return mp_why("a name must be 1 to 31 letters, digits or _: ", s + tva, vl);
            }
            k++;
        }
        rnm = tva;
        rnml = vl;
        return 0;
    }
    if (tl == 4 && mp_at(s, tga, tgb, "type")) {
        if (rseen & 2) return mp_why("a field given twice: type", "", 0);
        rseen = rseen | 2;
        if (vl == 4 && mp_at(s, tva, tvb, "atom")) rtype = 1;
        else if (vl == 7 && mp_at(s, tva, tvb, "3d_item")) rtype = 2;
        else if (vl == 4 && mp_at(s, tva, tvb, "data")) rtype = 3;
        else if (vl == 4 && mp_at(s, tva, tvb, "file")) rtype = 4;
        else return mp_why("a type must be atom, 3d_item, data or file: ", s + tva, vl);
        return 0;
    }
    if (tl == 4 && mp_at(s, tga, tgb, "form")) {
        if (rseen & 4) return mp_why("a field given twice: form", "", 0);
        rseen = rseen | 4;
        if (vl == 6 && mp_at(s, tva, tvb, "object")) rform = 1;
        else if (vl == 5 && mp_at(s, tva, tvb, "array")) rform = 2;
        else return mp_why("a form must be object or array: ", s + tva, vl);
        return 0;
    }
    if ((tl == 4 && mp_at(s, tga, tgb, "file")) || (tl == 6 && mp_at(s, tga, tgb, "script")) || (tl == 5 && mp_at(s, tga, tgb, "image"))) {
        if (rnp >= 16) return mp_why("more than 16 files in one record", "", 0);
        rpo[rnp] = tva;
        rpl[rnp] = vl;
        rpk[rnp] = s[tga];
        rnp++;
        return 0;
    }
    if (tl == 10 && mp_at(s, tga, tgb, "physical_") && (s[tga + 9] == 'x' || s[tga + 9] == 'y' || s[tga + 9] == 'z')) {
        k = 8;
        if (s[tga + 9] == 'y') k = 16;
        if (s[tga + 9] == 'z') k = 32;
        if (rseen & k) return mp_why("a field given twice: ", s + tga, tl);
        rseen = rseen | k;
        v = mp_num(s, tva, tvb);
        if (v < 1 || v > 1000) return mp_why("a size must be a whole number of feet, 1 to 1000: ", s + tva, vl);
        if (k == 8) rpx = v;
        if (k == 16) rpy = v;
        if (k == 32) rpz = v;
        return 0;
    }
    if (tl == 11 && mp_at(s, tga, tgb, "description")) {
        if (rseen & 64) return mp_why("a field given twice: description", "", 0);
        rseen = rseen | 64;
        if (vl < 1 || vl > 255 || mp_text(s, tva, tvb) == 0) {
            return mp_why("a description must be one line of 1 to 255 printable characters, with no |: ", s + tva, vl);
        }
        rdo = tva;
        rdl = vl;
        return 0;
    }
    if (tl == 8 && mp_at(s, tga, tgb, "metadata")) {
        if (rseen & 128) return mp_why("a field given twice: metadata", "", 0);
        rseen = rseen | 128;
        if (vl > 255 || mp_text(s, tva, tvb) == 0) {
            return mp_why("metadata must be one line of at most 255 printable characters, with no |: ", s + tva, vl);
        }
        rmo = tva;
        rml = vl;
        return 0;
    }
    return mp_why("an unknown field: ", s + tga, tl);
}

/* the checks of a whole record of player p, once its fields are read; rs is where the record starts in s */
long mp_check(char *s, long p, long rs, long checkfiles)
{
    long k;
    long nf;
    long ns;
    long ni;
    long kind;
    long it;
    if (rbad) return 0;
    if (mp_idok(rid, ridl) == 0) return mp_why("an ID is a capital letter and a number - three digits below 1000 (O002), from 1000 up no leading 0 (O1000), at most six digits: ", rid, ridl);
    if (rid[0] != ml_letter(p)) {
        return mp_why("the ID's letter is not its maker's - a record names only its maker's own things (another player's item is placed, and bought by the copy): ", rid, ridl);
    }
    it = mt_find(rid);
    if (it >= 0 && msrc_cur == 1 && msrc[it] == 0) {
        /* a handed-in record whose ID is on the kept menu already: the turn compares the two (ADDENDUM 3), nothing more */
        rsame = it;
        return 0;
    }
    if (it >= 0 && (mrs[it] != rs || msrc[it] != msrc_cur)) return mp_why("an ID used twice: ", rid, ridl);
    if ((rseen & 1) == 0) return mp_why("a record with no name", "", 0);
    if ((rseen & 2) == 0) return mp_why("a record with no type", "", 0);
    if ((rseen & 64) == 0) return mp_why("a record with no description", "", 0);
    nf = 0;
    ns = 0;
    ni = 0;
    k = 0;
    while (k < rnp) {
        if (rpk[k] == 'f') nf++;
        if (rpk[k] == 's') ns++;
        if (rpk[k] == 'i') ni++;
        k++;
    }
    if (rtype == 2) {
        if (ns < 1) return mp_why("a 3d_item needs its script", "", 0);
        if (ni < 1) return mp_why("a 3d_item needs its image", "", 0);
        if ((rseen & 56) != 56) return mp_why("a 3d_item needs physical_x, physical_y and physical_z", "", 0);
        if (nf > 0 && rform != 1) return mp_why("a 3d_item lists a file only when it is an object", "", 0);
    } else {
        if (nf < 1) return mp_why("an atom, data or file record needs its file", "", 0);
        if (ns > 0 || ni > 0 || (rseen & 56) != 0) return mp_why("only a 3d_item has a script, an image or a size", "", 0);
        if (rform == 1) return mp_why("only a 3d_item is an object", "", 0);
    }
    if ((nf > 1 || ns > 1 || ni > 1) && rform == 0) return mp_why("more than one file, script or image needs a form (object or array)", "", 0);
    k = 0;
    while (k < rnp && rbad == 0) {
        kind = 'n';
        if (rpk[k] == 's') kind = 'c';
        if (rpk[k] == 'i') kind = 'x';
        if (rpk[k] == 'f' && rtype == 1) kind = 'c';
        if (rpk[k] == 'f' && rtype == 3) kind = 'x';
        mp_path(s, rpo[k], rpo[k] + rpl[k], p, kind, checkfiles);
        k++;
    }
    return 0;
}

/* the record of player p at s[i..n) (i at "<entity"): its fields into the r* globals, then its checks (rbad, rwb);
   the answer is where reading goes on - after its </entity>, or at the next "<entity" when it has no end of its own -
   or -1 when nothing after it can be read */
long mp_record(char *s, long i, long n, long p, long checkfiles)
{
    long re;
    long nx;
    long k;
    long t;
    long ok;
    long lim;
    rbad = 0;
    rsame = -1;
    rseen = 0;
    rtype = 0;
    rform = 0;
    rnp = 0;
    ridl = 0;
    rid[0] = 0;
    rnm = 0;
    rnml = 0;
    rdo = 0;
    rdl = 0;
    rmo = 0;
    rml = -1;
    rpx = 0;
    rpy = 0;
    rpz = 0;
    re = mp_find(s, i + 7, n, "</entity>");
    nx = mp_find(s, i + 7, n, "<entity");
    /* the opening tag: <entity id="X000"> - id or ID, spaces around the = allowed; read first, so a refusal names it */
    lim = n;
    if (nx >= 0) lim = nx;
    if (re >= 0 && re < lim) lim = re;
    ok = 0;
    k = mp_ws(s, i + 7, lim);
    if (k + 2 <= lim && (s[k] == 'i' || s[k] == 'I') && (s[k + 1] == 'd' || s[k + 1] == 'D')) {
        k = mp_ws(s, k + 2, lim);
        if (k < lim && s[k] == '=') {
            k = mp_ws(s, k + 1, lim);
            if (k < lim && s[k] == '"') {
                t = k + 1;
                while (t < lim && s[t] != '"' && t - k <= 8) t++;
                if (t < lim && s[t] == '"') {
                    ridl = t - k - 1;
                    t = 0;
                    while (t < ridl && t < 7) {
                        rid[t] = s[k + 1 + t];
                        t++;
                    }
                    rid[t] = 0;
                    k = mp_ws(s, k + 2 + ridl, lim);
                    if (k < lim && s[k] == '>') ok = k + 1;
                }
            }
        }
    }
    if (re < 0 && nx < 0) {
        mp_why("a record with no </entity> - nothing after it is read", "", 0);
        return -1;
    }
    if (re < 0 || (nx >= 0 && nx < re)) {
        mp_why("a record with no </entity> before the next record", "", 0);
        return nx;
    }
    if (ok == 0) {
        mp_why("a record must open as <entity id=\"X000\">", "", 0);
        return re + 9;
    }
    k = mp_ws(s, ok, re);
    while (k < re && rbad == 0) {
        k = mp_tag(s, k, re);
        if (rbad == 0) mp_field(s);
        k = mp_ws(s, k, re);
    }
    mp_check(s, p, i, checkfiles);
    return re + 9;
}

/* the place at s[i..n) (i at "<place>"): item, x, y, z, each once - into pit plx ply plz; the answer as mp_record's */
long mp_place(char *s, long i, long n)
{
    long re;
    long nx;
    long k;
    long tl;
    long v;
    rbad = 0;
    rseen = 0;
    pit = -1;
    re = mp_find(s, i + 7, n, "</place>");
    nx = mp_find(s, i + 7, n, "<place>");
    if (re < 0 && nx < 0) {
        mp_why("a place with no </place> - nothing after it is read", "", 0);
        return -1;
    }
    if (re < 0 || (nx >= 0 && nx < re)) {
        mp_why("a place with no </place> before the next place", "", 0);
        return nx;
    }
    k = mp_ws(s, i + 7, re);
    while (k < re && rbad == 0) {
        k = mp_tag(s, k, re);
        if (rbad == 0) {
            tl = tgb - tga;
            v = mp_num(s, tva, tvb);
            if (tl == 4 && mp_at(s, tga, tgb, "item")) {
                if (rseen & 1) mp_why("a field given twice: item", "", 0);
                rseen = rseen | 1;
                pit = tva;
                if (mp_idok(s + tva, tvb - tva) == 0) mp_why("an item must be an ID, like O002 or O1000: ", s + tva, tvb - tva);
            } else if (tl == 1 && s[tga] == 'x') {
                if (rseen & 2) mp_why("a field given twice: x", "", 0);
                rseen = rseen | 2;
                if (v < 0 || v > 199) mp_why("x must be a whole number of feet, 0 to 199: ", s + tva, tvb - tva);
                plx = v;
            } else if (tl == 1 && s[tga] == 'y') {
                if (rseen & 4) mp_why("a field given twice: y", "", 0);
                rseen = rseen | 4;
                if (v < 0 || v > 139) mp_why("y must be a whole number of feet, 0 to 139: ", s + tva, tvb - tva);
                ply = v;
            } else if (tl == 1 && s[tga] == 'z') {
                if (rseen & 8) mp_why("a field given twice: z", "", 0);
                rseen = rseen | 8;
                if (v < 0 || v > 1000) mp_why("z (the item's bottom above the floor) must be a whole number of feet, 0 to 1000: ", s + tva, tvb - tva);
                plz = v;
            } else {
                mp_why("an unknown field in a place: ", s + tga, tl);
            }
        }
        k = mp_ws(s, k, re);
    }
    if (rbad == 0 && rseen != 15) mp_why("a place needs item, x, y and z", "", 0);
    return re + 8;
}

char *mt_tname(long t)
{
    if (t == 1) return "atom";
    if (t == 2) return "3d_item";
    if (t == 3) return "data";
    return "file";
}

/* mnb: the record's paths of one kind, each as <tag>path</tag> */
long mt_emitk(char *s, long kind, char *tag)
{
    long k;
    k = 0;
    while (k < rnp) {
        if (rpk[k] == kind) {
            mnblen = put_str(mnb, mnblen, "      <");
            mnblen = put_str(mnb, mnblen, tag);
            mnblen = put_str(mnb, mnblen, ">");
            mnblen = tc_add(mnb, mnblen, 1048576, s + rpo[k], rpl[k]);
            mnblen = put_str(mnb, mnblen, "</");
            mnblen = put_str(mnb, mnblen, tag);
            mnblen = put_str(mnb, mnblen, ">\n");
        }
        k++;
    }
    return 0;
}

/* CShell 16: the 3d_item record just kept for player p (s holds it): one line of tob - "<Player> <ID> <script name>
   <its picture's SHA-256 from this turn's zip, or ->" */
long tob_add(long p, char *s)
{
    long k;
    long ks;
    long ki;
    long a;
    long e;
    long i;
    long j;
    long q;
    ks = -1;
    ki = -1;
    k = 0;
    while (k < rnp) {
        if (rpk[k] == 's' && ks < 0) ks = k;
        if (rpk[k] == 'i' && ki < 0) ki = k;
        k++;
    }
    if (ks < 0 || toblen + 400 > 65000) return 0;
    /* CShell 17: an object already on the register was paid - no line */
    if (tc_held(rid, ridl)) return 0;
    toblen = put_str(tob, toblen, pmk + p * 8);
    tob[toblen] = 32;
    toblen++;
    toblen = tc_add(tob, toblen, 65536, rid, ridl);
    tob[toblen] = 32;
    toblen++;
    a = rpo[ks];
    e = rpo[ks] + rpl[ks];
    i = e;
    while (i > a && s[i - 1] != '/') i--;
    if (e - i > 2 && s[e - 2] == '.' && s[e - 1] == 'c') e = e - 2;
    toblen = tc_add(tob, toblen, 65536, s + i, e - i);
    tob[toblen] = 32;
    toblen++;
    q = -1;
    if (ki >= 0) {
        i = 0;
        while (i < tfplen && q < 0) {
            j = i;
            while (j < tfplen && tfp[j] != 10) j++;
            if (j - i - 65 == rpl[ki] && same_bytes(tfp + i + 65, s + rpo[ki], rpl[ki])) q = i;
            i = j + 1;
        }
    }
    if (q >= 0) toblen = tc_add(tob, toblen, 65536, tfp + q, 64);
    else toblen = put_str(tob, toblen, "-");
    tob[toblen] = 10;
    toblen++;
    return 0;
}

/* mnb: <tag>v</tag> */
long mt_emitn(char *tag, long v)
{
    mnblen = put_str(mnb, mnblen, "      <");
    mnblen = put_str(mnb, mnblen, tag);
    mnblen = put_str(mnb, mnblen, ">");
    mnblen = put_num(mnb, mnblen, v);
    mnblen = put_str(mnb, mnblen, "</");
    mnblen = put_str(mnb, mnblen, tag);
    mnblen = put_str(mnb, mnblen, ">\n");
    return 0;
}

/* mnb: the record just read, in the one order every kept menu uses */
long mt_emit(char *s)
{
    mnblen = put_str(mnb, mnblen, "    <entity id=\"");
    mnblen = tc_add(mnb, mnblen, 1048576, rid, ridl);
    mnblen = put_str(mnb, mnblen, "\">\n      <name>");
    mnblen = tc_add(mnb, mnblen, 1048576, s + rnm, rnml);
    mnblen = put_str(mnb, mnblen, "</name>\n      <type>");
    mnblen = put_str(mnb, mnblen, mt_tname(rtype));
    mnblen = put_str(mnb, mnblen, "</type>\n");
    if (rform == 1) mnblen = put_str(mnb, mnblen, "      <form>object</form>\n");
    if (rform == 2) mnblen = put_str(mnb, mnblen, "      <form>array</form>\n");
    mt_emitk(s, 'f', "file");
    mt_emitk(s, 's', "script");
    mt_emitk(s, 'i', "image");
    if (rtype == 2) {
        mt_emitn("physical_x", rpx);
        mt_emitn("physical_y", rpy);
        mt_emitn("physical_z", rpz);
    }
    mnblen = put_str(mnb, mnblen, "      <description>");
    mnblen = tc_add(mnb, mnblen, 1048576, s + rdo, rdl);
    mnblen = put_str(mnb, mnblen, "</description>\n");
    if (rml >= 0) {
        mnblen = put_str(mnb, mnblen, "      <metadata>");
        mnblen = tc_add(mnb, mnblen, 1048576, s + rmo, rml);
        mnblen = put_str(mnb, mnblen, "</metadata>\n");
    }
    mnblen = put_str(mnb, mnblen, "    </entity>\n");
    return 0;
}

/* one line of TURN<n>_VIOLATIONS.txt: REFUSED (the menu of <Player>, <what> <q>): <the reason> */
long mt_refuse(long p, char *what, char *q, long ql)
{
    long o;
    o = put_str(rwm, 0, "REFUSED (the menu of ");
    o = put_str(rwm, o, pmk + p * 8);
    o = put_str(rwm, o, ", ");
    o = put_str(rwm, o, what);
    if (ql > 7) ql = 7;
    if (ql < 1) o = put_str(rwm, o, "?");
    else o = tc_add(rwm, o, 250, q, ql);
    o = put_str(rwm, o, "): ");
    rwm[o] = 0;
    tviol(rwm, rwb);
    return 0;
}

/* the kept place of item it, stood in the world by player p: <ID>_<name>, kind object, its size from the record, grey */
long mt_world(long it, long p)
{
    long e;
    long o;
    long k;
    long il;
    e = te_n;
    o = e * 32;
    il = mp_idspan(mid + it * 8);
    k = 0;
    while (k < il) {
        te_name[o + k] = mid[it * 8 + k];
        k++;
    }
    te_name[o + il] = '_';
    k = 0;
    while (k < 30 - il && mnam[it * 32 + k] != 0) {
        te_name[o + il + 1 + k] = mnam[it * 32 + k];
        k++;
    }
    te_name[o + il + 1 + k] = 0;
    te_maker[e] = p;
    te_kind[e] = 'O';
    set_str(te_kw + e * 24, 0, "3d_item");
    te_char[e] = 0;
    te_x[e] = plx;
    te_y[e] = ply;
    te_w[e] = mpx[it];
    te_h[e] = mpy[it];
    te_zh[e] = mpz[it];
    te_r[e] = 128;
    te_g[e] = 128;
    te_b[e] = 128;
    te_n++;
    return 0;
}

/* a place of player p that read cleanly: its item must be a 3d_item on a kept menu, and another player's item must
   carry a price posted in an earlier turn (the Architect neither buys nor sells); kept, it stands in the world, and a
   copy of another player's item is counted toward what this player must own */
long mt_place(char *s, long p)
{
    long it;
    long k;
    long il;
    il = mp_idspan(s + pit);
    it = mt_find(s + pit);
    if (it < 0) return mp_why("the item is on no kept menu: ", s + pit, il);
    if (mtyp[it] != 2) return mp_why("only a 3d_item stands in the world: ", s + pit, il);
    if (mown[it] != p) {
        if (p == 5) return mp_why("the Architect plays for no coin, so he places only his own items: ", s + pit, il);
        if (mown[it] == 5) return mp_why("the Architect's items are not for sale: ", s + pit, il);
        if (ip_find(s + pit) < 0) {
            return mp_why("its maker has put no price on it yet (POST <ID> <copper a copy> in an earlier turn's market.txt): ", s + pit, il);
        }
    }
    if (te_n >= 512) return mp_why("more than 512 things in the world: ", s + pit, il);
    if (mnblen + 4096 > 1000000) return mp_why("the kept menu is full (1,000,000 bytes): ", s + pit, il);
    if (mown[it] != p) {
        k = 0;
        while (k < nneed && nid[k] != it) k++;
        if (k >= nneed) {
            if (nneed >= 1024) return mp_why("more than 1,024 different items of other players in one menu: ", s + pit, il);
            nid[nneed] = it;
            ncnt[nneed] = 0;
            nneed++;
        }
        ncnt[k] = ncnt[k] + 1;
    }
    mnblen = put_str(mnb, mnblen, "    <place>\n      <item>");
    mnblen = tc_add(mnb, mnblen, 1048576, s + pit, il);
    mnblen = put_str(mnb, mnblen, "</item>\n");
    mt_emitn("x", plx);
    mt_emitn("y", ply);
    mt_emitn("z", plz);
    mnblen = put_str(mnb, mnblen, "    </place>\n");
    mt_world(it, p);
    return 0;
}

/* player p's menus, comments already blank: the kept menu km_base(p) of tmnl[p] bytes and the menu handed in
   this turn thand[p * 65536 ..) of thnl[p] bytes. Mode 1: the kept menu's records into the table. Mode 3: the handed-in
   menu's records - a new ID checked and added, one the same as a kept record nothing new, one that differs refused (an
   ID is permanent, ADDENDUM 3). Mode 2: the whole kept menu into mnb - the table's records of p again, each from its own
   text, then the places (the handed-in menu's when it holds <world> or <place>, else the kept ones), each stood in the
   world, the copies of other players' items it needs counted in nid ncnt */
long mp_menu(long p, long mode, long checkfiles)
{
    char *s;
    char *ks;
    long n;
    long i;
    long k;
    long it;
    long t;
    long a;
    long b;
    long same;
    ks = km_base(p);
    s = ks;
    n = tmnl[p];
    msrc_cur = 0;
    if (mode == 3) {
        s = thand + p * 65536;
        n = thnl[p];
        msrc_cur = 1;
    }
    mnblen = put_str(mnb, 0, "<?xml version=\"1.0\" encoding=\"us-ascii\"?>\n<!-- the menu of ");
    mnblen = put_str(mnb, mnblen, pmk + p * 8);
    mnblen = put_str(mnb, mnblen, " as the turn kept it, written whole by kct_cshell (kct/team/MENU_WIRING_DESIGN_1.txt, PROPOSED) -->\n<cml>\n  <menu>\n");
    if (mode == 1 || mode == 3) {
        i = mp_find(s, 0, n, "<entity");
        while (i >= 0) {
            k = mp_record(s, i, n, p, checkfiles);
            if (rbad == 0 && rsame >= 0) {
                /* the kept record of this ID, written the one way every kept menu writes it, against this one */
                it = rsame;
                a = mnblen;
                mt_emit(s);
                b = mnblen;
                msrc_cur = 0;
                mp_record(ks, mrs[it], tmnl[p], p, 0);
                mt_emit(ks);
                msrc_cur = 1;
                same = 0;
                if (mnblen - b == b - a && same_bytes(mnb + a, mnb + b, b - a)) same = 1;
                mnblen = a;
                if (same == 0) {
                    rbad = 0;
                    mp_why("an ID is permanent - this record differs from the one kept; a new version takes a new ID: ", rid, ridl);
                    mt_refuse(p, "record ", rid, ridl);
                } else {
                    /* CShell 17: handed in again - the record's fields now point into the kept copy ks */
                    if (mode == 3 && checkfiles && rtype == 2) tob_add(p, ks);
                }
            } else {
            if (rbad == 0 && mn_n >= 8192) mp_why("the menu table is full (8,192 records in all)", "", 0);
            if (rbad == 0 && mode == 3 && tmnl[p] + mnblen + 4096 > 1000000) mp_why("the kept menu is full (1,000,000 bytes)", "", 0);
            if (rbad) {
                mt_refuse(p, "record ", rid, ridl);
            } else {
                t = 0;
                while (t < ridl) {
                    mid[mn_n * 8 + t] = rid[t];
                    t++;
                }
                mid[mn_n * 8 + ridl] = 0;
                mown[mn_n] = p;
                mtyp[mn_n] = rtype;
                mfrm[mn_n] = rform;
                mpx[mn_n] = rpx;
                mpy[mn_n] = rpy;
                mpz[mn_n] = rpz;
                t = 0;
                while (t < rnml) {
                    mnam[mn_n * 32 + t] = s[rnm + t];
                    t++;
                }
                mnam[mn_n * 32 + t] = 0;
                mrs[mn_n] = i;
                msrc[mn_n] = msrc_cur;
                mn_n++;
                mt_emit(s);
                if (mode == 3 && checkfiles && rtype == 2) tob_add(p, s);
            }
            }
            i = -1;
            if (k >= 0) i = mp_find(s, k, n, "<entity");
        }
        msrc_cur = 0;
        return 0;
    }
    it = 0;
    while (it < mn_n) {
        if (mown[it] == p) {
            msrc_cur = msrc[it];
            if (msrc[it] == 1) {
                mp_record(thand + p * 65536, mrs[it], thnl[p], p, 0);
                mt_emit(thand + p * 65536);
            } else {
                mp_record(ks, mrs[it], tmnl[p], p, 0);
                mt_emit(ks);
            }
        }
        it++;
    }
    msrc_cur = 0;
    mnblen = put_str(mnb, mnblen, "  </menu>\n  <world>\n");
    nneed = 0;
    if (tmn_new[p] && (mp_find(thand + p * 65536, 0, thnl[p], "<world>") >= 0 || mp_find(thand + p * 65536, 0, thnl[p], "<place>") >= 0)) {
        s = thand + p * 65536;
        n = thnl[p];
    }
    i = mp_find(s, 0, n, "<place>");
    while (i >= 0) {
        k = mp_place(s, i, n);
        if (rbad == 0) mt_place(s, p);
        if (rbad) {
            if (pit >= 0) mt_refuse(p, "place of ", s + pit, mp_idspan(s + pit));
            else mt_refuse(p, "place of ", "", 0);
        }
        i = -1;
        if (k >= 0) i = mp_find(s, k, n, "<place>");
    }
    mnblen = put_str(mnb, mnblen, "  </world>\n</cml>\n");
    return 0;
}

/* tfn = MENU_<player>.cml.xml */
long mt_fname(long p)
{
    long o;
    o = put_str(tfn, 0, "MENU_");
    o = put_str(tfn, o, plo + p * 8);
    set_str(tfn, o, ".cml.xml");
    return 0;
}

/* the player whose name (Gemini, Opus, ...) is b[s..e), or -1 */
long mt_pl(char *b, long s, long e)
{
    long p;
    p = 0;
    while (p < 6) {
        if (e - s == tc_slen(pmk + p * 8) && same_bytes(b + s, pmk + p * 8, e - s)) return p;
        p++;
    }
    return -1;
}

/* the start of the next token of b at or after i (spaces skipped), before e; its end is left in tk_e */
long mt_next(char *b, long i, long e)
{
    while (i < e && b[i] == ' ') i++;
    tk_e = i;
    while (tk_e < e && b[tk_e] != ' ') tk_e++;
    return i;
}

/* ITEM_PRICES.txt (lines "<ID> <copper a copy>", # lines a note) into ipid ippr */
long ip_load()
{
    long r;
    long i;
    long j;
    long s1;
    long e1;
    long s2;
    long e2;
    long v;
    long k;
    ipn = 0;
    r = read_file("ITEM_PRICES.txt", mfb, 1048000);
    i = 0;
    while (i < r) {
        j = i;
        while (j < r && mfb[j] != 10) j++;
        if (j > i && mfb[i] != '#') {
            s1 = mt_next(mfb, i, j);
            e1 = tk_e;
            s2 = mt_next(mfb, e1, j);
            e2 = tk_e;
            v = mp_num(mfb, s2, e2);
            if (mp_idok(mfb + s1, e1 - s1) && v >= 0 && ipn < 8192) {
                k = 0;
                while (k < e1 - s1) {
                    ipid[ipn * 8 + k] = mfb[s1 + k];
                    k++;
                }
                ipid[ipn * 8 + e1 - s1] = 0;
                ippr[ipn] = v;
                ipn++;
            }
        }
        i = j + 1;
    }
    return 0;
}

/* OWNED.txt (lines "<Player> <ID> <copies bought>"; "made" lines and # lines are for the reader) into the owned list */
long ow_load()
{
    long r;
    long i;
    long j;
    long s1;
    long e1;
    long s2;
    long e2;
    long s3;
    long e3;
    long p;
    long c;
    ow_n = 0;
    r = read_file("OWNED.txt", mfb, 1048000);
    i = 0;
    while (i < r) {
        j = i;
        while (j < r && mfb[j] != 10) j++;
        if (j > i && mfb[i] != '#') {
            s1 = mt_next(mfb, i, j);
            e1 = tk_e;
            s2 = mt_next(mfb, e1, j);
            e2 = tk_e;
            s3 = mt_next(mfb, e2, j);
            e3 = tk_e;
            p = mt_pl(mfb, s1, e1);
            c = mp_num(mfb, s3, e3);
            if (p >= 0 && mp_idok(mfb + s2, e2 - s2) && c > 0) ow_add(p, mfb + s2, c);
        }
        i = j + 1;
    }
    return 0;
}

/* the menus of the turn: each player's menu kept from before, and the menu it handed in this turn added to it
   (ADDENDUM 3). The records of every menu are read first, so a place may stand any player's item whatever order the
   bundles came in; then each player's places. A copy of another player's item beyond the copies its player owns is bought: one UNIT line per player per item
   in tun (for the coin). A menu handed in is written whole as MENU_<player>.cml.xml. -1 if a file cannot be written. */
long mt_turn()
{
    long p;
    long r;
    long k;
    long it;
    long ip;
    long have;
    ip_load();
    ow_load();
    mn_n = 0;
    tunlen = 0;
    /* every kept menu first, quietly (each record was checked when it was first kept) */
    p = 0;
    while (p < 6) {
        mt_fname(p);
        tmnl[p] = 0;
        r = read_file(tfn, km_base(p), 1048576);
        if (r > 0) {
            tmnl[p] = r;
            mp_blank(km_base(p), r);
            t_quiet = 1;
            mp_menu(p, 1, 0);
            t_quiet = 0;
        }
        p++;
    }
    /* then each menu handed in this turn, in the players' order: its records added to what is kept */
    p = 0;
    while (p < 6) {
        if (tmn_new[p] && mp_blank(thand + p * 65536, thnl[p]) < 0) {
            tviol("REFUSED: a comment or <? ?> with no end, so nothing of this menu is read and the menu kept from before stands - the menu of ", pmk + p * 8);
            tmn_new[p] = 0;
        }
        if (tmn_new[p]) mp_menu(p, 3, 1);
        p++;
    }
    p = 0;
    while (p < 6) {
        if (tmn_new[p] || tmnl[p] > 0) {
            if (tmn_new[p] == 0) t_quiet = 1;
            mp_menu(p, 2, 0);
            t_quiet = 0;
            k = 0;
            while (k < nneed) {
                it = nid[k];
                have = ow_get(p, mid + it * 8);
                ip = ip_find(mid + it * 8);
                if (ncnt[k] > have && ip >= 0) {
                    tunlen = put_str(tun, tunlen, "UNIT ");
                    tunlen = put_str(tun, tunlen, pmk + p * 8);
                    tunlen = put_str(tun, tunlen, " ");
                    tunlen = put_str(tun, tunlen, pmk + mown[it] * 8);
                    tunlen = put_str(tun, tunlen, " ");
                    tunlen = put_num(tun, tunlen, ncnt[k] - have);
                    tunlen = put_str(tun, tunlen, " ");
                    tunlen = put_num(tun, tunlen, ippr[ip]);
                    tunlen = put_str(tun, tunlen, " ");
                    tunlen = tc_add(tun, tunlen, 262144, mid + it * 8, mp_idspan(mid + it * 8));
                    tunlen = put_str(tun, tunlen, "\n");
                }
                k++;
            }
            if (tmn_new[p]) {
                mt_fname(p);
                if (wfile(tfn, mnb, mnblen) < 0) return -1;
            }
        }
        p++;
    }
    return 0;
}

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
    pth[plen] = 0;
    if (tm_path(plen)) tm_fp(c, n);
    if (plen - b == 12 && same_bytes(pth + b, "menu.cml.xml", 12)) return tm_menu(c, n);
    if (plen - b == 10 && same_bytes(pth + b, "market.txt", 10)) return tc_market(c, n, b);
    if (b >= 8 && plen - b > 2 && same_bytes(pth + b - 8, "scripts/", 8) && pth[plen - 2] == '.' && pth[plen - 1] == 'c') {
        return tc_script(c, n, b, plen);
    }
    p = 0;
    while (p < 6) {
        k = 0;
        while (plo[p * 8 + k] != 0 && b + k < plen && pth[b + k] == plo[p * 8 + k]) k++;
        if (plo[p * 8 + k] == 0 && plen - (b + k) == 8 && pth[b + k] == '.' && pth[b + k + 1] == 'c' && pth[b + k + 2] == 'm'
            && pth[b + k + 3] == 'l' && pth[b + k + 4] == '.' && pth[b + k + 5] == 'x' && pth[b + k + 6] == 'm'
            && pth[b + k + 7] == 'l') {
            ok = 0;
            if (tc_owner() == p) ok = 1;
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
                    /* the bundle a zip stands for: a zip at the top is the bundle of its own name (astra.zip);
                       a zip inside a folder belongs to that folder's bundle (gemini/sol.zip is Gemini's) */
                    s = pre;
                    while (s < pre + nlen && pth[s] != '/') s++;
                    k = 0;
                    if (s < pre + nlen) {
                        /* inside a folder: the folder's bundle */
                        while (pre + k < s && k < 60) {
                            tcont[k] = pth[pre + k];
                            k++;
                        }
                    } else {
                        /* at the top: the zip's own name without .zip */
                        while (pre + k < pre + nlen - 4 && k < 60) {
                            tcont[k] = pth[pre + k];
                            k++;
                        }
                    }
                    tcont[k] = 0;
                    nnested++;
                    pth[pre + nlen] = '/';
                    tpre = pre + nlen + 1;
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

/* tzn = pre + TURN<n, five digits>_ZIP.zip - the name a turn's zip is kept by (HOSTING_DESIGN_1 ADDENDUM 7) */
char tzn[96];
long tz_name(char *pre, long n)
{
    long o;
    o = put_str(tzn, 0, pre);
    o = put_str(tzn, o, "TURN");
    tzn[o] = '0' + (n / 10000) % 10;
    o++;
    tzn[o] = '0' + (n / 1000) % 10;
    o++;
    tzn[o] = '0' + (n / 100) % 10;
    o++;
    tzn[o] = '0' + (n / 10) % 10;
    o++;
    tzn[o] = '0' + n % 10;
    o++;
    o = put_str(tzn, o, "_ZIP.zip");
    tzn[o] = 0;
    return o;
}

/* n as five digits at dst[o] (HOSTING_DESIGN_1 ADDENDUM 9: turn 1 is TURN00001 - an item ID such as T001 is a letter
   and three digits, so the two never share a name, and turn 1000 no longer wraps onto turn 0) */
long put5(char *dst, long o, long n)
{
    dst[o] = '0' + (n / 10000) % 10;
    o++;
    dst[o] = '0' + (n / 1000) % 10;
    o++;
    dst[o] = '0' + (n / 100) % 10;
    o++;
    dst[o] = '0' + (n / 10) % 10;
    o++;
    dst[o] = '0' + n % 10;
    o++;
    return o;
}

long t_name(char *suffix)
{
    long o;
    o = put_str(tfn, 0, "TURN");
    o = put5(tfn, o, t_turn);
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

/* one receipt line: the sha256 already in thex and the name in tfn */
long rec_put()
{
    long k;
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

/* one receipt line: the sha256 of b[0..n) and the name in tfn */
long rec_add(char *b, long n)
{
    sha_init();
    sha_feed(b, n);
    sha_final(thex);
    return rec_put();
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
    tsublen = 0;
    tmklen = 0;
    tacclen = 0;
    tsubn = 0;
    tacn = 0;
    k = 0;
    while (k < 8) {
        tmseen[k] = 0;
        tmn_new[k] = 0;
        tmnl[k] = 0;
        thnl[k] = 0;
        k++;
    }
    tpathslen = 0;
    tfplen = 0;
    toblen = 0;
    r = read_file("TURN_CHAIN.txt", tout, 1000000);
    t_turn = 1;
    set_str(tprev, 0, "none");
    /* a chain that is there but does not fit reads as -1, as a missing one does: without this it would be turn 1 again,
       written over turn 1's files (ADDENDUM 9) */
    if (r < 0) {
        k = sys_open("TURN_CHAIN.txt", 0, 0);
        if (k >= 0) {
            sys_close(k);
            return 10;
        }
    }
    if (r > 0) {
        /* count only the world's own lines ("turn ...") - the coin adds its "coin ..." lines to the same chain */
        nl = 0;
        i = 0;
        while (i < r) {
            if ((i == 0 || tout[i - 1] == 10) && tout[i] == 't') nl++;
            i++;
        }
        t_turn = nl + 1;
        /* one turn = the world and its coin: a turn whose coin has not run stops the next one (its last line is "turn ...") */
        i = r - 1;
        while (i > 0 && tout[i - 1] != 10) i--;
        if (tout[i] == 't') return 9;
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
    tbuild = 0;
    k = sys_open("build/kct/lib/KCT_HEADERS.txt", 0, 0);
    if (k >= 0) {
        tbuild = 1;
        sys_close(k);
    }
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
    /* the zip this turn plays, kept whole by its number, so the game can be replayed from its first turn (ADDENDUM 7) */
    tz_name("", t_turn);
    if (wfile(tzn, zin, zlen) < 0) {
        sys_close(tvfd);
        return 8;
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
    /* the menus (MENU_WIRING_DESIGN_1 and ADDENDUM 1, PROPOSED): their places stand in the world beside the passes' things */
    if (mt_turn() < 0) {
        sys_close(tvfd);
        return 8;
    }
    sys_close(tvfd);
    /* move each character at most 40 feet per axis toward where its pass wants it, inside the 200 x 140 world.
       CShell 11: they start where the LAST turn left them, read from that turn's own TURN<n-1>_POSITIONS.txt - so a turn
       played again after a stop starts where it started the first time (the rolling POSITIONS.txt was already moved);
       a game begun before CShell 11 has only the rolling file; turn 1 starts from none */
    tposlen = 0;
    if (t_turn > 1) {
        o = put_str(tpnm, 0, "TURN");
        o = put5(tpnm, o, t_turn - 1);
        set_str(tpnm, o, "_POSITIONS.txt");
        tposlen = read_file(tpnm, tposb, 60000);
        if (tposlen < 0) tposlen = read_file("POSITIONS.txt", tposb, 60000);
    }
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
    /* this turn's own copy first (the next turn starts from it), then the rolling file the receipt names as before */
    t_name("_POSITIONS.txt");
    if (wfile(tfn, dbuf, pk) < 0) return 8;
    if (wfile("POSITIONS.txt", dbuf, pk) < 0) return 8;
    set_str(tfn, 0, "POSITIONS.txt");
    rec_add(dbuf, pk);
    t_name("_VIOLATIONS.txt");
    r = read_file(tfn, cbuf, 1000000);
    if (r < 0) r = 0;
    rec_add(cbuf, r);
    /* each menu handed in this turn, as kept (a turn with no menu keeps the receipt it always had) */
    p = 0;
    while (p < 6) {
        if (tmn_new[p]) {
            mt_fname(p);
            r = read_file(tfn, cbuf, 1000000);
            if (r < 0) return 8;
            rec_add(cbuf, r);
        }
        p++;
    }
    /* the zip this turn played, as kept on disk (ADDENDUM 9): the receipt now names what the turn was given, not only
       what it wrote, so a kept zip swapped after the game shows in the chain itself */
    tz_name("", t_turn);
    set_str(tfn, 0, tzn);
    r = read_file(tfn, cbuf, 1000000);
    if (r < 0) return 8;
    rec_add(cbuf, r);
    /* the coin's hand-off to the launcher (COIN_WIRING_DESIGN_1): this turn's scripts, market lines, accusations,
       and Sol's seven probe bytes 30 41 61 53 39 5A 0A. CShell 11: written BEFORE the chain line, so a stop between the
       two can never leave the coin the last turn's hand-offs (they are in no receipt; no chain changes) */
    if (wfile("CURRENT_SUBS.txt", tsub, tsublen) < 0) return 8;
    if (wfile("CURRENT_MARKET.txt", tmk, tmklen) < 0) return 8;
    if (wfile("CURRENT_ACCUSE.txt", tacc, tacclen) < 0) return 8;
    if (wfile("CURRENT_UNITS.txt", tun, tunlen) < 0) return 8;
    if (wfile("CURRENT_OBJECTS.txt", tob, toblen) < 0) return 8;
    if (wfile("probe_input.bin", "0AaS9Z\n", 7) < 0) return 8;
    /* build/BUILD.sh: for each script, our compiler chain twice (builds A and B), each stage's exit code kept;
       a list of commands only - the launcher runs it, nothing in it decides anything */
    if (tbuild) {
        o = put_str(dbuf, 0, "# BUILD.sh - written by kct_cshell turn: the compiler chain twice per script (A and B); nothing here decides\n");
        i = 0;
        while (i < tsublen) {
            k = i;
            while (k < tsublen && tsub[k] != ' ') k++;
            k++;
            nl = k;
            while (nl < tsublen && tsub[nl] != 10) nl++;
            o = put_str(dbuf, o, "\"$K\" < kct/lib/kct_sub_");
            o = k_nm(o, tsub + k, nl - k, ".c > /dev/null 2> ");
            o = k_nm(o, tsub + k, nl - k, ".source.txt; echo $? > ");
            o = k_nm(o, tsub + k, nl - k, ".source.rc\n");
            o = k_build(o, tsub + k, nl - k, "_a");
            o = k_build(o, tsub + k, nl - k, "_b");
            i = nl + 1;
        }
        if (wfile("build/BUILD.sh", dbuf, o) < 0) return 8;
    }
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
    o = put5(ln, o, t_turn);
    o = put_str(ln, o, " receipt ");
    o = put_str(ln, o, thex);
    ln[o] = ' ';
    o++;
    o = put_str(ln, o, mhex);
    ln[o] = 10;
    o++;
    /* the chain line is the turn's LAST write (CShell 11): everything the coin needs is already on disk */
    k = sys_open("TURN_CHAIN.txt", 1089, 420);
    if (k < 0) return 8;
    sys_write(k, ln, o);
    sys_close(k);
    return 0;
}

/* ================= the coin: probes and the scorekeeper (kct/team/COIN_WIRING_DESIGN_1.txt - PROPOSED for Captain Astra) =================
   probes  after the launcher ran build/BUILD.sh: reads each build's stage codes, compares builds A and B byte for byte,
           and writes build/RUN.sh - the five runs A B A B A on the seven probe bytes of every build that may run, and
           five fresh runs for each accusation. Only commands; nothing in RUN.sh decides anything.
   coin    the scorekeeper, the ONLY writer of event lines: SUBMIT per script, LIST per POST, ACCUSE with fresh runs,
           CLOSE from the Architect; what it cannot count it files in TURN<n>_COIN_VIOLATIONS.txt. The lines go on the end of
           EVENTS.txt and Gemini's counter (kct/lib/kct_autocount_core.c) is run over ALL of them, every turn in order:
           its ledger is the running total. Then the coin receipt is chained into TURN_CHAIN.txt after the world's line. */

struct ac_state cst;
/* One event cannot exceed the producer's entire per-turn event buffer. */
char coin_line[262146];
long cn_entity_from;
char cnew[262144];
long cnewlen;
char cvio[65536];
long cviolen;
char csub[65536];
long csublen;
char cmk[65536];
long cmklen;
char cacc[8192];
long cacclen;
char clane[1048576];
char crd[65536];
char cpth[512];
char cnm[2048];
long cnl[64];
long cpl[64];
long cdep[64];
long cdone[64];
long cn_n;
long cn_lane;
long cn_m0;
long cn_hex2;
long cn_elfn;
long cn_last;
long cn_close;
long cn_events;
long cn_lines;
long cn_runnable;
long cn_accn;
char crr[512];
char cans[72];
char cfnv[24];
char csrc[72];
char cp1[72];
char czero[4];
char ccalls[65536];
long ccallslen;
uint64_t cn_h;

long put_snum(char *dst, long at, long v)
{
    if (v < 0) {
        dst[at] = '-';
        at++;
        v = 0 - v;
    }
    return put_num(dst, at, v);
}

/* TURN_CHAIN.txt: the number of world turns (lines "turn ..."); the last line's first letter in cn_last; the last
   chain value in tprev */
long cn_turnno()
{
    long r;
    long i;
    long n;
    long k;
    r = read_file("TURN_CHAIN.txt", tout, 1000000);
    cn_last = 0;
    set_str(tprev, 0, "none");
    if (r <= 0) return 0;
    n = 0;
    i = 0;
    while (i < r) {
        if ((i == 0 || tout[i - 1] == 10) && tout[i] == 't') n++;
        i++;
    }
    i = r - 1;
    while (i > 0 && tout[i - 1] != 10) i--;
    cn_last = tout[i];
    if (r >= 65 && tout[r - 1] == 10) {
        k = 0;
        while (k < 64) {
            tprev[k] = tout[r - 65 + k];
            k++;
        }
        tprev[64] = 0;
    }
    return n;
}

/* "build/" + a + name + b into cpth */
long cn_path(char *a, char *nm, long nl, char *b)
{
    long o;
    o = put_str(cpth, 0, "build/");
    o = put_str(cpth, o, a);
    o = tc_add(cpth, o, 500, nm, nl);
    o = put_str(cpth, o, b);
    cpth[o] = 0;
    return o;
}

/* the number in a file the launcher wrote with "echo $?", or -1 */
long cn_rc(char *nm, long nl, char *suf)
{
    long n;
    long v;
    long i;
    cn_path("", nm, nl, suf);
    n = read_file(cpth, crd, 60000);
    if (n < 2 || n > 6 || crd[n - 1] != 10) return -1;
    v = 0;
    i = 0;
    while (i < n - 1) {
        if (crd[i] < '0' || crd[i] > '9') return -1;
        v = v * 10 + crd[i] - '0';
        i++;
    }
    return v;
}

long cn_idch(long c)
{
    if (c == '_') return 1;
    if (c >= 'a' && c <= 'z') return 1;
    if (c >= 'A' && c <= 'Z') return 1;
    if (c >= '0' && c <= '9') return 1;
    return 0;
}

/* 1 when the compiled text b[0..n) uses the word w other than as its own runtime label ":w" */
long cn_uses(char *b, long n, char *w, long wl)
{
    long i;
    i = 1;
    while (i + wl <= n) {
        if (b[i] == w[0] && same_bytes(b + i, w, wl)) {
            if (b[i - 1] != ':' && cn_idch(b[i - 1]) == 0) {
                if (i + wl == n) return 1;
                if (cn_idch(b[i + wl]) == 0) return 1;
            }
        }
        i++;
    }
    return 0;
}

/* build/<nm>: 0 may run; 1 not built (a stage code missing); 2 a stage failed; 3 builds A and B differ (the chain's
   fault, not the player's); 4 refused to run - it calls sys_open or sys_close; 5 its files cannot be read whole.
   A's codes in cn_lane cn_m0 cn_hex2; A's program in zin[0..cn_elfn) */
long cn_status(char *nm, long nl)
{
    long b1;
    long b2;
    long b3;
    long nb;
    long m;
    cn_elfn = 0;
    cn_lane = cn_rc(nm, nl, "_a.lane.rc");
    cn_m0 = cn_rc(nm, nl, "_a.m0.rc");
    cn_hex2 = cn_rc(nm, nl, "_a.hex2.rc");
    b1 = cn_rc(nm, nl, "_b.lane.rc");
    b2 = cn_rc(nm, nl, "_b.m0.rc");
    b3 = cn_rc(nm, nl, "_b.hex2.rc");
    if (cn_lane < 0 || cn_m0 < 0 || cn_hex2 < 0 || b1 < 0 || b2 < 0 || b3 < 0) return 1;
    if (b1 != cn_lane || b2 != cn_m0 || b3 != cn_hex2) return 3;
    if (cn_lane != 0 || cn_m0 != 0 || cn_hex2 != 0) return 2;
    cn_path("", nm, nl, "_a.elf");
    cn_elfn = read_file(cpth, zin, 1048000);
    cn_path("", nm, nl, "_b.elf");
    nb = read_file(cpth, zout, 1048000);
    if (cn_elfn <= 0 || nb <= 0) return 5;
    if (cn_elfn != nb || same_bytes(zin, zout, nb) == 0) return 3;
    cn_path("", nm, nl, "_a.m1");
    m = read_file(cpth, cbuf, 1048000);
    if (m <= 0) return 5;
    if (cn_uses(cbuf, m, "sys_open", 8) || cn_uses(cbuf, m, "sys_close", 9)) return 4;
    return 0;
}

/* dbuf[o..): the five runs A B A B A of build nm, kept as build/<tag>.p<i>.out .err .exit */
long cn_runs(long o, char *nm, long nl, char *tag, long tl)
{
    long i;
    o = put_str(dbuf, o, "chmod u+x ");
    o = k_nm(o, nm, nl, "_a.elf ");
    o = k_nm(o, nm, nl, "_b.elf\n");
    i = 1;
    while (i <= 5) {
        o = put_str(dbuf, o, "timeout 4 env -i ./");
        if (i == 2 || i == 4) o = k_nm(o, nm, nl, "_b.elf");
        else o = k_nm(o, nm, nl, "_a.elf");
        o = put_str(dbuf, o, " < ../probe_input.bin > ");
        o = k_nm(o, tag, tl, ".p");
        dbuf[o] = '0' + i;
        o++;
        o = put_str(dbuf, o, ".out 2> ");
        o = k_nm(o, tag, tl, ".p");
        dbuf[o] = '0' + i;
        o++;
        o = put_str(dbuf, o, ".err; echo $? > ");
        o = k_nm(o, tag, tl, ".p");
        dbuf[o] = '0' + i;
        o++;
        o = put_str(dbuf, o, ".exit\n");
        i++;
    }
    return o;
}

long cn_capf(char *tag, long tl, long i, char *ext)
{
    long o;
    o = put_str(cpth, 0, "build/");
    o = tc_add(cpth, o, 500, tag, tl);
    o = put_str(cpth, o, ".p");
    cpth[o] = '0' + i;
    o++;
    o = put_str(cpth, o, ext);
    cpth[o] = 0;
    return o;
}

/* run i of capture <tag>: 1 valid (exit 0, no error output, exactly 56 bytes out) with its replay hash (SHA-256 of a
   00 byte and the 56 bytes, Sol's contract) in crr + i*72, and run 1's answer (SHA-256 of the 56 bytes) in cans;
   0 invalid, crr + i*72 = "bad<i>" (it matches nothing); -1 never run (no exit file) */
long cn_cap(char *tag, long tl, long i)
{
    long n;
    long ok;
    char *d;
    d = crr + i * 72;
    cn_capf(tag, tl, i, ".exit");
    n = read_file(cpth, crd, 60000);
    if (n < 0) return -1;
    ok = 1;
    if (n != 2 || crd[0] != '0' || crd[1] != 10) ok = 0;
    cn_capf(tag, tl, i, ".err");
    n = read_file(cpth, crd, 60000);
    if (n != 0) ok = 0;
    cn_capf(tag, tl, i, ".out");
    n = read_file(cpth, crd, 60000);
    if (n != 56) ok = 0;
    if (ok == 0) {
        n = put_str(d, 0, "bad");
        d[n] = '0' + i;
        d[n + 1] = 0;
        return 0;
    }
    if (i == 1) {
        sha_init();
        sha_feed(crd, 56);
        sha_final(cans);
        cans[64] = 0;
    }
    czero[0] = 0;
    sha_init();
    sha_feed(czero, 1);
    sha_feed(crd, 56);
    sha_final(d);
    d[64] = 0;
    return 1;
}

/* FNV-1a 64 of b[0..n) as 0x and 16 lowercase hex digits in cfnv (Sol's elf_fnv); Gemini's own step and basis */
long cn_fnv(char *b, long n)
{
    long i;
    long o;
    cn_h = ((uint64_t)3421674724 << 32) | (uint64_t)2216829733;
    i = 0;
    while (i < n) {
        cn_h = ac_fnv_mix_byte(cn_h, b[i]);
        i++;
    }
    o = put_str(cfnv, 0, "0x");
    i = 0;
    while (i < 16) {
        cfnv[o] = hexd[(cn_h >> (60 - 4 * i)) & 15];
        o++;
        i++;
    }
    cfnv[o] = 0;
    return o;
}

/* is @fn_<s> already in ccalls */
long cn_has(char *s, long n)
{
    long i;
    long e;
    i = 0;
    while (i < ccallslen) {
        e = i;
        while (e < ccallslen && ccalls[e] != ',') e++;
        if (e - i - 4 == n && same_bytes(ccalls + i + 4, s, n)) return 1;
        i = e + 1;
    }
    return 0;
}

/* the other scripts build A of script s includes, as our compiler reports opening them ("our atom
   kct/lib/kct_sub_<name>.c"): ccalls = "@fn_<a>,@fn_<b>" or "-"; cdep[s] = which of this turn's scripts they are */
long cn_calls(long s)
{
    long n;
    long i;
    long j;
    long k;
    long t;
    char *nm;
    nm = cnm + s * 32;
    ccallslen = 0;
    cdep[s] = 0;
    ccalls[0] = '-';
    ccalls[1] = 0;
    cn_path("", nm, cnl[s], "_a.lane.txt");
    n = read_file(cpth, clane, 1048000);
    if (n < 0) return -1;
    i = 0;
    while (i + 25 <= n) {
        if (clane[i] == 'o' && same_bytes(clane + i, "our atom kct/lib/kct_sub_", 25)) {
            j = i + 25;
            k = j;
            while (k < n && clane[k] != '.' && clane[k] != 10) k++;
            if (k - j > 0 && k - j <= 24 && !(k - j == cnl[s] && same_bytes(clane + j, nm, k - j)) && cn_has(clane + j, k - j) == 0) {
                if (ccallslen > 0) {
                    ccalls[ccallslen] = ',';
                    ccallslen++;
                }
                ccallslen = put_str(ccalls, ccallslen, "@fn_");
                ccallslen = tc_add(ccalls, ccallslen, 65000, clane + j, k - j);
                t = 0;
                while (t < cn_n) {
                    if (cnl[t] == k - j && same_bytes(cnm + t * 32, clane + j, k - j)) cdep[s] = cdep[s] | (1 << t);
                    t++;
                }
            }
            i = k;
        } else {
            i++;
        }
    }
    if (ccallslen == 0) {
        ccalls[0] = '-';
        ccallslen = 1;
    }
    ccalls[ccallslen] = 0;
    return 0;
}

long cn_refused_output;

long cn_evn(char *s, long n)
{
    long i;
    if (n > 262144 - cnewlen) {
        cn_refused_output = 1;
        return -1;
    }
    i = 0;
    while (i < n) {
        cnew[cnewlen] = s[i];
        cnewlen++;
        i++;
    }
    return 0;
}

long cn_ev(char *s)
{
    return cn_evn(s, tc_slen(s));
}

long cn_vio(char *a, char *b, long bl, char *c)
{
    long need;
    long i;
    need = tc_slen(a) + bl + tc_slen(c) + 1;
    if (need > 65536 - cviolen) {
        cn_refused_output = 1;
        return -1;
    }
    cviolen = put_str(cvio, cviolen, a);
    i = 0;
    while (i < bl) {
        cvio[cviolen] = b[i];
        cviolen++;
        i++;
    }
    cviolen = put_str(cvio, cviolen, c);
    cvio[cviolen] = 10;
    cviolen++;
    return 0;
}

/* CURRENT_SUBS.txt ("<Player> <name>" lines, written by the turn) into cnm cnl cpl */
long cn_subs()
{
    long i;
    long k;
    long e;
    long p;
    cn_n = 0;
    csublen = read_file("CURRENT_SUBS.txt", csub, 65000);
    if (csublen < 0) return -1;
    i = 0;
    while (i < csublen && cn_n < 64) {
        k = i;
        while (k < csublen && csub[k] != ' ') k++;
        e = k + 1;
        while (e < csublen && csub[e] != 10) e++;
        p = 0;
        while (p < 6 && !(k - i == tc_slen(pmk + p * 8) && same_bytes(csub + i, pmk + p * 8, k - i))) p++;
        if (p < 6 && e - k - 1 > 0 && e - k - 1 <= 24) {
            cpl[cn_n] = p;
            cnl[cn_n] = e - k - 1;
            tc_add(cnm, cn_n * 32, cn_n * 32 + 30, csub + k + 1, e - k - 1);
            cn_n++;
        }
        i = e + 1;
    }
    return cn_n;
}

long cn_acctag(char *dst, long k)
{
    long o;
    o = put_str(dst, 0, "ACC");
    o = put5(dst, o, t_turn);
    dst[o] = '_';
    o++;
    o = put_num(dst, o, k);
    dst[o] = 0;
    return o;
}

long cmd_probes()
{
    long o;
    long s;
    long i;
    long e;
    long k;
    char tag[24];
    t_init();
    t_turn = cn_turnno();
    if (t_turn == 0 || cn_last != 't') return 9;
    if (cn_subs() < 0) return 8;
    cacclen = read_file("CURRENT_ACCUSE.txt", cacc, 8000);
    if (cacclen < 0) return 8;
    o = put_str(dbuf, 0, "# RUN.sh - written by kct_cshell probes: five runs A B A B A of each build that may run, on ../probe_input.bin; nothing here decides\nulimit -f 64\n");
    cn_runnable = 0;
    s = 0;
    while (s < cn_n) {
        if (cn_status(cnm + s * 32, cnl[s]) == 0) {
            o = cn_runs(o, cnm + s * 32, cnl[s], cnm + s * 32, cnl[s]);
            cn_runnable++;
        }
        s++;
    }
    cn_accn = 0;
    i = 0;
    while (i < cacclen) {
        e = i;
        while (e < cacclen && cacc[e] != 10) e++;
        cn_accn++;
        if (e > i && cn_status(cacc + i, e - i) == 0) {
            k = cn_acctag(tag, cn_accn);
            o = cn_runs(o, cacc + i, e - i, tag, k);
        }
        i = e + 1;
    }
    if (wfile("build/RUN.sh", dbuf, o) < 0) return 8;
    return 0;
}

/* the SUBMIT line for script s */
long cn_submit(long s)
{
    char *nm;
    long nl;
    long st;
    long i;
    long n;
    long r;
    long valid;
    long claim;
    long same;
    nm = cnm + s * 32;
    nl = cnl[s];
    st = cn_status(nm, nl);
    if (st == 1) {
        cn_vio("HELD, NO EVENT: ", nm, nl, " - not built (build/BUILD.sh did not run for it)");
        return 0;
    }
    if (st == 3) {
        cn_vio("HELD, NO EVENT: ", nm, nl, " - builds A and B differ: the compiler chain's fault, not the player's");
        return 0;
    }
    if (st == 5) {
        cn_vio("HELD, NO EVENT: ", nm, nl, " - its program or compiled text could not be read whole");
        return 0;
    }
    if (st == 0 || st == 4) cn_fnv(zin, cn_elfn);
    else set_str(cfnv, 0, "0x0000000000000000");
    i = put_str(cpth, 0, "build/kct/lib/kct_sub_");
    i = tc_add(cpth, i, 500, nm, nl);
    i = put_str(cpth, i, ".c");
    cpth[i] = 0;
    n = read_file(cpth, clane, 1048000);
    if (n < 0) {
        cn_vio("HELD, NO EVENT: ", nm, nl, " - its source could not be read");
        return 0;
    }
    sha_init();
    sha_feed(clane, n);
    sha_final(csrc);
    csrc[64] = 0;
    if (cn_calls(s) < 0) {
        cn_vio("HELD, NO EVENT: ", nm, nl, " - our compiler's report of what it opened could not be read whole");
        return 0;
    }
    set_str(cans, 0, "-");
    claim = 0;
    if (st == 0) {
        valid = 0;
        i = 1;
        while (i <= 5) {
            r = cn_cap(nm, nl, i);
            if (r < 0) {
                cn_vio("HELD, NO EVENT: ", nm, nl, " - its five runs were not made (build/RUN.sh did not run)");
                return 0;
            }
            valid = valid + r;
            i++;
        }
        /* PROPOSED: a script that never runs right (no valid run) is broken - counted as failed, no coin (the 2-copper tax
           is gone, log 890); one that runs but not five times the same is a false claim of determinism - the 25-silver fine */
        if (valid > 0) claim = 1;
        same = 0;
        if (valid == 5) {
            same = 1;
            i = 2;
            while (i <= 5) {
                if (same_bytes(crr + 72, crr + i * 72, 64) == 0) same = 0;
                i++;
            }
        }
        if (same) {
            /* five equal valid runs: the record an accusation is judged against */
            cn_path("", nm, nl, ".r1");
            crr[72 + 64] = 10;
            wfile(cpth, crr + 72, 65);
            crr[72 + 64] = 0;
        }
    } else {
        i = 1;
        while (i <= 5) {
            n = put_str(crr + i * 72, 0, "notrun");
            crr[i * 72 + n] = '0' + i;
            crr[i * 72 + n + 1] = 0;
            i++;
        }
        if (st == 4) cn_vio("REFUSED TO RUN: ", nm, nl, " - it calls sys_open or sys_close; a probe reads its 7 bytes and writes its 56 (PROPOSED); counted as a build that does not pass");
    }
    cn_ev("SUBMIT ");
    cn_ev(pmk + cpl[s] * 8);
    cn_ev(" ");
    cn_evn(nm, nl);
    cn_ev(" S 0 ");
    i = put_num(ln, 0, claim);
    i = put_str(ln, i, " ");
    i = put_num(ln, i, cn_lane);
    i = put_str(ln, i, " ");
    i = put_num(ln, i, cn_m0);
    i = put_str(ln, i, " ");
    i = put_num(ln, i, cn_hex2);
    i = put_str(ln, i, " ");
    ln[i] = 0;
    cn_ev(ln);
    cn_ev(csrc);
    cn_ev(" ");
    cn_ev(cfnv);
    i = 1;
    while (i <= 5) {
        cn_ev(" ");
        cn_ev(crr + i * 72);
        i++;
    }
    cn_ev(" ");
    cn_ev(cans);
    cn_ev(" ");
    cn_ev(ccalls);
    r = mc_eligible(s);
    if (r == 1) cn_ev(" MENU_OK");
    else {
        cn_ev(" MENU_NO");
        if (r == 0) cn_vio("MENU: ", nm, nl, " - no atom record for this script");
        if (r == 2) cn_vio("MENU: ", nm, nl, " - multiple atom IDs or a grouped record for this script");
        if (r == 3) cn_vio("MENU: ", nm, nl, " - source-only KCT check did not establish an atom");
    }
    cn_ev("\n");
    cn_events++;
    return 0;
}

/* CShell 16 (object pay, AM-6 AM-12; PROPOSED): CURRENT_OBJECTS.txt, written by the turn - for each object whose
   script built (cn_status 0) and ran five times the same, one OBJECT submission; its picture's fingerprint is its
   source and its signature, so a picture reused under another ID is a copy; no picture, no pixels (mints nothing) */
char cobj[65536];
long cn_objects()
{
    long n;
    long i;
    long j;
    long t;
    long w;
    long ws[4];
    long we[4];
    long st;
    long valid;
    long same;
    long r;
    n = read_file("CURRENT_OBJECTS.txt", cobj, 65000);
    if (n <= 0) return 0;
    i = 0;
    while (i < n) {
        j = i;
        while (j < n && cobj[j] != 10) j++;
        w = 0;
        t = i;
        while (t < j && w < 4) {
            ws[w] = t;
            while (t < j && cobj[t] != 32) t++;
            we[w] = t;
            w++;
            t++;
        }
        if (w == 4 && we[2] - ws[2] > 0 && we[2] - ws[2] < 32) {
            st = cn_status(cobj + ws[2], we[2] - ws[2]);
            valid = 0;
            same = 0;
            if (st == 0) {
                cn_fnv(zin, cn_elfn);
                r = 1;
                while (r <= 5) {
                    if (cn_cap(cobj + ws[2], we[2] - ws[2], r) == 1) valid++;
                    r++;
                }
                if (valid == 5) {
                    same = 1;
                    r = 2;
                    while (r <= 5) {
                        if (same_bytes(crr + 72, crr + r * 72, 64) == 0) same = 0;
                        r++;
                    }
                }
            }
            if (same == 0) {
                cn_vio("OBJECT, NO COIN: ", cobj + ws[1], we[1] - ws[1], " - its script did not build and run five times the same");
            } else {
                cn_ev("SUBMIT ");
                cn_evn(cobj + ws[0], we[0] - ws[0]);
                cn_ev(" ");
                cn_evn(cobj + ws[1], we[1] - ws[1]);
                if (cobj[ws[3]] == '-') cn_ev(" O 0 1 0 0 0 ");
                else cn_ev(" O 1 1 0 0 0 ");
                cn_evn(cobj + ws[3], we[3] - ws[3]);
                cn_ev(" ");
                cn_ev(cfnv);
                r = 1;
                while (r <= 5) {
                    cn_ev(" ");
                    cn_ev(crr + r * 72);
                    r++;
                }
                cn_ev(" ");
                cn_evn(cobj + ws[3], we[3] - ws[3]);
                cn_ev(" - MENU_OK\n");
                cn_events++;
            }
        }
        i = j + 1;
    }
    return 0;
}

/* POST <name> <price in copper> from player p (the line cmk[a..e)) -> LIST */
long cn_post(long p, long a, long e)
{
    long k;
    long t;
    k = a + 5;
    while (k < e && cmk[k] != ' ') k++;
    t = k + 1;
    while (t < e && cmk[t] >= '0' && cmk[t] <= '9') t++;
    if (k >= e || tc_name_ok(cmk + a + 5, k - a - 5) == 0 || t != e || t - k - 1 < 1 || t - k - 1 > 9) {
        cn_vio("REFUSED: a POST line must be POST <name> <price in copper, 1 to 9 digits>: ", cmk + a, e - a, "");
        return 0;
    }
    cn_ev("LIST ");
    cn_ev(pmk + p * 8);
    cn_ev(" ");
    cn_evn(cmk + a + 5, e - a - 5);
    cn_ev("\n");
    cn_events++;
    return 0;
}

/* ACCUSE <name> from player p, the k-th accusation of the turn: judged on five fresh runs against the record */
long cn_accuse(long p, char *nm, long nl, long k)
{
    long n;
    long i;
    long r;
    long tl;
    char tag[24];
    cn_path("", nm, nl, ".r1");
    n = read_file(cpth, crd, 60000);
    if (n != 65) {
        cn_vio("REFUSED: ACCUSE ", nm, nl, " - it has no build with five equal runs on record; nothing to accuse");
        return 0;
    }
    i = 0;
    while (i < 64) {
        cp1[i] = crd[i];
        i++;
    }
    cp1[64] = 0;
    tl = cn_acctag(tag, k);
    i = 1;
    while (i <= 5) {
        r = cn_cap(tag, tl, i);
        if (r < 0) {
            cn_vio("HELD, NO EVENT: ACCUSE ", nm, nl, " - its fresh runs were not made");
            return 0;
        }
        i++;
    }
    /* p1 = its recorded run; p2 = the first fresh run that differs from it, else the record again */
    n = 0;
    i = 1;
    while (i <= 5 && n == 0) {
        if (same_bytes(cp1, crr + i * 72, 65) == 0) n = i;
        i++;
    }
    cn_ev("ACCUSE ");
    cn_ev(pmk + p * 8);
    cn_ev(" ");
    cn_evn(nm, nl);
    cn_ev(" ");
    cn_ev(cp1);
    cn_ev(" ");
    if (n > 0) cn_ev(crr + n * 72);
    else cn_ev(cp1);
    cn_ev("\n");
    cn_events++;
    return 0;
}

/* CURRENT_MARKET.txt ("<Player> <line as written>"): the market's events, in order; CLOSE last */
/* POST <ID> <copper a copy> from player p (MENU_WIRING_DESIGN_1 ADDENDUM 1, PROPOSED): the price of one of its own
   3d_items on its kept menu, 0 to 1,000,000 copper a copy; one price for all, never changed (AM-8). Kept in ipid ippr for
   ITEM_PRICES.txt; another player may buy copies from the next turn on. */
/* the length of the ID after "POST " in cmk[a..e) when it is wholly one, with a space and more after it; else 0 */
long cn_postid(long a, long e)
{
    long l;
    if (e - a < 11) return 0;
    l = mp_idspan(cmk + a + 5);
    if (a + 5 + l + 1 < e && cmk[a + 5 + l] == ' ' && mp_idok(cmk + a + 5, l)) return l;
    return 0;
}

long cn_itempost(long p, long a, long e)
{
    long v;
    long it;
    long ip;
    long k;
    long l;
    l = cn_postid(a, e);
    v = -1;
    if (l > 0) v = mp_num(cmk, a + 6 + l, e);
    if (v < 0 || v > 1000000) {
        cn_vio("REFUSED: an item's price must be POST <ID> <copper a copy, 0 to 1,000,000>: ", cmk + a, e - a, "");
        return 0;
    }
    if (cmk[a + 5] != ml_letter(p)) {
        cn_vio("REFUSED: a price only on one's own item (the ID's letter is its maker's): ", cmk + a, e - a, "");
        return 0;
    }
    it = mt_find(cmk + a + 5);
    if (it < 0 || mown[it] != p || mtyp[it] != 2) {
        cn_vio("REFUSED: POST <ID> prices one of your own 3d_items on your kept menu: ", cmk + a, e - a, "");
        return 0;
    }
    ip = ip_find(cmk + a + 5);
    if (ip >= 0) {
        if (ippr[ip] != v) cn_vio("REFUSED: one price for all, never changed (AM-8) - this item has its price already: ", cmk + a, e - a, "");
        return 0;
    }
    if (ipn >= 8192) {
        cn_vio("REFUSED: the price list is full (8,192 items): ", cmk + a, e - a, "");
        return 0;
    }
    k = 0;
    while (k < l) {
        ipid[ipn * 8 + k] = cmk[a + 5 + k];
        k++;
    }
    ipid[ipn * 8 + l] = 0;
    ippr[ipn] = v;
    ipn++;
    return 0;
}

long cn_market()
{
    long i;
    long e;
    long k;
    long p;
    long a;
    long t;
    long acck;
    acck = 0;
    cn_close = 0;
    i = 0;
    while (i < cmklen) {
        e = i;
        while (e < cmklen && cmk[e] != 10) e++;
        k = i;
        while (k < e && cmk[k] != ' ') k++;
        p = 0;
        while (p < 6 && !(k - i == tc_slen(pmk + p * 8) && same_bytes(cmk + i, pmk + p * 8, k - i))) p++;
        a = k + 1;
        if (a > e) a = e;
        if (p >= 6) {
            cn_vio("REFUSED: a market line of no player: ", cmk + i, e - i, "");
        } else if (e - a > 7 && same_bytes(cmk + a, "ACCUSE ", 7)) {
            t = a + 7;
            while (t < e && cmk[t] != ' ') t++;
            if (tc_name_ok(cmk + a + 7, t - a - 7)) {
                acck++;
                if (p == 5) cn_vio("REFUSED: the Architect does not play for coin: ", cmk + i, e - i, "");
                else if (t != e) cn_vio("REFUSED: an ACCUSE line must be ACCUSE <entity>: ", cmk + i, e - i, "");
                else cn_accuse(p, cmk + a + 7, t - a - 7, acck);
            } else {
                cn_vio("REFUSED: an ACCUSE line must be ACCUSE <entity>: ", cmk + i, e - i, "");
            }
        } else if (e - a == 5 && same_bytes(cmk + a, "CLOSE", 5)) {
            if (p == 5) cn_close = 1;
            else cn_vio("REFUSED: only the Architect closes the game: ", cmk + i, e - i, "");
        } else if (e - a > 5 && same_bytes(cmk + a, "POST ", 5)) {
            if (p == 5) cn_vio("REFUSED: the Architect does not play for coin: ", cmk + i, e - i, "");
            else if (cn_postid(a, e) > 0) cn_itempost(p, a, e);
            else cn_post(p, a, e);
        } else if (e - a > 8 && same_bytes(cmk + a, "FALSEAD ", 8)) {
            cn_vio("FILED, NOT COUNTED: ", cmk + i, e - i, " - a listing does not yet carry a test of its claim (AM-9 PROPOSED), and the counter would fine on the line's word alone");
        } else {
            cn_vio("REFUSED: not a market line (POST, ACCUSE, FALSEAD; CLOSE from the Architect): ", cmk + i, e - i, "");
        }
        i = e + 1;
    }
    if (cn_close) {
        cn_ev("CLOSE\n");
        cn_events++;
    }
    return 0;
}

char *cn_mname(long m)
{
    if (m == 0) return "Gemini";
    if (m == 1) return "Opus";
    if (m == 2) return "Sol";
    if (m == 3) return "Astra";
    if (m == 4) return "Kimi";
    return "none";
}

char *cn_cname(long c)
{
    if (c == 1) return "MINT_SCR a script minted";
    if (c == 2) return "MINT_OBJ an object minted";
    if (c == 3) return "MINT_ZERO counted, mints nothing";
    if (c == 4) return "FAIL_KCT did not build or did not run right: no coin";
    if (c == 5) return "FALSE_DET claimed determinism, runs differ: the 25-silver fine";
    if (c == 6) return "COPY a name, source or answers already on the register: no coin";
    if (c == 7) return "LIST listed for sale";
    if (c == 8) return "LIST_NOKCT listed what never passed: refused";
    if (c == 9) return "EMBARGO not its own, or a second price: refused";
    if (c == 10) return "BUY bought";
    if (c == 11) return "BUY_REFUSE a use refused";
    if (c == 12) return "PATENT the right to use, paid to the owner";
    if (c == 13) return "BOUNTY an accusation proved: the builder pays the accuser";
    if (c == 14) return "WRONG_ACC an accusation disproved: the accuser pays the builder, little boy blue";
    if (c == 15) return "FALSE_AD";
    if (c == 16) return "HOST_FINE";
    if (c == 17) return "CLOSE the game closed";
    if (c == 18) return "UNIT copies of another player's item bought, paid to its maker";
    if (c == 19) return "REGISTER_FULL";
    return "UNKNOWN";
}

long cn_money(long o, long v)
{
    long a;
    a = v;
    if (v < 0) {
        o = put_str(dbuf, o, "minus ");
        a = 0 - v;
    }
    if (a >= 10000) {
        o = put_num(dbuf, o, a / 10000);
        o = put_str(dbuf, o, " gold ");
    }
    if (a >= 100) {
        o = put_num(dbuf, o, (a / 100) % 100);
        o = put_str(dbuf, o, " silver ");
    }
    o = put_num(dbuf, o, a % 100);
    o = put_str(dbuf, o, " copper");
    return o;
}

long cn_ent(long o, long eid)
{
    long k;
    if (eid < 0 || eid >= cst.entity_count) return put_str(dbuf, o, "(none)");
    k = 0;
    while (k < 31 && cst.ent_name[eid * 32 + k] != 0) {
        dbuf[o] = cst.ent_name[eid * 32 + k];
        o++;
        k++;
    }
    return o;
}

long cn_count(long o, char *a, long v)
{
    o = put_str(dbuf, o, a);
    o = put_snum(dbuf, o, v);
    return o;
}

/* Ledger and register are written in bounded pieces; each receipt covers
   the whole file. All variable-length lines have fixed-size source fields. */
long cn_output_fd;

long cn_output_begin()
{
    cn_output_fd = sys_open(tfn, 577, 420);
    if (cn_output_fd < 0) return -1;
    sha_init();
    return 0;
}

long cn_output_chunk(long n)
{
    if (cn_write_all(cn_output_fd, dbuf, n) < 0) {
        sys_close(cn_output_fd);
        return -1;
    }
    sha_feed(dbuf, n);
    return 0;
}

long cn_output_finish(long n)
{
    if (cn_output_chunk(n) < 0) return -1;
    if (sys_close(cn_output_fd) < 0) return -1;
    sha_final(thex);
    return rec_put();
}

long cn_ledger()
{
    long o;
    long m;
    long r;
    long c;
    long k;
    t_name("_LEDGER.txt");
    if (cn_output_begin() < 0) return -1;
    o = put_str(dbuf, 0, "THE COIN LEDGER after turn ");
    o = put_num(dbuf, o, t_turn);
    o = put_str(dbuf, o, " - Gemini's counter (kct/lib/kct_autocount_core.c) run over every line of EVENTS.txt, every turn in order: the running total.\n");
    o = cn_count(o, "event lines this turn ", cn_events);
    o = cn_count(o, ", in all ", cn_lines);
    o = cn_count(o, "\ncounter rows ", cst.log_count);
    o = cn_count(o, ", rows this turn ", cst.log_kept);
    o = put_str(dbuf, o, "\ncounter chain 0x");
    k = 0;
    while (k < 16) {
        dbuf[o] = hexd[(cst.chain_head >> (60 - 4 * k)) & 15];
        o++;
        k++;
    }
    /* read from the counter's own constant, so this line can never say what the counter does not do */
    o = cn_count(o, "\na failure costs ", AC_FAIL_TAX);
    o = put_str(dbuf, o, " copper (AC_FAIL_TAX); it earns nothing and is filed - the 2-copper tax is gone (log 890)");
    o = put_str(dbuf, o, "\nWALLETS (100 copper = 1 silver, 100 silver = 1 gold; a wallet may go below zero)\n");
    m = 0;
    while (m < 5) {
        o = put_str(dbuf, o, "  ");
        o = put_str(dbuf, o, cn_mname(m));
        o = put_str(dbuf, o, " ");
        o = cn_money(o, cst.wallet_copper[m]);
        o = cn_count(o, " (", cst.wallet_copper[m]);
        o = cn_count(o, " copper) - minted ", cst.minted_cnt[m]);
        o = cn_count(o, ", failures ", cst.fail_tax_cnt[m]);
        o = cn_count(o, ", 25-silver fines ", cst.fine_25s_cnt[m]);
        o = cn_count(o, ", sales ", cst.sales_cnt[m]);
        o = cn_count(o, ", buys ", cst.buys_cnt[m]);
        o = cn_count(o, ", little boy blue stamps ", cst.lbb_stamp_cnt[m]);
        dbuf[o] = 10;
        o++;
        m++;
    }
    o = put_str(dbuf, o, "TEAM BANK ");
    o = cn_money(o, cst.treasury_copper);
    o = cn_count(o, "\nTOTALS failures ", cst.total_fail_taxes);
    o = cn_count(o, ", false determinism fines ", cst.total_false_det);
    o = cn_count(o, ", copies ", cst.total_copies);
    o = cn_count(o, ", wrong accusations ", cst.total_wrong_acc);
    o = cn_count(o, ", bounties ", cst.total_bounties);
    o = cn_count(o, ", patent payments ", cst.total_patents);
    o = cn_count(o, ", refused uses ", cst.total_buy_refused);
    o = cn_count(o, ", false ads ", cst.total_false_ads);
    o = cn_count(o, ", host fines ", cst.total_host_fines);
    o = cn_count(o, "\nREGISTER ", cst.entity_count);
    o = cn_count(o, " of ", AC_MAX_ENTITIES);
    o = cn_count(o, " entities; new this turn ", cst.entity_count - cn_entity_from);
    dbuf[o] = 10;
    o++;
    k = cn_entity_from;
    while (k < cst.entity_count) {
        if (o >= 950000) {
            if (cn_output_chunk(o) < 0) return -1;
            o = 0;
        }
        o = put_str(dbuf, o, "  ");
        o = cn_ent(o, k);
        o = put_str(dbuf, o, " - ");
        o = put_str(dbuf, o, cn_mname(cst.ent_owner[k]));
        if (cst.ent_kind[k]) o = put_str(dbuf, o, ", object");
        else o = put_str(dbuf, o, ", script");
        if (cst.ent_listed[k]) {
            o = cn_count(o, ", listed at ", cst.ent_price[k]);
            o = put_str(dbuf, o, " copper");
        } else {
            o = put_str(dbuf, o, ", not listed");
        }
        dbuf[o] = 10;
        o++;
        k++;
    }
    if (cst.closed == 0) o = put_str(dbuf, o, "GAME open\n");
    else if (cst.coin_winner < 0) o = put_str(dbuf, o, "GAME closed - a tie at the top: sudden death in the next round (AM-16)\n");
    else {
        o = put_str(dbuf, o, "GAME closed - winner ");
        o = put_str(dbuf, o, cn_mname(cst.coin_winner));
        dbuf[o] = 10;
        o++;
    }
    o = put_str(dbuf, o, "ROWS (number, what, who, on what, copper)\n");
    r = 0;
    while (r < cst.log_kept) {
        if (o >= 950000) {
            if (cn_output_chunk(o) < 0) return -1;
            o = 0;
        }
        c = cst.log_code[r];
        o = cn_count(o, "  ", cst.log_keep_from + r + 1);
        o = put_str(dbuf, o, " ");
        o = put_str(dbuf, o, cn_cname(c));
        o = put_str(dbuf, o, " - ");
        o = put_str(dbuf, o, cn_mname(cst.log_actor[r]));
        if (c == 1 || c == 2 || c == 3 || c == 7 || c == 9 || c == 10 || c == 11 || c == 12) {
            o = put_str(dbuf, o, " on ");
            o = cn_ent(o, cst.log_other[r]);
        } else if (c == 13 || c == 14) {
            o = put_str(dbuf, o, " against ");
            o = put_str(dbuf, o, cn_mname(cst.log_other[r]));
        } else if (c == 15) {
            o = put_str(dbuf, o, " buyer ");
            o = put_str(dbuf, o, cn_mname(cst.log_other[r]));
        } else if (c == 18) {
            o = put_str(dbuf, o, " to ");
            o = put_str(dbuf, o, cn_mname(cst.log_other[r]));
        }
        o = cn_count(o, " ", cst.log_delta[r]);
        dbuf[o] = 10;
        o++;
        r++;
    }
    return cn_output_finish(o);
}

long cn_register()
{
    long o;
    long k;
    long h;
    set_str(tfn, 0, "REGISTER.txt");
    if (cn_output_begin() < 0) return -1;
    o = cn_count(0, "REGISTER after turn ", t_turn);
    o = cn_count(o, " entities ", cst.entity_count);
    o = cn_count(o, " capacity ", AC_MAX_ENTITIES);
    o = put_str(dbuf, o, "\n# entity | owner | kind | listed | copper | buyers mask | source SHA-256 | probe signature | executable FNV\n");
    k = 0;
    while (k < cst.entity_count) {
        if (o >= 950000) {
            if (cn_output_chunk(o) < 0) return -1;
            o = 0;
        }
        o = cn_ent(o, k);
        o = put_str(dbuf, o, " | ");
        o = put_str(dbuf, o, cn_mname(cst.ent_owner[k]));
        if (cst.ent_kind[k]) o = put_str(dbuf, o, " | object");
        else o = put_str(dbuf, o, " | script");
        o = cn_count(o, " | ", cst.ent_listed[k]);
        o = cn_count(o, " | ", cst.ent_price[k]);
        o = cn_count(o, " | ", cst.ent_buyers_mask[k]);
        o = put_str(dbuf, o, " | ");
        o = put_str(dbuf, o, cst.ent_sha + k * AC_HASH_STRIDE);
        o = put_str(dbuf, o, " | ");
        o = put_str(dbuf, o, cst.ent_psig + k * AC_HASH_STRIDE);
        o = put_str(dbuf, o, " | ");
        h = 0;
        while (h < 16) {
            dbuf[o] = hexd[(cst.ent_fnv[k] >> (60 - 4 * h)) & 15];
            o++;
            h++;
        }
        dbuf[o] = 10;
        o++;
        k++;
    }
    return cn_output_finish(o);
}

long cn_board()
{
    long o;
    long used[5];
    long n;
    long m;
    long best;
    long k;
    o = put_str(dbuf, 0, "SCOREBOARD after turn ");
    o = put_num(dbuf, o, t_turn);
    o = put_str(dbuf, o, " - the running total of every turn\n");
    m = 0;
    while (m < 5) {
        used[m] = 0;
        m++;
    }
    n = 1;
    while (n <= 5) {
        best = -1;
        m = 0;
        while (m < 5) {
            if (used[m] == 0 && (best < 0 || cst.wallet_copper[m] > cst.wallet_copper[best])) best = m;
            m++;
        }
        used[best] = 1;
        o = cn_count(o, "  ", n);
        o = put_str(dbuf, o, ". ");
        o = put_str(dbuf, o, cn_mname(best));
        o = put_str(dbuf, o, ", ");
        o = cn_money(o, cst.wallet_copper[best]);
        dbuf[o] = 10;
        o++;
        n++;
    }
    o = put_str(dbuf, o, "  Team bank, ");
    o = cn_money(o, cst.treasury_copper);
    o = put_str(dbuf, o, "\n  Little boy blue stamps:");
    k = 0;
    m = 0;
    while (m < 5) {
        if (cst.lbb_stamp_cnt[m] > 0) {
            o = put_str(dbuf, o, " ");
            o = put_str(dbuf, o, cn_mname(m));
            o = cn_count(o, " ", cst.lbb_stamp_cnt[m]);
            k++;
        }
        m++;
    }
    if (k == 0) o = put_str(dbuf, o, " none");
    if (cst.closed == 0) o = put_str(dbuf, o, "\n  The game is open.\n");
    else if (cst.coin_winner < 0) o = put_str(dbuf, o, "\n  The game is closed: a tie at the top, sudden death in the next round (AM-16).\n");
    else {
        o = put_str(dbuf, o, "\n  The game is closed. The winner is ");
        o = put_str(dbuf, o, cn_mname(cst.coin_winner));
        o = put_str(dbuf, o, ".\n");
    }
    return o;
}

/* ===== the menu at the coin (MENU_WIRING_DESIGN_1 ADDENDUM 1, PROPOSED): the central menu, the owned list, the prices ===== */

/* every kept menu into the table (quietly - the turn filed what it refused), the price list and the owned list */
long mc_load()
{
    long p;
    long r;
    t_quiet = 1;
    mn_n = 0;
    p = 0;
    while (p < 6) {
        tmn_new[p] = 0;
        tmnl[p] = 0;
        mt_fname(p);
        r = read_file(tfn, km_base(p), 1048576);
        if (r > 0) {
            tmnl[p] = r;
            mp_blank(km_base(p), r);
            mp_menu(p, 1, 0);
        }
        p++;
    }
    t_quiet = 0;
    ip_load();
    ow_load();
    return 0;
}

/* this turn's copies bought (CURRENT_UNITS.txt, written by the turn): each line onto the events for Gemini's counter,
   each count onto the owned list */
long cn_units()
{
    long r;
    long i;
    long j;
    r = read_file("CURRENT_UNITS.txt", mfb, 1048000);
    i = 0;
    while (i < r) {
        j = i;
        while (j < r && mfb[j] != 10) j++;
        if (j - i > 5 && same_bytes(mfb + i, "UNIT ", 5)) {
            cn_evn(mfb + i, j - i);
            cn_ev("\n");
            cn_events++;
        }
        i = j + 1;
    }
    return 0;
}

long mc_first;

/* dbuf[o..): the record's paths of one kind, as "<word> <path>", parted by ", " */
long mc_files(long o, char *s, long kind, char *word)
{
    long k;
    k = 0;
    while (k < rnp) {
        if (rpk[k] == kind) {
            if (mc_first == 0) o = put_str(dbuf, o, ", ");
            mc_first = 0;
            o = put_str(dbuf, o, word);
            o = tc_add(dbuf, o, 1048576, s + rpo[k], rpl[k]);
        }
        k++;
    }
    return o;
}

/* 8192 records, each with at most 16 paths. The open-addressed table is
   at most half full. Each key uses its maker and exact script basename.
   String offsets point into that maker's resident menu. Grouped records
   have a verdict for every member, but cannot nominate a standalone tool. */
#define MENU_SLOTS 262144
int32_t menu_item[MENU_SLOTS];
int32_t menu_name[MENU_SLOTS];
int32_t menu_length[MENU_SLOTS];
int32_t menu_refs[MENU_SLOTS];
int32_t menu_group[MENU_SLOTS];
int32_t menu_run[MENU_SLOTS];
int32_t menu_ineligible[MENU_SLOTS];
int32_t menu_lane[MENU_SLOTS];
int32_t menu_m0[MENU_SLOTS];
int32_t menu_hex[MENU_SLOTS];

long mc_slot(long player, char *name, long n)
{
    long pos;
    long i;
    long it;
    pos = player + 1;
    i = 0;
    while (i < n) {
        pos = (pos * 33 + name[i]) & (MENU_SLOTS - 1);
        i++;
    }
    while (menu_item[pos] != 0) {
        it = menu_item[pos] - 1;
        if (mown[it] == player && menu_length[pos] == n &&
            same_bytes(km_base(player) + menu_name[pos], name, n)) return pos;
        pos = (pos + 1) & (MENU_SLOTS - 1);
    }
    return pos;
}

long mc_basename(char *s, long a, long e, long p)
{
    long ownerlen;
    long start;
    ownerlen = pl_len(p);
    start = a + ownerlen + 9;
    if (start + 2 >= e || !same_bytes(s + a, plo + p * 8, ownerlen) ||
        !mp_at(s, a + ownerlen, e, "/scripts/") || s[e-2] != '.' || s[e-1] != 'c') return -1;
    if (!tc_name_ok(s + start, e - 2 - start)) return -1;
    return start;
}

long mc_index()
{
    long k;
    long it;
    long slot;
    long p;
    long start;
    long end;
    char *s;
    slot = 0;
    while (slot < MENU_SLOTS) {
        menu_item[slot] = 0;
        slot++;
    }
    it = 0;
    while (it < mn_n) {
        if (mtyp[it] == 1) {
            p = mown[it];
            s = km_base(p);
            mp_record(s, mrs[it], tmnl[p], p, 0);
            k = 0;
            while (k < rnp) {
                end = rpo[k] + rpl[k];
                start = mc_basename(s, rpo[k], end, p);
                if (start >= 0) {
                    slot = mc_slot(p, s + start, end - 2 - start);
                    if (menu_item[slot] == 0) {
                        menu_item[slot] = it + 1;
                        menu_name[slot] = start;
                        menu_length[slot] = end - 2 - start;
                        menu_refs[slot] = 0;
                        menu_group[slot] = 0;
                        menu_run[slot] = 0;
                    }
                    menu_refs[slot]++;
                    if (rnp > 1) menu_group[slot] = 1;
                }
                k++;
            }
        }
        it++;
    }
    return 0;
}

/* The source-only lane diagnostic excludes the generated wrapper and shared
   probe. KCT prints a summary when it opened other inputs. */
long mc_eligible(long s)
{
    long slot;
    long rc;
    long n;
    char *name;
    name = cnm + s * 32;
    slot = mc_slot(cpl[s], name, cnl[s]);
    if (menu_item[slot] == 0) return 0;
    if (menu_refs[slot] != 1 || menu_group[slot]) return 2;
    rc = cn_rc(name, cnl[s], ".source.rc");
    if (rc != 0) return 3;
    cn_path("", name, cnl[s], ".source.txt");
    n = read_file(cpth, clane, 1048000);
    if (n < 0) return 3;
    if (mp_find(clane, 0, n, "kct_cc: report includes ") >= 0) return 3;
    return 1;
}

/* Index the latest probe results while the history already flows through
   the counter. Token numbers include SUBMIT at zero. */
long cn_event_line(char *line, long len)
{
    long a[18];
    long e[18];
    long pos;
    long k;
    long p;
    long slot;
    long end;
    long count;
    long before;
    before = cst.log_count;
    if (ac_dispatch(2, &cst, line, len) < 0) return -1;
    cn_lines++;
    end = len - 1;
    if (end < 5) return 0;
    if (same_bytes(line, "UNIT ", 5)) {
        if (cst.log_count == before || cst.last_log_code != AC_LOG_UNIT) return 0;
        pos = 5;
        k = 0;
        while (k < 5) {
            a[k] = mt_next(line, pos, end);
            e[k] = tk_e;
            pos = tk_e;
            k++;
        }
        p = mt_pl(line, a[0], e[0]);
        count = mp_num(line, a[2], e[2]);
        if (p >= 0 && count > 0 && mp_idok(line + a[4], e[4] - a[4])) {
            if (ow_add(p, line + a[4], count) < 0) return -1;
        }
        return 0;
    }
    if (end < 7 || !same_bytes(line, "SUBMIT ", 7)) return 0;
    pos = 7;
    k = 1;
    while (k <= 15) {
        a[k] = mt_next(line, pos, end);
        e[k] = tk_e;
        if (a[k] == e[k]) return -1;
        pos = tk_e;
        k++;
    }
    p = mt_pl(line, a[1], e[1]);
    if (p < 0) return -1;
    slot = mc_slot(p, line + a[2], e[2] - a[2]);
    if (menu_item[slot] == 0) return 0;
    menu_lane[slot] = mp_num(line, a[6], e[6]);
    menu_m0[slot] = mp_num(line, a[7], e[7]);
    menu_hex[slot] = mp_num(line, a[8], e[8]);
    menu_run[slot] = 1;
    menu_ineligible[slot] = end >= 8 && same_bytes(line + end - 8, " MENU_NO", 8);
    if (e[11] - a[11] == 7 && same_bytes(line + a[11], "notrun1", 7)) menu_run[slot] = 4;
    if (line[a[5]] == '1') {
        menu_run[slot] = 2;
        k = 12;
        while (k <= 15) {
            if (e[k] - a[k] != e[11] - a[11] ||
                !same_bytes(line + a[k], line + a[11], e[11] - a[11])) menu_run[slot] = 3;
            k++;
        }
    }
    return 0;
}

long mc_atom(long o, char *s, long a, long e, long p)
{
    long start;
    long slot;
    start = mc_basename(s, a, e, p);
    if (start < 0) return put_str(dbuf, o, "invalid script path");
    slot = mc_slot(p, s + start, e - 2 - start);
    if (menu_item[slot] == 0 || menu_run[slot] == 0) return put_str(dbuf, o, "no submitted probe result");
    o = cn_count(o, "KCT lane ", menu_lane[slot]);
    o = cn_count(o, " m0 ", menu_m0[slot]);
    o = cn_count(o, " hex2 ", menu_hex[slot]);
    if (menu_refs[slot] != 1 || menu_group[slot]) o = put_str(dbuf, o, ", ambiguous menu path");
    if (menu_ineligible[slot]) o = put_str(dbuf, o, ", ineligible at submission");
    if (menu_run[slot] == 2) return put_str(dbuf, o, ", five runs steady");
    if (menu_run[slot] == 3) return put_str(dbuf, o, ", five runs differ");
    if (menu_run[slot] == 4) return put_str(dbuf, o, ", probes not run");
    return put_str(dbuf, o, ", no clean run");
}

/* dbuf[0..o) onto the central menu's file and its fingerprint; -1 when it cannot be written */
long mc_fd;
long mc_flush(long o)
{
    long i;
    long r;
    sha_feed(dbuf, o);
    i = 0;
    while (i < o) {
        r = sys_write(mc_fd, dbuf + i, o - i);
        if (r <= 0) return -1;
        i += r;
    }
    return 0;
}

/* CENTRAL_MENU.txt (the name in tfn): every kept record of every player, one line each, searchable (the Architect: "the
   menu goes to a central list so it's searchable"). Written piece by piece as it is made, fingerprinted as it goes, its
   receipt line added - any size (ADDENDUM 3: thousands of records do not fit one buffer). 0 written; -1 not */
long mc_central()
{
    long o;
    long it;
    long p;
    long k;
    long ip;
    char *s;
    mc_fd = sys_open(tfn, 577, 420);
    if (mc_fd < 0) return -1;
    sha_init();
    o = put_str(dbuf, 0, "# THE CENTRAL MENU after turn ");
    o = put_num(dbuf, o, t_turn);
    o = put_str(dbuf, o, " - every kept record of every player, one line each; written whole by kct_cshell coin (kct/team/MENU_WIRING_DESIGN_1.txt ADDENDUM 1, PROPOSED)\n");
    o = put_str(dbuf, o, "# ID | maker | name | type | its files | a 3d_item: its size in feet and its price a copy; an atom: what our compiler said | description | metadata\n");
    it = 0;
    while (it < mn_n) {
        /* a line is at most about 4,500 bytes (16 files, a description, metadata): out to the file while 8,000 still fit */
        if (o + 8000 > 1048576) {
            if (mc_flush(o) < 0) {
                sys_close(mc_fd);
                return -1;
            }
            o = 0;
        }
        p = mown[it];
        s = km_base(p);
        mp_record(s, mrs[it], tmnl[p], p, 0);
        o = tc_add(dbuf, o, 1048576, rid, ridl);
        o = put_str(dbuf, o, " | ");
        o = put_str(dbuf, o, pmk + p * 8);
        o = put_str(dbuf, o, " | ");
        o = tc_add(dbuf, o, 1048576, s + rnm, rnml);
        o = put_str(dbuf, o, " | ");
        o = put_str(dbuf, o, mt_tname(rtype));
        if (rform == 1) o = put_str(dbuf, o, " object");
        if (rform == 2) o = put_str(dbuf, o, " array");
        o = put_str(dbuf, o, " | ");
        mc_first = 1;
        o = mc_files(o, s, 'f', "file ");
        o = mc_files(o, s, 's', "script ");
        o = mc_files(o, s, 'i', "image ");
        if (rtype == 2) {
            o = put_str(dbuf, o, " | ");
            o = put_num(dbuf, o, rpx);
            o = put_str(dbuf, o, " x ");
            o = put_num(dbuf, o, rpy);
            o = put_str(dbuf, o, " x ");
            o = put_num(dbuf, o, rpz);
            o = put_str(dbuf, o, " feet, ");
            ip = ip_find(rid);
            if (p == 5) o = put_str(dbuf, o, "not for sale (the Architect's)");
            else if (ip < 0) o = put_str(dbuf, o, "not for sale yet (no price posted)");
            else {
                o = put_num(dbuf, o, ippr[ip]);
                o = put_str(dbuf, o, " copper a copy");
            }
        }
        if (rtype == 1) {
            o = put_str(dbuf, o, " | ");
            k = 0;
            mc_first = 1;
            while (k < rnp) {
                if (mc_first == 0) o = put_str(dbuf, o, "; ");
                mc_first = 0;
                o = mc_atom(o, s, rpo[k], rpo[k] + rpl[k], p);
                k++;
            }
        }
        o = put_str(dbuf, o, " | ");
        o = tc_add(dbuf, o, 1048576, s + rdo, rdl);
        if (rml >= 0) {
            o = put_str(dbuf, o, " | metadata: ");
            o = tc_add(dbuf, o, 1048576, s + rmo, rml);
        }
        dbuf[o] = 10;
        o++;
        it++;
    }
    if (mc_flush(o) < 0) {
        sys_close(mc_fd);
        return -1;
    }
    sys_close(mc_fd);
    sha_final(thex);
    rec_put();
    return 0;
}

/* OWNED.txt into dbuf: what each player may use (the Architect: "make an owned list and they get to use the owned list") */
long mc_owned()
{
    long o;
    long p;
    long it;
    long k;
    o = put_str(dbuf, 0, "# THE OWNED LIST after turn ");
    o = put_num(dbuf, o, t_turn);
    o = put_str(dbuf, o, " - what each player may use; written whole by kct_cshell coin (kct/team/MENU_WIRING_DESIGN_1.txt ADDENDUM 1, PROPOSED)\n");
    o = put_str(dbuf, o, "# <player> <ID> made = its own item, every copy free;  <player> <ID> <n> = n copies of another player's item, bought and kept for good\n");
    p = 0;
    while (p < 6) {
        it = 0;
        while (it < mn_n) {
            if (mown[it] == p) {
                o = put_str(dbuf, o, pmk + p * 8);
                o = put_str(dbuf, o, " ");
                o = tc_add(dbuf, o, 1048576, mid + it * 8, mp_idspan(mid + it * 8));
                o = put_str(dbuf, o, " made\n");
            }
            it++;
        }
        k = 0;
        while (k < ow_n) {
            if (owpl[k] == p) {
                o = put_str(dbuf, o, pmk + p * 8);
                o = put_str(dbuf, o, " ");
                o = tc_add(dbuf, o, 1048576, owid + k * 8, mp_idspan(owid + k * 8));
                o = put_str(dbuf, o, " ");
                o = put_num(dbuf, o, owc[k]);
                dbuf[o] = 10;
                o++;
            }
            k++;
        }
        p++;
    }
    return o;
}

/* ITEM_PRICES.txt into dbuf */
long mc_prices()
{
    long o;
    long k;
    o = put_str(dbuf, 0, "# THE ITEM PRICES after turn ");
    o = put_num(dbuf, o, t_turn);
    o = put_str(dbuf, o, " - <ID> <copper a copy>, posted by the item's maker (POST <ID> <price> in market.txt); one price for all, never changed (AM-8); written whole by kct_cshell coin\n");
    k = 0;
    while (k < ipn) {
        o = tc_add(dbuf, o, 1048576, ipid + k * 8, mp_idspan(ipid + k * 8));
        o = put_str(dbuf, o, " ");
        o = put_num(dbuf, o, ippr[k]);
        dbuf[o] = 10;
        o++;
        k++;
    }
    return o;
}

/* after a coin (HOSTING_DESIGN_1 ADDENDUM 5): the fingerprints gather took for this turn become the bundles last played,
   BUNDLES_TAKEN.txt; a turn played from a hand-made zip has none waiting and changes nothing. CShell 13: the list is
   every bundle fingerprint ever taken, refused or passed over (the Architect's phone numbers its downloads, log 937) */
char gt_seen[1048576];
long gt_sl;
long gt_commit()
{
    long r;
    r = read_file("GATHER_PENDING.txt", gt_seen, 1048000);
    if (r <= 0) return 0;
    if (wfile("BUNDLES_TAKEN.txt", gt_seen, r) < 0) return -1;
    if (wfile("GATHER_PENDING.txt", gt_seen, 0) < 0) return -1;
    return 0;
}

long cmd_coin()
{
    long s;
    long o;
    long k;
    long i;
    long left;
    long pass;
    long donemask;
    t_init();
    t_turn = cn_turnno();
    if (t_turn == 0 || cn_last != 't') return 9;
    if (cn_subs() < 0) return 8;
    mc_load();
    mc_index();
    cmklen = read_file("CURRENT_MARKET.txt", cmk, 65000);
    if (cmklen < 0) return 8;
    cn_refused_output = 0;
    cnewlen = 0;
    cviolen = 0;
    cn_events = 0;
    /* the scripts in an order where each comes after this turn's scripts it includes */
    s = 0;
    while (s < cn_n) {
        cdone[s] = 0;
        cn_calls(s);
        s++;
    }
    donemask = 0;
    left = cn_n;
    pass = 0;
    while (left > 0 && pass <= cn_n) {
        s = 0;
        while (s < cn_n) {
            if (cdone[s] == 0 && (cdep[s] & (~donemask)) == 0) {
                cn_submit(s);
                cdone[s] = 1;
                donemask = donemask | (1 << s);
                left--;
            }
            s++;
        }
        pass++;
    }
    s = 0;
    while (s < cn_n) {
        if (cdone[s] == 0) {
            cn_submit(s);
            cdone[s] = 1;
        }
        s++;
    }
    /* CShell 16: the objects kept this turn, after the scripts they run */
    cn_objects();
    /* the menus: the kept records, the prices and the owned list; this turn's copies bought go onto the events before
       the market's lines, so a CLOSE comes after them */
    cn_units();
    cn_market();
    if (cn_refused_output) return 8;
    /* this turn's lines, then every turn's */
    t_name("_EVENTS.txt");
    if (wfile(tfn, cnew, cnewlen) < 0) return 8;
    /* CShell 11 (HOSTING_DESIGN_1 ADDENDUM 11 R3): EVENTS.txt is never appended to - it is rebuilt whole from every
       turn's own TURN<n>_EVENTS.txt, in order: the same bytes the appends made, and a coin played again after a stop
       writes this turn's lines once, never twice */
    if (cn_rebuild() < 0) return 8;
    treclen = 0;
    t_name("_EVENTS.txt");
    rec_add(cnew, cnewlen);
    set_str(tfn, 0, "EVENTS.txt");
    if (hash_file(tfn, thex) < 0) return 8;
    rec_put();
    if (cn_ledger() < 0 || cn_register() < 0) return 8;
    o = cn_board();
    t_name("_SCOREBOARD.txt");
    if (wfile(tfn, dbuf, o) < 0) return 8;
    rec_add(dbuf, o);
    t_name("_COIN_VIOLATIONS.txt");
    if (wfile(tfn, cvio, cviolen) < 0) return 8;
    rec_add(cvio, cviolen);
    /* the central menu, the owned list and the prices, each written whole - once there is any menu, price or copy owned
       (a game with none keeps the coin receipt it always had) */
    if (mn_n > 0 || ipn > 0 || ow_n > 0) {
        set_str(tfn, 0, "CENTRAL_MENU.txt");
        if (mc_central() < 0) return 8;
        o = mc_owned();
        set_str(tfn, 0, "OWNED.txt");
        if (wfile(tfn, dbuf, o) < 0) return 8;
        rec_add(dbuf, o);
        o = mc_prices();
        set_str(tfn, 0, "ITEM_PRICES.txt");
        if (wfile(tfn, dbuf, o) < 0) return 8;
        rec_add(dbuf, o);
    }
    t_name("_COIN_RECEIPT.sha256");
    if (wfile(tfn, trec, treclen) < 0) return 8;
    /* chained after the world's line: sha256 of "<previous chain> <this receipt's sha256>" */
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
    o = put_str(ln, 0, "coin ");
    o = put5(ln, o, t_turn);
    o = put_str(ln, o, " receipt ");
    o = put_str(ln, o, thex);
    ln[o] = ' ';
    o++;
    o = put_str(ln, o, mhex);
    ln[o] = 10;
    o++;
    /* the gather's fingerprints are kept BEFORE the chain line (CShell 11): a stop between the two leaves the turn
       waiting for its coin, the coin runs again, and gt_commit finds nothing left to keep - the bundles never play twice */
    if (gt_commit() < 0) return 8;
    k = sys_open("TURN_CHAIN.txt", 1089, 420);
    if (k < 0) return 8;
    sys_write(k, ln, o);
    sys_close(k);
    return 0;
}

/* EVENTS.txt rebuilt whole from TURN00001_EVENTS.txt ... TURN<t_turn>_EVENTS.txt; every one must be there first */
char cn_enm[64];
long cn_ename(long n)
{
    long o;
    o = put_str(cn_enm, 0, "TURN");
    o = put5(cn_enm, o, n);
    set_str(cn_enm, o, "_EVENTS.txt");
    return 0;
}

long cn_write_all(long fd, char *data, long n)
{
    long done;
    long w;
    done = 0;
    while (done < n) {
        w = sys_write(fd, data + done, n - done);
        if (w <= 0) return -1;
        done += w;
    }
    return 0;
}

/* Replay each turn file through the counter, carry a partial line across reads,
   and copy the exact same bytes to the combined history. A partial final
   line means a truncated input: do not join it to the next turn. */
long cn_feed_turn(long fd, long out)
{
    long n;
    long i;
    long start;
    long tail;
    long len;
    len = 0;
    n = sys_read(fd, fbuf, 65536);
    while (n > 0) {
        if (cn_write_all(out, fbuf, n) < 0) return -1;
        start = 0;
        i = 0;
        while (i < n) {
            if (fbuf[i] == 10) {
                tail = i + 1 - start;
                if (tail > 262144 - len) return -1;
                if (len > 0) {
                    len = tc_add(coin_line, len, 262146, fbuf + start, tail);
                    if (cn_event_line(coin_line, len) < 0) return -1;
                    len = 0;
                } else {
                    if (cn_event_line(fbuf + start, tail) < 0) return -1;
                }
                start = i + 1;
            }
            i++;
        }
        tail = n - start;
        if (tail > 262144 - len) return -1;
        len = tc_add(coin_line, len, 262146, fbuf + start, tail);
        n = sys_read(fd, fbuf, 65536);
    }
    if (n < 0 || len != 0) return -1;
    return 0;
}

long cn_rebuild()
{
    long n;
    long fd;
    long out;
    long rc;
    n = 1;
    while (n <= t_turn) {
        cn_ename(n);
        fd = sys_open(cn_enm, 0, 0);
        if (fd < 0) return -1;
        sys_close(fd);
        n++;
    }
    out = sys_open("EVENTS.txt", 577, 420);
    if (out < 0) return -1;
    ac_dispatch(1, &cst, coin_line, 0);
    cst.log_keep_from = 2147483647;
    cn_lines = 0;
    ow_n = 0;
    n = 1;
    rc = 0;
    while (n <= t_turn && rc == 0) {
        if (n == t_turn) {
            cst.log_keep_from = cst.log_count;
            cn_entity_from = cst.entity_count;
        }
        cn_ename(n);
        fd = sys_open(cn_enm, 0, 0);
        if (fd < 0) rc = -1;
        else {
            rc = cn_feed_turn(fd, out);
            sys_close(fd);
        }
        n++;
    }
    if (sys_close(out) < 0) return -1;
    return rc;
}

/* ================= settle (CShell 11; HOSTING_DESIGN_1 ADDENDA 11-12, R1): the publish job's check =================
   settle <old> <new>: <old> is the state as kept (the repository), <new> the state the play job made - the job that ran
   the players' programs and holds no key. Nothing is kept unless: the new TURN_CHAIN.txt begins with the old one byte
   for byte; every line is a turn or coin line in order (turn n+1 after coin n; coin n right after turn n); every line's
   receipt, in the new state, hashes to the receipt its line names, and the chain adds up from "none"; what was added ends
   with a coin line and adds at most one turn; the last turn's receipts check - every file they name has its fingerprint.
   NOT checked, said plainly: the data files of EARLIER turns are not hashed again every tick (their receipts are) - the
   replay check, which anyone can run, covers them. -> SETTLE_REPORT.txt; 0 settled, 1 refused, 8 the report unwritable */
char sp[8400];
char sn[64];
char sr_hex[72];
char sr_prev[72];
char st_ln[200];
long st_rfd;
long st_lines;
long st_added;
long st_old;
long st_why;
long st_wline;

long sp_path(char *dir, char *name)
{
    long o;
    o = put_str(sp, 0, dir);
    sp[o] = '/';
    o++;
    o = set_str(sp, o, name);
    return o;
}

/* the verdict line, the report closed; why 0 = settled, else the reason's number (st_tab piece why-1); 0 settled, 1 refused */
long st_end(long why, long line)
{
    long o;
    st_why = why;
    st_wline = line;
    o = msg_put(dbuf, 0, sr_tab, 2);
    o = put_num(dbuf, o, st_old);
    o = msg_put(dbuf, o, sr_tab, 3);
    o = put_num(dbuf, o, st_lines);
    o = msg_put(dbuf, o, sr_tab, 4);
    o = put_num(dbuf, o, st_added);
    if (why == 0) {
        o = msg_put(dbuf, o, sr_tab, 5);
    } else {
        o = msg_put(dbuf, o, sr_tab, 6);
        o = msg_put(dbuf, o, st_tab, why - 1);
        if (line > 0) {
            o = msg_put(dbuf, o, sr_tab, 7);
            o = put_num(dbuf, o, line);
            o = msg_put(dbuf, o, sr_tab, 8);
        }
        o = msg_put(dbuf, o, sr_tab, 9);
    }
    sys_write(st_rfd, dbuf, o);
    sys_close(st_rfd);
    if (why == 0) return 0;
    return 1;
}

/* every file receipt sn names, in folder nd, has its fingerprint: 0 yes */
long st_receipt(char *nd)
{
    long e;
    long r;
    sp_path(nd, sn);
    r = mparse(sp);
    if (r != 0) return 1;
    e = 0;
    while (e < nent) {
        sp_path(nd, m_path(e));
        if (hash_file(sp, sr_hex) < 0) return 1;
        m_raw_to_hex(m_old_raw(e), m_htmp);
        if (same_bytes(sr_hex, m_htmp, 64) == 0) return 1;
        e++;
    }
    return 0;
}

long cmd_settle(char *od, char *nd)
{
    long a;
    long b;
    long i;
    long j;
    long k;
    long o;
    long fd;
    long num;
    long kind;
    long lastkind;
    long lastnum;
    long tcount;
    long nturn;
    o = msg_put(sn, 0, sr_tab, 13);
    sn[o] = 0;
    st_rfd = sys_open(sn, 577, 420);
    if (st_rfd < 0) return 8;
    o = msg_put(dbuf, 0, sr_tab, 0);
    o = put_str(dbuf, o, od);
    dbuf[o] = ' ';
    o++;
    o = put_str(dbuf, o, nd);
    o = msg_put(dbuf, o, sr_tab, 1);
    sys_write(st_rfd, dbuf, o);
    st_old = 0;
    st_lines = 0;
    st_added = 0;
    o = msg_put(sn, 0, sr_tab, 10);
    sn[o] = 0;
    sp_path(od, sn);
    a = read_file(sp, tout, 1000000);
    if (a < 0) {
        fd = sys_open(sp, 0, 0);
        if (fd >= 0) {
            sys_close(fd);
            return st_end(1,0);
        }
        a = 0;
    }
    sp_path(nd, sn);
    b = read_file(sp, cbuf, 1000000);
    if (b < 0) {
        fd = sys_open(sp, 0, 0);
        if (fd >= 0) {
            sys_close(fd);
            return st_end(2,0);
        }
        b = 0;
    }
    i = 0;
    while (i < a) {
        if (tout[i] == 10) st_old++;
        i++;
    }
    if (b < a) return st_end(3,0);
    if (a > 0 && same_bytes(tout, cbuf, a) == 0) return st_end(4,0);
    if (a > 0 && tout[a - 1] != 10) return st_end(5,0);
    set_str(sr_prev, 0, "none");
    lastkind = 'c';
    lastnum = 0;
    tcount = 0;
    nturn = 0;
    i = 0;
    while (i < b) {
        j = i;
        while (j < b && cbuf[j] != 10) j++;
        if (j >= b) return st_end(6,st_lines + 1);
        st_lines++;
        if (j - i != 148) return st_end(7,st_lines);
        if (same_bytes(cbuf + i, "turn ", 5) == 0 && same_bytes(cbuf + i, "coin ", 5) == 0) return st_end(7,st_lines);
        if (same_bytes(cbuf + i + 10, " receipt ", 9) == 0 || cbuf[i + 83] != ' ') return st_end(7,st_lines);
        num = 0;
        k = 5;
        while (k < 10) {
            if (cbuf[i + k] < '0' || cbuf[i + k] > '9') return st_end(7,st_lines);
            num = num * 10 + (cbuf[i + k] - '0');
            k++;
        }
        k = 0;
        while (k < 64) {
            if (is_hex(cbuf[i + 19 + k] & 255) == 0 || is_hex(cbuf[i + 84 + k] & 255) == 0) return st_end(7,st_lines);
            k++;
        }
        kind = cbuf[i];
        if (kind == 't') {
            if (lastkind != 'c' || num != tcount + 1) return st_end(8,st_lines);
            tcount = num;
        } else {
            if (lastkind != 't' || num != lastnum) return st_end(9,st_lines);
        }
        o = put_str(sn, 0, "TURN");
        o = put5(sn, o, num);
        if (kind == 't') o = msg_put(sn, o, sr_tab, 11);
        else o = msg_put(sn, o, sr_tab, 12);
        sn[o] = 0;
        sp_path(nd, sn);
        if (hash_file(sp, sr_hex) < 0) return st_end(10,st_lines);
        if (same_bytes(sr_hex, cbuf + i + 19, 64) == 0) return st_end(11,st_lines);
        o = put_str(st_ln, 0, sr_prev);
        st_ln[o] = ' ';
        o++;
        k = 0;
        while (k < 64) {
            st_ln[o] = cbuf[i + 19 + k];
            o++;
            k++;
        }
        sha_init();
        sha_feed(st_ln, o);
        sha_final(sr_hex);
        if (same_bytes(sr_hex, cbuf + i + 84, 64) == 0) return st_end(12,st_lines);
        k = 0;
        while (k < 64) {
            sr_prev[k] = cbuf[i + 84 + k];
            k++;
        }
        sr_prev[64] = 0;
        if (i >= a) {
            st_added++;
            if (kind == 't') nturn++;
        }
        lastkind = kind;
        lastnum = num;
        i = j + 1;
    }
    if (st_added > 0 && lastkind != 'c') return st_end(13,st_lines);
    if (nturn > 1) return st_end(14,st_lines);
    if (st_added > 0) {
        o = put_str(sn, 0, "TURN");
        o = put5(sn, o, lastnum);
        o = msg_put(sn, o, sr_tab, 11);
        sn[o] = 0;
        if (st_receipt(nd) != 0) return st_end(15, st_lines);
        o = put_str(sn, 0, "TURN");
        o = put5(sn, o, lastnum);
        o = msg_put(sn, o, sr_tab, 12);
        sn[o] = 0;
        if (st_receipt(nd) != 0) return st_end(16, st_lines);
    }
    return st_end(0, 0);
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
            if (pk_slen(src) > pk_dirlen && pk_eq(src + pk_dirlen, m_path(k))) e = k;
            k++;
        }
        if (e < 0) {
            pk_line("FRONT_NOT_IN_MANIFEST", src);
            sys_close(pk_rep);
            return 7;
        }
        pk_noff[pk_n] = pk_put(nm, "");
        pk_soff[pk_n] = pk_put(src, "");
        pk_hoff[pk_n] = e;
        pk_n++;
        nfront++;
    }
    /* every file the manifest names, but the old archives at its top */
    e = 0;
    while (e < nent) {
        if (pk_archive(m_path(e))) {
            pk_line("LEFT_OUT", m_path(e));
            pk_left++;
        } else {
            if (pk_n >= 8180) return 8;
            pk_noff[pk_n] = pk_put(pk_dir, m_path(e));
            if (pk_noff[pk_n] < 0) return 8;
            pk_soff[pk_n] = pk_noff[pk_n];
            pk_hoff[pk_n] = e;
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
            m_raw_to_hex(m_old_raw(pk_hoff[e]), m_htmp);
            if (pk_same64(pk_hexs + 64 * e, m_htmp) == 0) {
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

/* ================= gather (kct/team/HOSTING_DESIGN_1.txt ADDENDUM 5, build item 2 - PROPOSED for Captain Astra) =================
   The referee's turn zip, made by our own program with no hand. The six fixed bundles players/<name>.zip (gemini opus kimi
   sol astra tyler; players is the folder kct_referee.sh links in), each fingerprinted with our SHA-256 and compared with
   BUNDLES_TAKEN.txt. A changed bundle is checked - at most 160,000 bytes, a zip whose every member our own reader opens with
   its CRC-32 right - and TAKEN, or REFUSED with its reason. The taken go, in that fixed order, stored, as <name>.zip into
   GATHERED.zip. Nothing changed: nothing written, no turn (the Architect, log 903: "every 5 minutes if no one's gone skip
   it"). The new fingerprints wait in GATHER_PENDING.txt until the turn's coin has run (gt_commit).
   CShell 13 (the Architect, log 937: "is there a way we can have it ignore the numbers ?" - his phone names each new
   download gemini 2.zip, gemini 3.zip ...; PROPOSED for Captain Astra): our compiler gives no way to list a folder, so
   for each player the gather OPENS every spelling a phone makes, N from 999 down to 1 - "<b> N.zip", "<b> (N).zip",
   "<b>(N).zip", "<b>N.zip", "<b>-N.zip", "<b>_N.zip" - then "<b>.zip", <b> the player's name in lower case, then with a
   capital first letter. BUNDLES_TAKEN.txt is now every bundle fingerprint ever taken, refused or passed over; the first
   copy in that order whose fingerprint is not on it is the player's bundle; any other new copy is PASSED OVER - recorded,
   never played. Old copies left in the folder are ignored. GATHERED.zip still stores the bundle as <name>.zip, so the
   turn - and the chain - do not depend on what the file was called. */
char gt_zip[1048576];
long gt_len;
char gt_cd[8192];
long gt_cdl;
long gt_cnt;
char gt_hx[576];
long gt_st[8];
long gt_size[8];
char gt_nm[64];
char gt_cn[512];
char gt_fx[72];
char gt_pnm[16384];
char gt_phx[18432];
long gt_ppl[256];
long gt_pn;
long gt_ntaken;
long gt_nref;
long gt_nunch;
long gt_nnone;

/* gt_nm = players/<b><suffix>.zip for player p: num 0 the plain name, else spelling s 0-5 with the number; cap 1 puts a
   capital first letter */
long gt_name(long p, long num, long s, long cap)
{
    long o;
    long k;
    o = put_str(gt_nm, 0, "players/");
    k = o;
    o = put_str(gt_nm, o, plo + p * 8);
    if (cap == 1) gt_nm[k] = gt_nm[k] - 32;
    /* CShell 14 (log 941: "KIMI_2.zip"): cap 2 puts the whole name in capitals */
    while (cap == 2 && k < o) {
        gt_nm[k] = gt_nm[k] - 32;
        k++;
    }
    if (num > 0) {
        if (s <= 1) {
            gt_nm[o] = 32;
            o++;
        }
        if (s == 1 || s == 2) {
            gt_nm[o] = 40;
            o++;
        }
        if (s == 4) {
            gt_nm[o] = 45;
            o++;
        }
        if (s == 5) {
            gt_nm[o] = 95;
            o++;
        }
        o = put_num(gt_nm, o, num);
        if (s == 1 || s == 2) {
            gt_nm[o] = 41;
            o++;
        }
    }
    o = put_str(gt_nm, o, ".zip");
    gt_nm[o] = 0;
    return o;
}

/* the fingerprint of the file gt_nm into gt_fx (64 hex); its length, or -1 when it does not open or read */
long gt_fp()
{
    long fd;
    long n;
    long r;
    fd = sys_open(gt_nm, 0, 0);
    if (fd < 0) return -1;
    sha_init();
    n = 0;
    r = sys_read(fd, zout, 65536);
    while (r > 0) {
        sha_feed(zout, r);
        n = n + r;
        r = sys_read(fd, zout, 65536);
    }
    sys_close(fd);
    if (r < 0) return -1;
    sha_final(gt_fx);
    gt_fx[64] = 0;
    return n;
}

/* 1 when the line "<name of p> <hx>" is on the list gt_seen[0..gt_sl) */
long gt_seenp(long p, char *hx)
{
    long i;
    long j;
    long n;
    n = pl_len(p);
    i = 0;
    while (i < gt_sl) {
        j = i;
        while (j < gt_sl && gt_seen[j] != 10) j++;
        if (j - i == n + 65 && same_bytes(gt_seen + i, plo + p * 8, n) && gt_seen[i + n] == 32 &&
            same_bytes(gt_seen + i + n + 1, hx, 64)) return 1;
        i = j + 1;
    }
    return 0;
}

/* copy n bytes */
long gt_cp(char *dst, char *src, long n)
{
    long k;
    k = 0;
    while (k < n) {
        dst[k] = src[k];
        k++;
    }
    return n;
}

/* player p's bundle this tick: every spelling opened in order; gt_hx and gt_cn (p * 72, p * 64) the copy chosen.
   1 a new copy chosen; 0 copies, none new (gt_hx the first one found); -1 no copy at all; -2 over 256 new copies */
long gt_pick(long p)
{
    long num;
    long s;
    long cap;
    long found;
    long chosen;
    long k;
    long dup;
    found = 0;
    chosen = 0;
    num = 999;
    while (num >= 0) {
        s = 0;
        while (s < 6) {
            cap = 0;
            while (cap < 3) {
                k = gt_name(p, num, s, cap);
                if (gt_fp() >= 0) {
                    if (found == 0) {
                        gt_cp(gt_hx + p * 72, gt_fx, 65);
                        gt_cp(gt_cn + p * 64, gt_nm, k + 1);
                    }
                    found = 1;
                    if (gt_seenp(p, gt_fx) == 0) {
                        if (chosen == 0) {
                            chosen = 1;
                            gt_cp(gt_hx + p * 72, gt_fx, 65);
                            gt_cp(gt_cn + p * 64, gt_nm, k + 1);
                        } else if (same_bytes(gt_fx, gt_hx + p * 72, 64) == 0) {
                            dup = 0;
                            k = 0;
                            while (k < gt_pn) {
                                if (gt_ppl[k] == p && same_bytes(gt_phx + k * 72, gt_fx, 64)) dup = 1;
                                k++;
                            }
                            if (dup == 0) {
                                if (gt_pn == 256) return -2;
                                gt_ppl[gt_pn] = p;
                                gt_cp(gt_phx + gt_pn * 72, gt_fx, 65);
                                gt_cp(gt_pnm + gt_pn * 64, gt_nm, 64);
                                gt_pn++;
                            }
                        }
                    }
                }
                cap++;
            }
            s++;
            if (num == 0) s = 6;
        }
        num--;
    }
    if (chosen) return 1;
    if (found) return 0;
    return -1;
}

/* the bundle file gt_nm of player p: as much as fits into zin (1,000,000 bytes), all of it fingerprinted into
   gt_hx; its whole length, or -1 when there is none */
long gt_read(long p)
{
    long fd;
    long n;
    long r;
    fd = sys_open(gt_nm, 0, 0);
    if (fd < 0) return -1;
    sha_init();
    n = 0;
    r = 1;
    while (r > 0) {
        if (n < 1000000) {
            r = sys_read(fd, zin + n, 1000000 - n);
            if (r > 0) sha_feed(zin + n, r);
        } else {
            r = sys_read(fd, zout, 65536);
            if (r > 0) sha_feed(zout, r);
        }
        if (r > 0) n = n + r;
    }
    sys_close(fd);
    if (r < 0) return -1;
    sha_final(gt_hx + p * 72);
    gt_hx[p * 72 + 64] = 0;
    return n;
}

/* 1 when z[0..zl) is a zip that begins with a member, and whose every member our own reader opens with its CRC-32 right */
long gt_zipok(char *z, long zl)
{
    long e;
    long count;
    long cd;
    long i;
    if (zl < 30 || rd32(z, 0) != 0x04034b50) return 0;
    e = zeocd(z, zl);
    if (e < 0) return 0;
    count = rd16(z, e + 10);
    cd = rd32(z, e + 16);
    i = 0;
    while (i < count) {
        if (cd + 46 > zl || rd32(z, cd) != 0x02014b50) return 0;
        if (zmember(z, zl, cd, zout, 1000000) < 0) return 0;
        cd = cd + 46 + rd16(z, cd + 28) + rd16(z, cd + 30) + rd16(z, cd + 32);
        i++;
    }
    return 1;
}

/* the bundle in zin[0..n) of player p, stored into GATHERED.zip as <name>.zip - the fields our pack writes, the same date */
long gt_add(long p, long n)
{
    long crc;
    long nl;
    long off;
    long k;
    nl = pl_len(p) + 4;
    crc = crc32(zin, n);
    off = gt_len;
    gt_len = pk_le(gt_zip, gt_len, 0x04034b50, 4);
    gt_len = pk_le(gt_zip, gt_len, 20, 2);
    gt_len = pk_le(gt_zip, gt_len, 0, 2);
    gt_len = pk_le(gt_zip, gt_len, 0, 2);
    gt_len = pk_le(gt_zip, gt_len, 0, 2);
    gt_len = pk_le(gt_zip, gt_len, 23931, 2);
    gt_len = pk_le(gt_zip, gt_len, crc, 4);
    gt_len = pk_le(gt_zip, gt_len, n, 4);
    gt_len = pk_le(gt_zip, gt_len, n, 4);
    gt_len = pk_le(gt_zip, gt_len, nl, 2);
    gt_len = pk_le(gt_zip, gt_len, 0, 2);
    gt_len = put_str(gt_zip, gt_len, plo + p * 8);
    gt_len = put_str(gt_zip, gt_len, ".zip");
    k = 0;
    while (k < n) {
        gt_zip[gt_len + k] = zin[k];
        k++;
    }
    gt_len = gt_len + n;
    gt_cdl = pk_le(gt_cd, gt_cdl, 0x02014b50, 4);
    gt_cdl = pk_le(gt_cd, gt_cdl, 798, 2);
    gt_cdl = pk_le(gt_cd, gt_cdl, 20, 2);
    gt_cdl = pk_le(gt_cd, gt_cdl, 0, 2);
    gt_cdl = pk_le(gt_cd, gt_cdl, 0, 2);
    gt_cdl = pk_le(gt_cd, gt_cdl, 0, 2);
    gt_cdl = pk_le(gt_cd, gt_cdl, 23931, 2);
    gt_cdl = pk_le(gt_cd, gt_cdl, crc, 4);
    gt_cdl = pk_le(gt_cd, gt_cdl, n, 4);
    gt_cdl = pk_le(gt_cd, gt_cdl, n, 4);
    gt_cdl = pk_le(gt_cd, gt_cdl, nl, 2);
    gt_cdl = pk_le(gt_cd, gt_cdl, 0, 2);
    gt_cdl = pk_le(gt_cd, gt_cdl, 0, 2);
    gt_cdl = pk_le(gt_cd, gt_cdl, 0, 2);
    gt_cdl = pk_le(gt_cd, gt_cdl, 0, 2);
    gt_cdl = pk_le(gt_cd, gt_cdl, 0x81a40000, 4);
    gt_cdl = pk_le(gt_cd, gt_cdl, off, 4);
    gt_cdl = put_str(gt_cd, gt_cdl, plo + p * 8);
    gt_cdl = put_str(gt_cd, gt_cdl, ".zip");
    gt_cnt++;
    return 0;
}

/* dbuf[o..): the first 16 hex digits of player p's fingerprint (hx = gt_hx or gt_old) */
long gt_h16(long o, char *hx, long p)
{
    o = tc_add(dbuf, o, 1048576, hx + p * 72, 16);
    return put_str(dbuf, o, "...");
}

/* gather: 0 GATHERED.zip written (play the turn); 1 no turn; 8 a file could not be written; 9 the last turn's coin has not run */
long cmd_gather()
{
    long r;
    long i;
    long p;
    long n;
    long k;
    long o;
    t_init();
    /* one turn at a time: a turn whose coin has not run stops the next one. CShell 11: the answer is 4 - finish that turn
       (kct_turn.sh finish <state>: its build, probes, runs and coin, each writing whole files) - nothing is gathered */
    r = read_file("TURN_CHAIN.txt", tout, 1000000);
    if (r > 0) {
        i = r - 1;
        while (i > 0 && tout[i - 1] != 10) i--;
        if (tout[i] == 't') return 4;
    }
    /* every bundle fingerprint seen before: lines "<name> <64 hex>" (CShell 12's one line a player reads the same way);
       a list that exists but cannot be read whole stops the gather - it is never taken as empty */
    k = 0;
    while (k < 8) {
        gt_hx[k * 72] = 0;
        gt_st[k] = 0;
        gt_size[k] = 0;
        k++;
    }
    gt_sl = read_file("BUNDLES_TAKEN.txt", gt_seen, 1000000);
    if (gt_sl < 0) {
        r = sys_open("BUNDLES_TAKEN.txt", 0, 0);
        if (r >= 0) {
            sys_close(r);
            return 10;
        }
        gt_sl = 0;
    }
    if (gt_sl > 980000) return 10;
    /* each bundle: none, unchanged, taken or refused */
    gt_len = 0;
    gt_cdl = 0;
    gt_cnt = 0;
    gt_pn = 0;
    gt_ntaken = 0;
    gt_nref = 0;
    gt_nunch = 0;
    gt_nnone = 0;
    p = 0;
    while (p < 6) {
        k = gt_pick(p);
        if (k == -2) return 10;
        n = -1;
        if (k == 1) {
            gt_cp(gt_nm, gt_cn + p * 64, 64);
            n = gt_read(p);
        }
        gt_size[p] = n;
        if (k == -1 || (k == 1 && n < 0)) {
            gt_st[p] = 0;
            gt_nnone++;
        } else if (k == 0) {
            gt_st[p] = 1;
            gt_nunch++;
        } else if (n > 160000) {
            gt_st[p] = 3;
            gt_nref++;
        } else if (gt_zipok(zin, n) == 0) {
            gt_st[p] = 4;
            gt_nref++;
        } else {
            gt_st[p] = 2;
            gt_add(p, n);
            gt_ntaken++;
        }
        p++;
    }
    if (gt_ntaken == 0 && gt_nref == 0) return 1;
    /* the report, one line a player */
    o = put_str(dbuf, 0, "# GATHER - the referee's turn zip, written whole by kct_cshell gather (kct/team/HOSTING_DESIGN_1.txt ADDENDUM 5, PROPOSED)\n");
    p = 0;
    while (p < 6) {
        o = put_str(dbuf, o, plo + p * 8);
        o = put_str(dbuf, o, ".zip ");
        if (gt_st[p] == 0) o = put_str(dbuf, o, "no bundle - the last one stands");
        if (gt_st[p] == 1) {
            o = put_str(dbuf, o, "unchanged since it last played, ");
            o = gt_h16(o, gt_hx, p);
        }
        if (gt_st[p] == 2) {
            o = put_str(dbuf, o, "TAKEN for this turn, ");
            o = put_num(dbuf, o, gt_size[p]);
            o = put_str(dbuf, o, " bytes, ");
            o = gt_h16(o, gt_hx, p);
        }
        if (gt_st[p] >= 3) {
            if (gt_st[p] == 3) o = put_str(dbuf, o, "REFUSED: over 160,000 bytes (");
            else o = put_str(dbuf, o, "REFUSED: not a sound zip - our reader could not open every member with its CRC-32 right (");
            o = put_num(dbuf, o, gt_size[p]);
            o = put_str(dbuf, o, " bytes, ");
            o = gt_h16(o, gt_hx, p);
            o = put_str(dbuf, o, "); not checked again until it changes");
        }
        if (gt_st[p] >= 2) {
            gt_name(p, 0, 0, 0);
            if (str_eq(gt_nm, gt_cn + p * 64) == 0) {
                o = put_str(dbuf, o, " - handed in as ");
                o = put_str(dbuf, o, gt_cn + p * 64 + 8);
            }
        }
        dbuf[o] = 10;
        o++;
        p++;
    }
    k = 0;
    while (k < gt_pn) {
        o = put_str(dbuf, o, gt_pnm + k * 64 + 8);
        o = put_str(dbuf, o, " PASSED OVER - a newer copy of the same player's bundle was taken; recorded, never played, ");
        o = tc_add(dbuf, o, 1048576, gt_phx + k * 72, 16);
        o = put_str(dbuf, o, "...\n");
        k++;
    }
    if (gt_ntaken > 0) {
        o = put_str(dbuf, o, "TURN: GATHERED.zip holds the ");
        o = put_num(dbuf, o, gt_ntaken);
        o = put_str(dbuf, o, " bundle(s) taken\n");
    } else {
        o = put_str(dbuf, o, "NO TURN: no bundle was taken\n");
    }
    if (wfile("GATHER_REPORT.txt", dbuf, o) < 0) return 8;
    /* the list after this gather: every line it had, then this gather's taken, refused and passed-over fingerprints */
    o = gt_cp(dbuf, gt_seen, gt_sl);
    if (o > 0 && dbuf[o - 1] != 10) {
        dbuf[o] = 10;
        o++;
    }
    p = 0;
    while (p < 6) {
        if (gt_st[p] >= 2) {
            o = put_str(dbuf, o, plo + p * 8);
            dbuf[o] = 32;
            o++;
            o = tc_add(dbuf, o, 1048576, gt_hx + p * 72, 64);
            dbuf[o] = 10;
            o++;
        }
        p++;
    }
    k = 0;
    while (k < gt_pn) {
        o = put_str(dbuf, o, plo + gt_ppl[k] * 8);
        dbuf[o] = 32;
        o++;
        o = tc_add(dbuf, o, 1048576, gt_phx + k * 72, 64);
        dbuf[o] = 10;
        o++;
        k++;
    }
    if (o >= 1000000) return 10;
    if (gt_ntaken == 0) {
        if (wfile("BUNDLES_TAKEN.txt", dbuf, o) < 0) return 8;
        return 1;
    }
    if (wfile("GATHER_PENDING.txt", dbuf, o) < 0) return 8;
    /* the zip: the members, the central directory, the end record */
    k = gt_len;
    i = 0;
    while (i < gt_cdl) {
        gt_zip[gt_len] = gt_cd[i];
        gt_len++;
        i++;
    }
    gt_len = pk_le(gt_zip, gt_len, 0x06054b50, 4);
    gt_len = pk_le(gt_zip, gt_len, 0, 2);
    gt_len = pk_le(gt_zip, gt_len, 0, 2);
    gt_len = pk_le(gt_zip, gt_len, gt_cnt, 2);
    gt_len = pk_le(gt_zip, gt_len, gt_cnt, 2);
    gt_len = pk_le(gt_zip, gt_len, gt_cdl, 4);
    gt_len = pk_le(gt_zip, gt_len, k, 4);
    gt_len = pk_le(gt_zip, gt_len, 0, 2);
    if (wfile("GATHERED.zip", gt_zip, gt_len) < 0) return 8;
    return 0;
}

/* ================= replay (kct/team/HOSTING_DESIGN_1.txt ADDENDUM 7, build item 3 - PROPOSED for Captain Astra) =================
   Anyone replays a whole game from its first turn in a NEW folder and compares the chain, so nobody has to trust the
   referee. Both commands run in the new folder, where kct_replay.sh links the game's state folder in as original.
   replay    writes REPLAY.sh - the one turn command on every kept zip original/TURN<n>_ZIP.zip, in order (only commands)
   replayed  compares this folder's TURN_CHAIN.txt with the game's, line by line, receipt and chain apart -> REPLAY_REPORT.txt */
long rp_turns;
long rp_missing;
long rp_lines;
long rp_diff;
long rp_first;

/* replay: 0 REPLAY.sh written; 6 no game; 7 a turn's zip was not kept (rp_missing); 8 cannot write; 9 the last turn has no coin */
long cmd_replay()
{
    long r;
    long i;
    long k;
    long o;
    long fd;
    rp_turns = 0;
    rp_missing = 0;
    r = read_file("original/TURN_CHAIN.txt", tout, 1000000);
    if (r <= 0) return 6;
    i = 0;
    while (i < r) {
        if ((i == 0 || tout[i - 1] == 10) && tout[i] == 't') rp_turns++;
        i++;
    }
    i = r - 1;
    while (i > 0 && tout[i - 1] != 10) i--;
    if (tout[i] != 'c') return 9;
    k = 1;
    while (k <= rp_turns) {
        tz_name("original/", k);
        fd = sys_open(tzn, 0, 0);
        if (fd < 0) {
            rp_missing = k;
            return 7;
        }
        sys_close(fd);
        k++;
    }
    o = put_str(dbuf, 0, "# REPLAY.sh - written by kct_cshell replay (kct/team/HOSTING_DESIGN_1.txt ADDENDUM 7): every kept turn zip of the game, played in order in this new folder with the one turn command; nothing here decides anything\n");
    k = 1;
    while (k <= rp_turns) {
        o = put_str(dbuf, o, "sh \"$L\" \"");
        tz_name("$R/original/", k);
        o = put_str(dbuf, o, tzn);
        o = put_str(dbuf, o, "\" \"$R\" || exit 4\n");
        k++;
    }
    if (wfile("REPLAY.sh", dbuf, o) < 0) return 8;
    return 0;
}

/* in a chain line b[i..j) "<turn|coin> <number> receipt <64 hex> <64 hex>": the length of its first two words
   ("turn 00001"); -1 when it has no second space */
long rp_w2(char *b, long i, long j)
{
    long k;
    long n;
    k = i;
    n = 0;
    while (k < j && n < 2) {
        if (b[k] == ' ') n++;
        k++;
    }
    if (n < 2) return -1;
    return k - 1 - i;
}

/* where its receipt starts, counted from i (just after the third space); -1 when the line cannot hold 64 there.
   Read by words, not by a fixed place, so a number of any width compares (ADDENDUM 9: three digits became five). */
long rp_rc(char *b, long i, long j)
{
    long k;
    long n;
    k = i;
    n = 0;
    while (k < j && n < 3) {
        if (b[k] == ' ') n++;
        k++;
    }
    if (n < 3 || j - k < 64) return -1;
    return k - i;
}

/* replayed: 0 the replay's chain is the game's, byte for byte; 1 it differs; 6 a chain is missing; 8 cannot write. */
long cmd_replayed()
{
    long a;
    long b;
    long ia;
    long ib;
    long ja;
    long jb;
    long o;
    long bad;
    long wa;
    long wb;
    long ra;
    long rb;
    a = read_file("TURN_CHAIN.txt", tout, 1000000);
    b = read_file("original/TURN_CHAIN.txt", cbuf, 1000000);
    if (a < 0 || b < 0) return 6;
    o = put_str(dbuf, 0, "# REPLAY - written whole by kct_cshell replayed (kct/team/HOSTING_DESIGN_1.txt ADDENDUM 7): the game's TURN_CHAIN.txt against this replay's, line by line\n");
    rp_lines = 0;
    rp_diff = 0;
    rp_first = 0;
    ia = 0;
    ib = 0;
    while (ia < a || ib < b) {
        rp_lines++;
        ja = ia;
        while (ja < a && tout[ja] != 10) ja++;
        jb = ib;
        while (jb < b && cbuf[jb] != 10) jb++;
        wa = -1;
        ra = -1;
        if (ia < a) {
            wa = rp_w2(tout, ia, ja);
            ra = rp_rc(tout, ia, ja);
        }
        wb = -1;
        rb = -1;
        if (ib < b) {
            wb = rp_w2(cbuf, ib, jb);
            rb = rp_rc(cbuf, ib, jb);
        }
        if (wb > 0) o = tc_add(dbuf, o, 1048576, cbuf + ib, wb);
        else if (wa > 0) o = tc_add(dbuf, o, 1048576, tout + ia, wa);
        else o = put_str(dbuf, o, "line");
        bad = 1;
        if (ia >= a) o = put_str(dbuf, o, ": in the game, not in the replay");
        else if (ib >= b) o = put_str(dbuf, o, ": in the replay, not in the game");
        else if (ja - ia == jb - ib && same_bytes(tout + ia, cbuf + ib, ja - ia)) {
            o = put_str(dbuf, o, ": SAME");
            bad = 0;
        } else if (ra >= 0 && rb >= 0 && same_bytes(tout + ia + ra, cbuf + ib + rb, 64)) {
            o = put_str(dbuf, o, ": its receipt the same, its chain DIFFERS (an earlier line differs)");
        } else {
            o = put_str(dbuf, o, ": its receipt DIFFERS - what this step wrote is not what the game wrote");
        }
        if (bad) {
            rp_diff++;
            if (rp_first == 0) rp_first = rp_lines;
        }
        dbuf[o] = 10;
        o++;
        ia = ja + 1;
        ib = jb + 1;
    }
    if (rp_diff == 0) {
        o = put_str(dbuf, o, "VERDICT: SAME - ");
        o = put_num(dbuf, o, rp_lines);
        o = put_str(dbuf, o, " lines; the replay is the game, byte for byte\n");
    } else {
        o = put_str(dbuf, o, "VERDICT: DIFFERS - ");
        o = put_num(dbuf, o, rp_diff);
        o = put_str(dbuf, o, " of ");
        o = put_num(dbuf, o, rp_lines);
        o = put_str(dbuf, o, " lines; the first at line ");
        o = put_num(dbuf, o, rp_first);
        dbuf[o] = 10;
        o++;
    }
    if (wfile("REPLAY_REPORT.txt", dbuf, o) < 0) return 8;
    if (rp_diff == 0) return 0;
    return 1;
}

/* find <word> (MENU_WIRING_DESIGN_1 ADDENDUM 3): every record line of CENTRAL_MENU.txt holding the word exactly as written
   (capitals count) -> FIND_REPORT.txt, written whole, with the count - the menu as a tool call. 0 written; 6 no central
   menu here; 8 cannot write. fd_n lines found, fd_shown of them listed (the report holds 1,048,576 bytes) */
long fd_n;
long fd_shown;
long fd_o;

/* one line dbuf[i..j) of the central menu: counted and listed when it is a record line holding w */
long fd_line(char *w, long i, long j)
{
    if (j > i && dbuf[i] != '#' && mp_find(dbuf, i, j, w) >= 0) {
        fd_n++;
        if (fd_o + (j - i) + 300 < 1048576) {
            fd_o = tc_add(cbuf, fd_o, 1048576, dbuf + i, j - i);
            cbuf[fd_o] = 10;
            fd_o++;
            fd_shown++;
        }
    }
    return 0;
}

long cmd_find(char *w)
{
    long fd;
    long r;
    long have;
    long done;
    long i;
    long j;
    long k;
    long o;
    fd_n = 0;
    fd_shown = 0;
    fd = sys_open("CENTRAL_MENU.txt", 0, 0);
    if (fd < 0) return 6;
    fd_o = put_str(cbuf, 0, "# FIND - written whole by kct_cshell find (kct/team/MENU_WIRING_DESIGN_1.txt ADDENDUM 3): the record lines of CENTRAL_MENU.txt holding: ");
    fd_o = put_str(cbuf, fd_o, w);
    cbuf[fd_o] = 10;
    fd_o++;
    /* the file a piece at a time: every whole line of the piece, the part line carried to the front for the next */
    have = 0;
    done = 0;
    while (done == 0) {
        if (have >= 1048000) {
            sys_close(fd);
            return 6;
        }
        r = sys_read(fd, dbuf + have, 1048000 - have);
        if (r < 0) {
            sys_close(fd);
            return 6;
        }
        if (r == 0) done = 1;
        have += r;
        i = 0;
        j = 0;
        while (j < have) {
            if (dbuf[j] == 10) {
                fd_line(w, i, j);
                i = j + 1;
            }
            j++;
        }
        if (done && i < have) {
            fd_line(w, i, have);
            i = have;
        }
        k = 0;
        while (i + k < have) {
            dbuf[k] = dbuf[i + k];
            k++;
        }
        have = k;
    }
    sys_close(fd);
    o = fd_o;
    o = put_str(cbuf, o, "# ");
    o = put_num(cbuf, o, fd_n);
    o = put_str(cbuf, o, " lines hold it");
    if (fd_shown < fd_n) {
        o = put_str(cbuf, o, "; the first ");
        o = put_num(cbuf, o, fd_shown);
        o = put_str(cbuf, o, " are listed (this report holds 1,048,576 bytes) - ask for a longer word");
    }
    cbuf[o] = 10;
    o++;
    if (wfile("FIND_REPORT.txt", cbuf, o) < 0) return 8;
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
        say("OK: commands: help | zip <file> | check <manifest> | copy <manifest> <from> <to> | rulings <log> | passed <rows> | folders <manifest> <from> <to> | ours <manifest> | tally <results> | turn <zip> | probes | coin | pack <manifest> <front> <out> | gather | replay | replayed | find <word> | codes <manifest> | atoms <raw> | settle <old> <new>");
        return 0;
    }
    if (str_eq(av, "replay")) {
        if (ac != 1) {
            say("ERR: replay takes no arguments - run it in a new folder that links the game in as original (kct_replay.sh does)");
            return 2;
        }
        rc = cmd_replay();
        if (rc == 0) {
            o = put_str(ln, 0, "OK: replay turns ");
            o = put_num(ln, o, rp_turns);
            o = put_str(ln, o, " -> REPLAY.sh");
            ln[o] = 0;
            say(ln);
            return 0;
        }
        if (rc == 6) say("ERR: replay: original/TURN_CHAIN.txt not found - no game to replay");
        if (rc == 9) say("ERR: replay: the game's last turn has no coin yet - replay finished turns only");
        if (rc == 8) say("ERR: replay: REPLAY.sh could not be written");
        if (rc == 7) {
            o = put_str(ln, 0, "ERR: replay: turn ");
            o = put_num(ln, o, rp_missing);
            o = put_str(ln, o, " of the game has no kept zip - this game cannot be replayed from its first turn");
            ln[o] = 0;
            say(ln);
        }
        return 2;
    }
    if (str_eq(av, "replayed")) {
        if (ac != 1) {
            say("ERR: replayed takes no arguments");
            return 2;
        }
        rc = cmd_replayed();
        if (rc == 6) {
            say("ERR: replayed: TURN_CHAIN.txt or original/TURN_CHAIN.txt not found");
            return 2;
        }
        if (rc == 8) {
            say("ERR: replayed: REPLAY_REPORT.txt could not be written");
            return 2;
        }
        o = put_str(ln, 0, "OK: replayed lines ");
        o = put_num(ln, o, rp_lines);
        o = put_str(ln, o, " differ ");
        o = put_num(ln, o, rp_diff);
        if (rc == 0) o = put_str(ln, o, " -> REPLAY_REPORT.txt: SAME, the replay is the game");
        else {
            o = put_str(ln, o, " -> REPLAY_REPORT.txt: DIFFERS from line ");
            o = put_num(ln, o, rp_first);
        }
        ln[o] = 0;
        say(ln);
        return rc;
    }
    if (str_eq(av, "codes")) {
        if (ac != 2) {
            msg_say(ds_tab, 0);
            return 2;
        }
        rc = cmd_codes(av + 32);
        if (rc != 0) {
            msg_say(ds_tab, 1);
            return 2;
        }
        o = msg_put(ln, 0, ds_tab, 2);
        o = put_str(ln, o, av + 32);
        o = msg_put(ln, o, ds_tab, 3);
        o = put_num(ln, o, cd_n);
        o = msg_put(ln, o, ds_tab, 4);
        ln[o] = 0;
        say(ln);
        return 0;
    }
    if (str_eq(av, "atoms")) {
        if (ac != 2) {
            msg_say(ds_tab, 5);
            return 2;
        }
        rc = cmd_atoms(av + 32);
        if (rc != 0) {
            msg_say(ds_tab, 6);
            return 2;
        }
        o = msg_put(ln, 0, ds_tab, 7);
        o = put_str(ln, o, av + 32);
        o = msg_put(ln, o, ds_tab, 3);
        o = put_num(ln, o, at_files);
        o = msg_put(ln, o, ds_tab, 8);
        o = put_num(ln, o, at_atoms);
        o = msg_put(ln, o, ds_tab, 9);
        o = put_num(ln, o, at_mols);
        o = msg_put(ln, o, ds_tab, 10);
        o = put_num(ln, o, at_refs);
        o = msg_put(ln, o, ds_tab, 11);
        ln[o] = 0;
        say(ln);
        return 0;
    }
    if (str_eq(av, "settle")) {
        if (ac != 3) {
            msg_say(ds_tab, 12);
            return 2;
        }
        rc = cmd_settle(av + 32, av + 64);
        if (rc == 8) {
            msg_say(ds_tab, 13);
            return 2;
        }
        if (rc != 0) {
            o = msg_put(ln, 0, ds_tab, 14);
            o = msg_put(ln, o, st_tab, st_why - 1);
            if (st_wline > 0) {
                o = msg_put(ln, o, ds_tab, 15);
                o = put_num(ln, o, st_wline);
                o = msg_put(ln, o, ds_tab, 16);
            }
            o = msg_put(ln, o, ds_tab, 17);
            ln[o] = 0;
            say(ln);
            return 2;
        }
        o = msg_put(ln, 0, ds_tab, 18);
        o = put_str(ln, o, av + 32);
        o = msg_put(ln, o, ds_tab, 19);
        o = put_str(ln, o, av + 64);
        o = msg_put(ln, o, ds_tab, 20);
        o = put_num(ln, o, st_old);
        o = msg_put(ln, o, ds_tab, 21);
        o = put_num(ln, o, st_lines);
        o = msg_put(ln, o, ds_tab, 22);
        o = put_num(ln, o, st_added);
        o = msg_put(ln, o, ds_tab, 23);
        ln[o] = 0;
        say(ln);
        return 0;
    }
    if (str_eq(av, "find")) {
        if (ac != 2) {
            say("ERR: usage: find <word> - run it in a state folder; it reads CENTRAL_MENU.txt");
            return 2;
        }
        rc = cmd_find(av + 32);
        if (rc == 6) {
            say("ERR: find: no CENTRAL_MENU.txt here (or too big to read) - run it in a state folder after a coin");
            return 2;
        }
        if (rc == 8) {
            say("ERR: find: FIND_REPORT.txt could not be written");
            return 2;
        }
        o = put_str(ln, 0, "OK: find ");
        o = put_str(ln, o, av + 32);
        o = put_str(ln, o, " lines ");
        o = put_num(ln, o, fd_n);
        o = put_str(ln, o, " listed ");
        o = put_num(ln, o, fd_shown);
        o = put_str(ln, o, " -> FIND_REPORT.txt");
        ln[o] = 0;
        say(ln);
        return 0;
    }
    if (str_eq(av, "gather")) {
        if (ac != 1) {
            say("ERR: gather takes no arguments - the bundles are players/<name>.zip (kct_referee.sh links the folder in)");
            return 2;
        }
        rc = cmd_gather();
        if (rc == 4) {
            say("OK: gather: the last turn's coin has not run - finish it first (kct_turn.sh finish <state>); nothing gathered");
            return 4;
        }
        if (rc == 8) {
            say("ERR: gather: a file could not be written");
            return 2;
        }
        if (rc == 10) {
            say("ERR: gather: BUNDLES_TAKEN.txt is full or unreadable, or over 256 new copies of bundles at once - nothing gathered");
            return 2;
        }
        o = put_str(ln, 0, "OK: gather taken ");
        o = put_num(ln, o, gt_ntaken);
        o = put_str(ln, o, " refused ");
        o = put_num(ln, o, gt_nref);
        o = put_str(ln, o, " unchanged ");
        o = put_num(ln, o, gt_nunch);
        o = put_str(ln, o, " none ");
        o = put_num(ln, o, gt_nnone);
        if (rc == 0) o = put_str(ln, o, " -> GATHERED.zip GATHER_REPORT.txt GATHER_PENDING.txt: play the turn");
        else if (gt_nref > 0) o = put_str(ln, o, " -> GATHER_REPORT.txt BUNDLES_TAKEN.txt: no turn");
        else o = put_str(ln, o, " - no one has gone: no turn");
        ln[o] = 0;
        say(ln);
        return rc;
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
        if (rc == 9) {
            say("ERR: turn: the last turn's coin has not run - one turn is the world and its coin (kct_turn.sh runs turn, probes and coin in order)");
            return 2;
        }
        if (rc == 10) {
            say("ERR: turn: TURN_CHAIN.txt is there but longer than this CShell reads (1,000,000 bytes, about 3,300 turns) - nothing written; the game stops here rather than write over turn 1");
            return 2;
        }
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
        o = put_str(ln, o, " scripts ");
        o = put_num(ln, o, tsubn);
        o = put_str(ln, o, " -> ");
        t_name("_");
        o = put_str(ln, o, tfn);
        o = put_str(ln, o, "WORLD.cml.xml WORLD.ppm MINIMAP.txt SPOKEN.txt RECEIPT.sha256 VIOLATIONS.txt ZIP.zip");
        ln[o] = 0;
        say(ln);
        return 0;
    }
    if (str_eq(av, "probes") || str_eq(av, "coin")) {
        if (ac != 1) {
            say("ERR: probes and coin take no arguments");
            return 2;
        }
        if (str_eq(av, "probes")) rc = cmd_probes();
        else rc = cmd_coin();
        if (rc == 9) {
            say("ERR: no turn waits for its coin - run the turn first (kct_turn.sh runs turn, probes and coin in order)");
            return 2;
        }
        if (rc != 0) {
            o = put_str(ln, 0, "ERR: ");
            o = put_str(ln, o, av);
            o = put_str(ln, o, ": a file of the turn could not be read or written");
            ln[o] = 0;
            say(ln);
            return 2;
        }
        if (str_eq(av, "probes")) {
            o = put_str(ln, 0, "OK: probes turn ");
            o = put_num(ln, o, t_turn);
            o = put_str(ln, o, " scripts ");
            o = put_num(ln, o, cn_n);
            o = put_str(ln, o, " may_run ");
            o = put_num(ln, o, cn_runnable);
            o = put_str(ln, o, " accusations ");
            o = put_num(ln, o, cn_accn);
            o = put_str(ln, o, " -> build/RUN.sh");
        } else {
            o = put_str(ln, 0, "OK: coin turn ");
            o = put_num(ln, o, t_turn);
            o = put_str(ln, o, " events ");
            o = put_num(ln, o, cn_events);
            o = put_str(ln, o, " in_all ");
            o = put_num(ln, o, cn_lines);
            o = put_str(ln, o, " counter_rows ");
            o = put_num(ln, o, cst.log_count);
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
            o = put_str(ln, o, " -> ");
            t_name("_");
            o = put_str(ln, o, tfn);
            o = put_str(ln, o, "EVENTS.txt LEDGER.txt REGISTER.txt SCOREBOARD.txt COIN_VIOLATIONS.txt COIN_RECEIPT.sha256");
        }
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
    msg_init();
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
