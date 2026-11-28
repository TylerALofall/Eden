/* NOTE 101 - THE TUNNEL MAP v1.2 | KCT | kct_manifest_check.c - checks a sha256 manifest with our own SHA-256 (FIPS 180-4)
   and reports any file that looks cut off. BY: Claude, 2026-11-27, on the Architect's order: no host system tools touching
   program files; whole files written to disk; a short receipt to the screen.
   Run it from the folder the manifest's paths start at:
       kct_manifest_check < MANIFEST.sha256
   stdin   the manifest: lines "<64 hex>  <path>", as sha256sum writes them.
   REPORT  this program writes KCT_MANIFEST_REPORT.txt in this folder itself, whole: every changed, added, missing or
           empty file, every text file whose last byte is not a newline, and the totals. (No shell writes our output -
           the Architect's AM-17.)
   UPDATE  only when MANIFEST_ADD.txt in this folder begins with the line RESEAL (then one path to add per line, or none):
           every listed path and every added path is fingerprinted again, MANIFEST.sha256 is rewritten whole, sorted by
           path in byte order, and this program then empties MANIFEST_ADD.txt itself - so the next run is a check again.
   stdout  three lines: the verdict and exit code; the counts; the new manifest's sha256, or "not written".
   Exit 0 = every file matches and none was added; 1 = changed or added files; 2 = a missing file or bad input.
   KCT subset: no include, no library, no heap, no float; syscalls read, write, open, close. */

long sys_read(long fd, char *buf, long n);
long sys_write(long fd, char *buf, long n);
long sys_open(char *path, long flags, long mode);
long sys_close(long fd);

/* Sizes stay inside the compiler's array limit (1,048,576 elements; a larger array is refused with code 22). The manifest
   is read into the first 1,000,000 bytes of in[]; MANIFEST_ADD.txt after it. At most 16,000 files (16,000 x 65 hex). */
char in[1048576];
long inlen;
long p_off[16384];
long h_off[16384];
long nent;
long ord[16384];
char got[1040000];
long st[16384];
char out[1048576];
long outlen;
char buf[65536];
char ln[8192];
long kk[64];
long hh[8];
long ww[64];
char blk[64];
long blen;
long total;
long f_size;
long f_last;
long f_nul;
char hexd[17];
long repfd;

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

/* finish, and write the 64 lowercase hex digits to dst */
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

/* fingerprint one file; -1 if it cannot be opened or read */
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
    r = sys_read(fd, buf, 65536);
    while (r > 0) {
        i = 0;
        while (i < r) {
            if (buf[i] == 0) f_nul = 1;
            i++;
        }
        sha_feed(buf, r);
        f_size += r;
        f_last = buf[r - 1] & 255;
        r = sys_read(fd, buf, 65536);
    }
    sys_close(fd);
    if (r < 0) return -1;
    sha_final(dst);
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

/* one report line: a word, an optional number, the entry's path */
long report(char *word, long num, long e)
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
    o = put_str(ln, o, in + p_off[e]);
    ln[o] = 10;
    o++;
    sys_write(repfd, ln, o);
    return 0;
}

long pcmp(long x, long y)
{
    long a;
    long b;
    while (1) {
        a = in[x] & 255;
        b = in[y] & 255;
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

long main()
{
    long r;
    long i;
    long j;
    long e;
    long fd;
    long update;
    long addstart;
    long same;
    long changed;
    long added;
    long missing;
    long empty;
    long nonl;
    long code;
    long o;
    long t;
    long diff;
    char mhex[65];
    k_init();
    inlen = 0;
    r = sys_read(0, in, 1000000);
    while (r > 0) {
        inlen += r;
        if (inlen >= 1000000) return 2;
        r = sys_read(0, in + inlen, 1000000 - inlen);
    }
    if (r < 0) return 2;
    nent = 0;
    i = 0;
    while (i < inlen) {
        if (nent >= 16000) return 2;
        j = 0;
        while (j < 64) {
            if (i + j >= inlen || is_hex(in[i + j] & 255) == 0) return 2;
            j++;
        }
        if (i + 66 >= inlen || in[i + 64] != 32 || in[i + 65] != 32) return 2;
        h_off[nent] = i;
        p_off[nent] = i + 66;
        i = i + 66;
        while (i < inlen && in[i] != 10) i++;
        if (i >= inlen) return 2;
        in[i] = 0;
        i++;
        nent++;
    }
    update = 0;
    addstart = nent;
    fd = sys_open("MANIFEST_ADD.txt", 0, 0);
    if (fd >= 0) {
        i = inlen + 1;
        r = sys_read(fd, in + i, 1048000 - i);
        while (r > 0) {
            i += r;
            if (i >= 1048000) return 2;
            r = sys_read(fd, in + i, 1048000 - i);
        }
        sys_close(fd);
        if (r < 0) return 2;
        j = inlen + 1;
        if (i - j >= 7 && in[j] == 'R' && in[j + 1] == 'E' && in[j + 2] == 'S' && in[j + 3] == 'E' && in[j + 4] == 'A'
            && in[j + 5] == 'L' && in[j + 6] == 10) {
            update = 1;
            j = j + 7;
        } else {
            j = i;
        }
        while (j < i) {
            if (in[j] == 10) {
                j++;
            } else {
                if (nent >= 16000) return 2;
                h_off[nent] = -1;
                p_off[nent] = j;
                while (j < i && in[j] != 10) j++;
                in[j] = 0;
                j++;
                nent++;
            }
        }
    }
    repfd = sys_open("KCT_MANIFEST_REPORT.txt", 577, 420);
    if (repfd < 0) return 2;
    same = 0;
    changed = 0;
    added = 0;
    missing = 0;
    empty = 0;
    nonl = 0;
    e = 0;
    while (e < nent) {
        if (hash_file(in + p_off[e], got + e * 65) < 0) {
            st[e] = 3;
            missing++;
            report("MISSING", -1, e);
        } else {
            got[e * 65 + 64] = 0;
            if (h_off[e] < 0) {
                st[e] = 2;
                added++;
                report("ADDED", -1, e);
            } else {
                diff = 0;
                j = 0;
                while (j < 64) {
                    if (in[h_off[e] + j] != got[e * 65 + j]) diff = 1;
                    j++;
                }
                if (diff) {
                    st[e] = 1;
                    changed++;
                    report("CHANGED", -1, e);
                } else {
                    st[e] = 0;
                    same++;
                }
            }
            if (f_size == 0) {
                empty++;
                report("EMPTY", 0, e);
            } else if (f_nul == 0 && f_last != 10) {
                nonl++;
                report("TEXT_NO_FINAL_NEWLINE", f_size, e);
            }
        }
        e++;
    }
    o = put_str(ln, 0, "TOTALS files ");
    o = put_num(ln, o, nent);
    o = put_str(ln, o, " same ");
    o = put_num(ln, o, same);
    o = put_str(ln, o, " changed ");
    o = put_num(ln, o, changed);
    o = put_str(ln, o, " added ");
    o = put_num(ln, o, added);
    o = put_str(ln, o, " missing ");
    o = put_num(ln, o, missing);
    o = put_str(ln, o, " empty ");
    o = put_num(ln, o, empty);
    o = put_str(ln, o, " text_no_final_newline ");
    o = put_num(ln, o, nonl);
    ln[o] = 10;
    o++;
    sys_write(repfd, ln, o);
    sys_close(repfd);
    code = 0;
    if (changed > 0 || added > 0) code = 1;
    if (missing > 0) code = 2;
    mhex[0] = 0;
    if (update && missing == 0) {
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
            if (j >= 0 && pcmp(p_off[ord[j]], p_off[t]) == 0) return 2;
            i++;
        }
        outlen = 0;
        i = 0;
        while (i < nent) {
            e = ord[i];
            j = 0;
            while (j < 64) {
                out[outlen] = got[e * 65 + j];
                outlen++;
                j++;
            }
            out[outlen] = 32;
            outlen++;
            out[outlen] = 32;
            outlen++;
            outlen = put_str(out, outlen, in + p_off[e]);
            out[outlen] = 10;
            outlen++;
            if (outlen > 1044000) return 2;
            i++;
        }
        fd = sys_open("MANIFEST.sha256", 577, 420);
        if (fd < 0) return 2;
        i = 0;
        while (i < outlen) {
            r = sys_write(fd, out + i, outlen - i);
            if (r <= 0) return 2;
            i += r;
        }
        sys_close(fd);
        fd = sys_open("MANIFEST_ADD.txt", 577, 420);
        if (fd >= 0) sys_close(fd);
        sha_init();
        sha_feed(out, outlen);
        sha_final(mhex);
        mhex[64] = 0;
    }
    o = put_str(ln, 0, "KCT_MANIFEST_CHECK ");
    if (code == 0) o = put_str(ln, o, "PASS");
    if (code == 1) o = put_str(ln, o, "CHANGED");
    if (code == 2) o = put_str(ln, o, "FAIL");
    o = put_str(ln, o, " exit ");
    o = put_num(ln, o, code);
    o = put_str(ln, o, "\nfiles ");
    o = put_num(ln, o, nent);
    o = put_str(ln, o, " same ");
    o = put_num(ln, o, same);
    o = put_str(ln, o, " changed ");
    o = put_num(ln, o, changed);
    o = put_str(ln, o, " added ");
    o = put_num(ln, o, added);
    o = put_str(ln, o, " missing ");
    o = put_num(ln, o, missing);
    o = put_str(ln, o, " empty ");
    o = put_num(ln, o, empty);
    o = put_str(ln, o, " text_no_final_newline ");
    o = put_num(ln, o, nonl);
    if (mhex[0] != 0) {
        o = put_str(ln, o, "\nMANIFEST.sha256 rewritten, sha256 ");
        o = put_str(ln, o, mhex);
    } else {
        o = put_str(ln, o, "\nMANIFEST.sha256 not written (check only)");
    }
    ln[o] = 10;
    o++;
    sys_write(1, ln, o);
    return code;
}
