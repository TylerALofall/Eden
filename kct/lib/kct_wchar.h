/* NOTE 101 - THE TUNNEL MAP v1.2 | KCT LIB | kct_wchar.h: answers #include for wchar.h (155). 7-bit ASCII, A-21 subset, zero heap, zero float, deterministic. */

#define KCT_HDR_KCT_WCHAR_H 1
/* Pure deterministic wchar constants (no locale/heap/float) */
#define WEOF 4294967295
#define WCHAR_MIN 0
#define WCHAR_MAX 2147483647
struct mbstate {
    int count;
    unsigned int value;
};
