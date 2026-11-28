/* NOTE 101 - THE TUNNEL MAP v1.2 | KCT LIB | kct_gconv.h: answers #include for gconv.h (17). 7-bit ASCII, A-21 subset, zero heap, zero float, deterministic. */

#define KCT_HDR_KCT_GCONV_H 1
/* glibc gconv.h deterministic status codes */
#define __GCONV_OK 0
#define __GCONV_NOCONV 1
#define __GCONV_NODB 2
#define __GCONV_NOMEM 3
#define __GCONV_EMPTY_INPUT 4
#define __GCONV_FULL_OUTPUT 5
#define __GCONV_ILLEGAL_INPUT 6
#define __GCONV_INCOMPLETE_INPUT 7
#define __GCONV_ILLEGAL_DESCRIPTOR 8
#define __GCONV_INTERNAL_ERROR 9
