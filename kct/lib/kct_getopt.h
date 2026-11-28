/* NOTE 101 - THE TUNNEL MAP v1.2 | KCT LIB | kct_getopt.h: answers #include for getopt.h (99). 7-bit ASCII, A-21 subset, zero heap, zero float, deterministic. */

#define KCT_HDR_KCT_GETOPT_H 1
/* POSIX/GNU getopt.h argument-requirement constants and option layout */
#define no_argument 0
#define required_argument 1
#define optional_argument 2
struct option {
    char *name;
    int has_arg;
    int *flag;
    int val;
};
