/* NOTE 101 - THE TUNNEL MAP v1.2 | KCT LIB | TEST EQUIPMENT ONLY (A-22), never lineage: the outside oracle for WORKFLOW 1 - gcc's own bit-count builtins under the same five names, built with gcc + shim */

unsigned int stdc_count_ones_uc(unsigned char x);
unsigned int stdc_count_ones_us(unsigned short x);
unsigned int stdc_count_ones_ui(unsigned int x);
unsigned int stdc_count_ones_ul(unsigned long x);
unsigned int stdc_count_ones_ull(unsigned long x);

unsigned int stdc_count_ones_uc(unsigned char x) { return (unsigned int) __builtin_popcount(x); }
unsigned int stdc_count_ones_us(unsigned short x) { return (unsigned int) __builtin_popcount(x); }
unsigned int stdc_count_ones_ui(unsigned int x) { return (unsigned int) __builtin_popcount(x); }
unsigned int stdc_count_ones_ul(unsigned long x) { return (unsigned int) __builtin_popcountl(x); }
unsigned int stdc_count_ones_ull(unsigned long x) { return (unsigned int) __builtin_popcountll((unsigned long long) x); }
