/* NOTE 101 - THE TUNNEL MAP v1.2 | KCT LIB | kct_termios.h: answers #include for termios.h (31). 7-bit ASCII, A-21 subset, zero heap, zero float, deterministic. */

#define KCT_HDR_KCT_TERMIOS_H 1
/* Linux termios.h standard flag constants */
#define NCCS 32
#define VINTR 0
#define VQUIT 1
#define VERASE 2
#define VKILL 3
#define VEOF 4
#define VTIME 5
#define VMIN 6
#define IGNBRK 1
#define BRKINT 2
#define IGNPAR 4
#define ICRNL 256
#define OPOST 1
#define ONLCR 4
#define CS8 48
#define CREAD 128
#define ISIG 1
#define ICANON 2
#define ECHO 8
#define TCSANOW 0
#define TCSADRAIN 1
#define TCSAFLUSH 2
