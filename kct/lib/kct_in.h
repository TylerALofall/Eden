/* NOTE 101 - THE TUNNEL MAP v1.2 | KCT LIB | kct_in.h: answers #include for netinet/in.h (35). 7-bit ASCII, A-21 subset, zero heap, zero float, deterministic. */

#define KCT_HDR_KCT_IN_H 1
/* Linux netinet/in.h protocol numbers and address constants */
#define IPPROTO_IP 0
#define IPPROTO_ICMP 1
#define IPPROTO_TCP 6
#define IPPROTO_UDP 17
#define IPPROTO_IPV6 41
#define IPPROTO_RAW 255
#define INADDR_ANY 0
#define INADDR_BROADCAST 4294967295
#define INADDR_LOOPBACK 2130706433
#define INET_ADDRSTRLEN 16
#define INET6_ADDRSTRLEN 46
struct in_addr {
    unsigned int s_addr;
};
struct sockaddr_in {
    unsigned short sin_family;
    unsigned short sin_port;
    struct in_addr sin_addr;
    unsigned char sin_zero[8];
};
