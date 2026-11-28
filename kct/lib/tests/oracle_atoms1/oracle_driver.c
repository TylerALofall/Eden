/* TEST EQUIPMENT (scratch): independent oracle driver for Gemini atoms pack 1 - A-21 subset; prints C lines for c = -1..255 and P lines for the parse cases */
long sys_write(long fd, char *buf, long n);
long sys_exit(long code);
long kct_isspace(unsigned long c);
long kct_isdigit(unsigned long c);
unsigned long kct_tolower(unsigned long c);
unsigned long kct_toupper(unsigned long c);
long kct_parse_u64(char *s, unsigned long *out);
void out_flush(void);
void out_c(long c);
void out_dec(long v);
void out_udec(unsigned long v);
void pcase(long k, char *s);
long main();
char outb[65536];
long outn;
char dig[32];
char one[2];
unsigned long pv[1];
void out_flush(void) { long p; long r; p = 0; while (p < outn) { r = sys_write(1, outb + p, outn - p); if (r <= 0) { sys_exit(4); } p = p + r; } outn = 0; }
void out_c(long c) { if (outn >= 65536) { out_flush(); } outb[outn] = c; outn++; }
void out_udec(unsigned long v) { long n; n = 0; if (v == 0) { out_c(48); return; } while (v > 0) { dig[n] = 48 + v % 10; v = v / 10; n++; } while (n > 0) { n--; out_c(dig[n]); } }
void out_dec(long v) { if (v < 0) { out_c(45); out_udec(0 - (unsigned long) v); return; } out_udec(v); }
void pcase(long k, char *s) { long rc; pv[0] = 0; rc = kct_parse_u64(s, pv); out_c(80); out_c(32); out_dec(k); out_c(32); out_dec(rc); out_c(32); if (rc == 0) { out_udec(pv[0]); } else { out_c(48); } out_c(10); }
long main() { long c; long k; c = 0 - 1; while (c < 256) { out_c(67); out_c(32); out_dec(c); out_c(32); out_dec(kct_isspace(c) != 0); out_c(32); out_dec(kct_isdigit(c) != 0); out_c(32); out_dec((long) kct_tolower(c)); out_c(32); out_dec((long) kct_toupper(c)); out_c(10); c++; }
    pcase(0, "");
    pcase(1, "0");
    pcase(2, "7");
    pcase(3, "42");
    pcase(4, "007");
    pcase(5, "10");
    pcase(6, "99");
    pcase(7, "100");
    pcase(8, "65535");
    pcase(9, "4294967295");
    pcase(10, "4294967296");
    pcase(11, "1844674407370955161");
    pcase(12, "18446744073709551609");
    pcase(13, "18446744073709551610");
    pcase(14, "18446744073709551614");
    pcase(15, "18446744073709551615");
    pcase(16, "18446744073709551616");
    pcase(17, "18446744073709551619");
    pcase(18, "18446744073709551620");
    pcase(19, "99999999999999999999");
    pcase(20, "184467440737095516150");
    pcase(21, "000000000000000000000000000018446744073709551615");
    pcase(22, "00000000000000000000000000000000000000000000000000");
    pcase(23, "+1");
    pcase(24, "-1");
    pcase(25, " 1");
    pcase(26, "1 ");
    pcase(27, "12a");
    pcase(28, "a");
    pcase(29, "1.5");
    pcase(30, "0x10");
    k = 1; while (k < 256) { one[0] = k; one[1] = 0; pcase(1000 + k, one); k++; }
    out_flush(); return 0; }
