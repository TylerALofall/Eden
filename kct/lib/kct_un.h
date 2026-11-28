/* NOTE 101 - THE TUNNEL MAP v1.2 | KCT LIB | kct_un.h: answers #include for un.h (16) (sys/un.h). 7-bit ASCII, A-21 subset, zero heap, zero float, deterministic. */

#define KCT_HDR_KCT_UN_H 1
/* Linux sys/un.h UNIX domain socket address layout */
#define UNIX_PATH_MAX 108
struct sockaddr_un {
    unsigned short sun_family;
    char sun_path[108];
};
