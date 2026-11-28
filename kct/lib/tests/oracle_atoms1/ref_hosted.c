/* TEST EQUIPMENT (scratch): hosted reference - GNU C library in the C locale; strict parse = digits only, non-empty, then strtoull with ERANGE */
#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <errno.h>
static void pcase(long k, const char *s) { const char *p; unsigned long long v; if (*s == 0) { printf("P %ld 22 0\n", k); return; } for (p = s; *p; p++) { if (*p < 48 || *p > 57) { printf("P %ld 22 0\n", k); return; } } errno = 0; v = strtoull(s, NULL, 10); if (errno == ERANGE) { printf("P %ld 34 0\n", k); return; } printf("P %ld 0 %llu\n", k, v); }
int main(void) { int c; long k; char one[2]; for (c = -1; c < 256; c++) printf("C %d %d %d %d %d\n", c, isspace(c) != 0, isdigit(c) != 0, tolower(c), toupper(c));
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
    for (k = 1; k < 256; k++) { one[0] = (char) k; one[1] = 0; pcase(1000 + k, one); } return 0; }
