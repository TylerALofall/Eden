/* NOTE 101 - THE TUNNEL MAP v1.2 | KCT LIB | kct_ether.h: answers #include for ether.h (12) (netinet/ether.h). 7-bit ASCII, A-21 subset, zero heap, zero float, deterministic. */

#define KCT_HDR_KCT_ETHER_H 1
/* Linux netinet/ether.h Ethernet address constants and layout */
#define ETH_ALEN 6
#define ETH_HLEN 14
#define ETH_ZLEN 60
#define ETH_DATA_LEN 1500
#define ETH_FRAME_LEN 1514
struct ether_addr {
    unsigned char ether_addr_octet[6];
};
