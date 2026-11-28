/* NOTE 101 - THE TUNNEL MAP v1.2 | KCT LIB | kct_grp.h: answers #include for grp.h (29). 7-bit ASCII, A-21 subset, zero heap, zero float, deterministic. */

#define KCT_HDR_KCT_GRP_H 1
/* POSIX grp.h group entry layout */
struct group {
    char *gr_name;
    char *gr_passwd;
    unsigned int gr_gid;
    char **gr_mem;
};
