/* NOTE 101 - THE TUNNEL MAP v1.2 | KCT LIB | kct_shadow.h: answers #include for shadow.h (17). 7-bit ASCII, A-21 subset, zero heap, zero float, deterministic. */

#define KCT_HDR_KCT_SHADOW_H 1
/* Linux shadow.h spwd record layout */
struct spwd {
    char *sp_namp;
    char *sp_pwdp;
    long sp_lstchg;
    long sp_min;
    long sp_max;
    long sp_warn;
    long sp_inact;
    long sp_expire;
    unsigned long sp_flag;
};
