/* NOTE 101 - THE TUNNEL MAP v1.2 | KCT LIB | kct_ioctl.h: answers #include for sys/ioctl.h (18). 7-bit ASCII, A-21 subset, zero heap, zero float, deterministic. */

#define KCT_HDR_KCT_IOCTL_H 1
/* Linux sys/ioctl.h terminal window size layout and common ioctl constants */
#define TIOCGWINSZ 21523
#define TIOCSWINSZ 21524
#define FIONREAD 21531
#define FIONBIO 21537
struct winsize {
    unsigned short ws_row;
    unsigned short ws_col;
    unsigned short ws_xpixel;
    unsigned short ws_ypixel;
};
