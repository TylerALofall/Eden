/* NOTE 101 - THE TUNNEL MAP v1.2 | KCT LIB | block kct_sha256, library batch C1 (spec: kct/lib/LIB_BATCH_C1_claude.txt). BY: Claude. Written by us in the A-21 subset; no include, no heap, no float. */

/*
 * SHA-256 of p[0..n) per FIPS 180-4 (the published recipe); 32 bytes into out.
 * 32-bit words live in unsigned long and are masked with 0xffffffff after
 * every add and every left shift. Padding is built one block at a time.
 */

void kct_sha256(char *p, unsigned long n, char *out)
{
    unsigned long k[64];
    unsigned long w[64];
    unsigned long h[8];
    unsigned long m;
    unsigned long total;
    unsigned long bi;
    unsigned long pos;
    unsigned long bitlen;
    unsigned long x;
    unsigned long s0;
    unsigned long s1;
    unsigned long t1;
    unsigned long t2;
    unsigned long a;
    unsigned long b;
    unsigned long c;
    unsigned long d;
    unsigned long e;
    unsigned long f;
    unsigned long g;
    unsigned long hh;
    long t;
    long j;
    long by;
    m = 0xffffffff;
    k[0] = 0x428a2f98;
    k[1] = 0x71374491;
    k[2] = 0xb5c0fbcf;
    k[3] = 0xe9b5dba5;
    k[4] = 0x3956c25b;
    k[5] = 0x59f111f1;
    k[6] = 0x923f82a4;
    k[7] = 0xab1c5ed5;
    k[8] = 0xd807aa98;
    k[9] = 0x12835b01;
    k[10] = 0x243185be;
    k[11] = 0x550c7dc3;
    k[12] = 0x72be5d74;
    k[13] = 0x80deb1fe;
    k[14] = 0x9bdc06a7;
    k[15] = 0xc19bf174;
    k[16] = 0xe49b69c1;
    k[17] = 0xefbe4786;
    k[18] = 0x0fc19dc6;
    k[19] = 0x240ca1cc;
    k[20] = 0x2de92c6f;
    k[21] = 0x4a7484aa;
    k[22] = 0x5cb0a9dc;
    k[23] = 0x76f988da;
    k[24] = 0x983e5152;
    k[25] = 0xa831c66d;
    k[26] = 0xb00327c8;
    k[27] = 0xbf597fc7;
    k[28] = 0xc6e00bf3;
    k[29] = 0xd5a79147;
    k[30] = 0x06ca6351;
    k[31] = 0x14292967;
    k[32] = 0x27b70a85;
    k[33] = 0x2e1b2138;
    k[34] = 0x4d2c6dfc;
    k[35] = 0x53380d13;
    k[36] = 0x650a7354;
    k[37] = 0x766a0abb;
    k[38] = 0x81c2c92e;
    k[39] = 0x92722c85;
    k[40] = 0xa2bfe8a1;
    k[41] = 0xa81a664b;
    k[42] = 0xc24b8b70;
    k[43] = 0xc76c51a3;
    k[44] = 0xd192e819;
    k[45] = 0xd6990624;
    k[46] = 0xf40e3585;
    k[47] = 0x106aa070;
    k[48] = 0x19a4c116;
    k[49] = 0x1e376c08;
    k[50] = 0x2748774c;
    k[51] = 0x34b0bcb5;
    k[52] = 0x391c0cb3;
    k[53] = 0x4ed8aa4a;
    k[54] = 0x5b9cca4f;
    k[55] = 0x682e6ff3;
    k[56] = 0x748f82ee;
    k[57] = 0x78a5636f;
    k[58] = 0x84c87814;
    k[59] = 0x8cc70208;
    k[60] = 0x90befffa;
    k[61] = 0xa4506ceb;
    k[62] = 0xbef9a3f7;
    k[63] = 0xc67178f2;
    h[0] = 0x6a09e667;
    h[1] = 0xbb67ae85;
    h[2] = 0x3c6ef372;
    h[3] = 0xa54ff53a;
    h[4] = 0x510e527f;
    h[5] = 0x9b05688c;
    h[6] = 0x1f83d9ab;
    h[7] = 0x5be0cd19;
    total = (n + 9 + 63) / 64;
    bitlen = n << 3;
    bi = 0;
    while (bi < total) {
        t = 0;
        while (t < 16) {
            x = 0;
            j = 0;
            while (j < 4) {
                pos = bi * 64 + t * 4 + j;
                if (pos < n) by = p[pos] & 255;
                else if (pos == n) by = 128;
                else if (pos >= total * 64 - 8) by = (bitlen >> ((total * 64 - 1 - pos) * 8)) & 255;
                else by = 0;
                x = (x << 8) | by;
                j = j + 1;
            }
            w[t] = x;
            t = t + 1;
        }
        while (t < 64) {
            x = w[t - 15];
            s0 = (((x >> 7) | (x << 25)) ^ ((x >> 18) | (x << 14)) ^ (x >> 3)) & m;
            x = w[t - 2];
            s1 = (((x >> 17) | (x << 15)) ^ ((x >> 19) | (x << 13)) ^ (x >> 10)) & m;
            w[t] = (w[t - 16] + s0 + w[t - 7] + s1) & m;
            t = t + 1;
        }
        a = h[0];
        b = h[1];
        c = h[2];
        d = h[3];
        e = h[4];
        f = h[5];
        g = h[6];
        hh = h[7];
        t = 0;
        while (t < 64) {
            s1 = (((e >> 6) | (e << 26)) ^ ((e >> 11) | (e << 21)) ^ ((e >> 25) | (e << 7))) & m;
            t1 = (hh + s1 + ((e & f) ^ ((~e) & g)) + k[t] + w[t]) & m;
            s0 = (((a >> 2) | (a << 30)) ^ ((a >> 13) | (a << 19)) ^ ((a >> 22) | (a << 10))) & m;
            t2 = (s0 + ((a & b) ^ (a & c) ^ (b & c))) & m;
            hh = g;
            g = f;
            f = e;
            e = (d + t1) & m;
            d = c;
            c = b;
            b = a;
            a = (t1 + t2) & m;
            t = t + 1;
        }
        h[0] = (h[0] + a) & m;
        h[1] = (h[1] + b) & m;
        h[2] = (h[2] + c) & m;
        h[3] = (h[3] + d) & m;
        h[4] = (h[4] + e) & m;
        h[5] = (h[5] + f) & m;
        h[6] = (h[6] + g) & m;
        h[7] = (h[7] + hh) & m;
        bi = bi + 1;
    }
    t = 0;
    while (t < 8) {
        out[t * 4] = (h[t] >> 24) & 255;
        out[t * 4 + 1] = (h[t] >> 16) & 255;
        out[t * 4 + 2] = (h[t] >> 8) & 255;
        out[t * 4 + 3] = h[t] & 255;
        t = t + 1;
    }
}
