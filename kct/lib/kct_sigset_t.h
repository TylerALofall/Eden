/* NOTE 101 - THE TUNNEL MAP v1.2 | KCT LIB | kct_sigset_t.h: answers #include for bits/types/sigset_t.h (24). 7-bit ASCII, A-21 subset, zero heap, zero float, deterministic. */

#define KCT_HDR_KCT_SIGSET_T_H 1
/* Linux x86-64 sigset_t pure bitmask layout */
struct kct_sigset {
    unsigned long val[16];
};
