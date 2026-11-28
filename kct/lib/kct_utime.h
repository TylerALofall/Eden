/* NOTE 101 - THE TUNNEL MAP v1.2 | KCT LIB | kct_utime.h: answers #include for utime.h (14). 7-bit ASCII, A-21 subset, zero heap, zero float, deterministic. */

#define KCT_HDR_KCT_UTIME_H 1
/* POSIX utime.h pure integer utimbuf layout */
struct utimbuf {
    long actime;
    long modtime;
};
