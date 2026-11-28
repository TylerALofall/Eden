#if (CHAR_BIT) != 0x8
#error probe
#endif
long check1() {
    unsigned long value;
    value = CHAR_BIT;
    if ((value >> 32) != 0) return 3;
    if ((value & 0xffffffff) != 8) return 4;
    return 0;
}
#if (CHAR_MAX) != 0xff
#error probe
#endif
long check2() {
    unsigned long value;
    value = CHAR_MAX;
    if ((value >> 32) != 0) return 3;
    if ((value & 0xffffffff) != 255) return 4;
    return 0;
}
#if (CHAR_MIN) != 0x0
#error probe
#endif
long check3() {
    unsigned long value;
    value = CHAR_MIN;
    if ((value >> 32) != 0) return 3;
    if ((value & 0xffffffff) != 0) return 4;
    return 0;
}
#if (E2BIG) != 0x7
#error probe
#endif
long check4() {
    unsigned long value;
    value = E2BIG;
    if ((value >> 32) != 0) return 3;
    if ((value & 0xffffffff) != 7) return 4;
    return 0;
}
#if (EACCES) != 0xd
#error probe
#endif
long check5() {
    unsigned long value;
    value = EACCES;
    if ((value >> 32) != 0) return 3;
    if ((value & 0xffffffff) != 13) return 4;
    return 0;
}
#if (EADDRINUSE) != 0x62
#error probe
#endif
long check6() {
    unsigned long value;
    value = EADDRINUSE;
    if ((value >> 32) != 0) return 3;
    if ((value & 0xffffffff) != 98) return 4;
    return 0;
}
#if (EADDRNOTAVAIL) != 0x63
#error probe
#endif
long check7() {
    unsigned long value;
    value = EADDRNOTAVAIL;
    if ((value >> 32) != 0) return 3;
    if ((value & 0xffffffff) != 99) return 4;
    return 0;
}
#if (EADV) != 0x44
#error probe
#endif
long check8() {
    unsigned long value;
    value = EADV;
    if ((value >> 32) != 0) return 3;
    if ((value & 0xffffffff) != 68) return 4;
    return 0;
}
#if (EAFNOSUPPORT) != 0x61
#error probe
#endif
long check9() {
    unsigned long value;
    value = EAFNOSUPPORT;
    if ((value >> 32) != 0) return 3;
    if ((value & 0xffffffff) != 97) return 4;
    return 0;
}
#if (EAGAIN) != 0xb
#error probe
#endif
long check10() {
    unsigned long value;
    value = EAGAIN;
    if ((value >> 32) != 0) return 3;
    if ((value & 0xffffffff) != 11) return 4;
    return 0;
}
#if (EALREADY) != 0x72
#error probe
#endif
long check11() {
    unsigned long value;
    value = EALREADY;
    if ((value >> 32) != 0) return 3;
    if ((value & 0xffffffff) != 114) return 4;
    return 0;
}
#if (EBADE) != 0x34
#error probe
#endif
long check12() {
    unsigned long value;
    value = EBADE;
    if ((value >> 32) != 0) return 3;
    if ((value & 0xffffffff) != 52) return 4;
    return 0;
}
#if (EBADF) != 0x9
#error probe
#endif
long check13() {
    unsigned long value;
    value = EBADF;
    if ((value >> 32) != 0) return 3;
    if ((value & 0xffffffff) != 9) return 4;
    return 0;
}
#if (EBADFD) != 0x4d
#error probe
#endif
long check14() {
    unsigned long value;
    value = EBADFD;
    if ((value >> 32) != 0) return 3;
    if ((value & 0xffffffff) != 77) return 4;
    return 0;
}
#if (EBADMSG) != 0x4a
#error probe
#endif
long check15() {
    unsigned long value;
    value = EBADMSG;
    if ((value >> 32) != 0) return 3;
    if ((value & 0xffffffff) != 74) return 4;
    return 0;
}
#if (EBADR) != 0x35
#error probe
#endif
long check16() {
    unsigned long value;
    value = EBADR;
    if ((value >> 32) != 0) return 3;
    if ((value & 0xffffffff) != 53) return 4;
    return 0;
}
#if (EBADRQC) != 0x38
#error probe
#endif
long check17() {
    unsigned long value;
    value = EBADRQC;
    if ((value >> 32) != 0) return 3;
    if ((value & 0xffffffff) != 56) return 4;
    return 0;
}
#if (EBADSLT) != 0x39
#error probe
#endif
long check18() {
    unsigned long value;
    value = EBADSLT;
    if ((value >> 32) != 0) return 3;
    if ((value & 0xffffffff) != 57) return 4;
    return 0;
}
#if (EBFONT) != 0x3b
#error probe
#endif
long check19() {
    unsigned long value;
    value = EBFONT;
    if ((value >> 32) != 0) return 3;
    if ((value & 0xffffffff) != 59) return 4;
    return 0;
}
#if (EBUSY) != 0x10
#error probe
#endif
long check20() {
    unsigned long value;
    value = EBUSY;
    if ((value >> 32) != 0) return 3;
    if ((value & 0xffffffff) != 16) return 4;
    return 0;
}
#if (ECANCELED) != 0x7d
#error probe
#endif
long check21() {
    unsigned long value;
    value = ECANCELED;
    if ((value >> 32) != 0) return 3;
    if ((value & 0xffffffff) != 125) return 4;
    return 0;
}
#if (ECHILD) != 0xa
#error probe
#endif
long check22() {
    unsigned long value;
    value = ECHILD;
    if ((value >> 32) != 0) return 3;
    if ((value & 0xffffffff) != 10) return 4;
    return 0;
}
#if (ECHRNG) != 0x2c
#error probe
#endif
long check23() {
    unsigned long value;
    value = ECHRNG;
    if ((value >> 32) != 0) return 3;
    if ((value & 0xffffffff) != 44) return 4;
    return 0;
}
#if (ECOMM) != 0x46
#error probe
#endif
long check24() {
    unsigned long value;
    value = ECOMM;
    if ((value >> 32) != 0) return 3;
    if ((value & 0xffffffff) != 70) return 4;
    return 0;
}
#if (ECONNABORTED) != 0x67
#error probe
#endif
long check25() {
    unsigned long value;
    value = ECONNABORTED;
    if ((value >> 32) != 0) return 3;
    if ((value & 0xffffffff) != 103) return 4;
    return 0;
}
#if (ECONNREFUSED) != 0x6f
#error probe
#endif
long check26() {
    unsigned long value;
    value = ECONNREFUSED;
    if ((value >> 32) != 0) return 3;
    if ((value & 0xffffffff) != 111) return 4;
    return 0;
}
#if (ECONNRESET) != 0x68
#error probe
#endif
long check27() {
    unsigned long value;
    value = ECONNRESET;
    if ((value >> 32) != 0) return 3;
    if ((value & 0xffffffff) != 104) return 4;
    return 0;
}
#if (EDEADLK) != 0x23
#error probe
#endif
long check28() {
    unsigned long value;
    value = EDEADLK;
    if ((value >> 32) != 0) return 3;
    if ((value & 0xffffffff) != 35) return 4;
    return 0;
}
#if (EDEADLOCK) != 0x23
#error probe
#endif
long check29() {
    unsigned long value;
    value = EDEADLOCK;
    if ((value >> 32) != 0) return 3;
    if ((value & 0xffffffff) != 35) return 4;
    return 0;
}
#if (EDESTADDRREQ) != 0x59
#error probe
#endif
long check30() {
    unsigned long value;
    value = EDESTADDRREQ;
    if ((value >> 32) != 0) return 3;
    if ((value & 0xffffffff) != 89) return 4;
    return 0;
}
#if (EDOM) != 0x21
#error probe
#endif
long check31() {
    unsigned long value;
    value = EDOM;
    if ((value >> 32) != 0) return 3;
    if ((value & 0xffffffff) != 33) return 4;
    return 0;
}
#if (EDOTDOT) != 0x49
#error probe
#endif
long check32() {
    unsigned long value;
    value = EDOTDOT;
    if ((value >> 32) != 0) return 3;
    if ((value & 0xffffffff) != 73) return 4;
    return 0;
}
#if (EDQUOT) != 0x7a
#error probe
#endif
long check33() {
    unsigned long value;
    value = EDQUOT;
    if ((value >> 32) != 0) return 3;
    if ((value & 0xffffffff) != 122) return 4;
    return 0;
}
#if (EEXIST) != 0x11
#error probe
#endif
long check34() {
    unsigned long value;
    value = EEXIST;
    if ((value >> 32) != 0) return 3;
    if ((value & 0xffffffff) != 17) return 4;
    return 0;
}
#if (EFAULT) != 0xe
#error probe
#endif
long check35() {
    unsigned long value;
    value = EFAULT;
    if ((value >> 32) != 0) return 3;
    if ((value & 0xffffffff) != 14) return 4;
    return 0;
}
#if (EFBIG) != 0x1b
#error probe
#endif
long check36() {
    unsigned long value;
    value = EFBIG;
    if ((value >> 32) != 0) return 3;
    if ((value & 0xffffffff) != 27) return 4;
    return 0;
}
#if (EHOSTDOWN) != 0x70
#error probe
#endif
long check37() {
    unsigned long value;
    value = EHOSTDOWN;
    if ((value >> 32) != 0) return 3;
    if ((value & 0xffffffff) != 112) return 4;
    return 0;
}
#if (EHOSTUNREACH) != 0x71
#error probe
#endif
long check38() {
    unsigned long value;
    value = EHOSTUNREACH;
    if ((value >> 32) != 0) return 3;
    if ((value & 0xffffffff) != 113) return 4;
    return 0;
}
#if (EHWPOISON) != 0x85
#error probe
#endif
long check39() {
    unsigned long value;
    value = EHWPOISON;
    if ((value >> 32) != 0) return 3;
    if ((value & 0xffffffff) != 133) return 4;
    return 0;
}
#if (EIDRM) != 0x2b
#error probe
#endif
long check40() {
    unsigned long value;
    value = EIDRM;
    if ((value >> 32) != 0) return 3;
    if ((value & 0xffffffff) != 43) return 4;
    return 0;
}
#if (EILSEQ) != 0x54
#error probe
#endif
long check41() {
    unsigned long value;
    value = EILSEQ;
    if ((value >> 32) != 0) return 3;
    if ((value & 0xffffffff) != 84) return 4;
    return 0;
}
#if (EINPROGRESS) != 0x73
#error probe
#endif
long check42() {
    unsigned long value;
    value = EINPROGRESS;
    if ((value >> 32) != 0) return 3;
    if ((value & 0xffffffff) != 115) return 4;
    return 0;
}
#if (EINTR) != 0x4
#error probe
#endif
long check43() {
    unsigned long value;
    value = EINTR;
    if ((value >> 32) != 0) return 3;
    if ((value & 0xffffffff) != 4) return 4;
    return 0;
}
#if (EINVAL) != 0x16
#error probe
#endif
long check44() {
    unsigned long value;
    value = EINVAL;
    if ((value >> 32) != 0) return 3;
    if ((value & 0xffffffff) != 22) return 4;
    return 0;
}
#if (EIO) != 0x5
#error probe
#endif
long check45() {
    unsigned long value;
    value = EIO;
    if ((value >> 32) != 0) return 3;
    if ((value & 0xffffffff) != 5) return 4;
    return 0;
}
#if (EISCONN) != 0x6a
#error probe
#endif
long check46() {
    unsigned long value;
    value = EISCONN;
    if ((value >> 32) != 0) return 3;
    if ((value & 0xffffffff) != 106) return 4;
    return 0;
}
#if (EISDIR) != 0x15
#error probe
#endif
long check47() {
    unsigned long value;
    value = EISDIR;
    if ((value >> 32) != 0) return 3;
    if ((value & 0xffffffff) != 21) return 4;
    return 0;
}
#if (EISNAM) != 0x78
#error probe
#endif
long check48() {
    unsigned long value;
    value = EISNAM;
    if ((value >> 32) != 0) return 3;
    if ((value & 0xffffffff) != 120) return 4;
    return 0;
}
#if (EKEYEXPIRED) != 0x7f
#error probe
#endif
long check49() {
    unsigned long value;
    value = EKEYEXPIRED;
    if ((value >> 32) != 0) return 3;
    if ((value & 0xffffffff) != 127) return 4;
    return 0;
}
#if (EKEYREJECTED) != 0x81
#error probe
#endif
long check50() {
    unsigned long value;
    value = EKEYREJECTED;
    if ((value >> 32) != 0) return 3;
    if ((value & 0xffffffff) != 129) return 4;
    return 0;
}
#if (EKEYREVOKED) != 0x80
#error probe
#endif
long check51() {
    unsigned long value;
    value = EKEYREVOKED;
    if ((value >> 32) != 0) return 3;
    if ((value & 0xffffffff) != 128) return 4;
    return 0;
}
#if (EL2HLT) != 0x33
#error probe
#endif
long check52() {
    unsigned long value;
    value = EL2HLT;
    if ((value >> 32) != 0) return 3;
    if ((value & 0xffffffff) != 51) return 4;
    return 0;
}
#if (EL2NSYNC) != 0x2d
#error probe
#endif
long check53() {
    unsigned long value;
    value = EL2NSYNC;
    if ((value >> 32) != 0) return 3;
    if ((value & 0xffffffff) != 45) return 4;
    return 0;
}
#if (EL3HLT) != 0x2e
#error probe
#endif
long check54() {
    unsigned long value;
    value = EL3HLT;
    if ((value >> 32) != 0) return 3;
    if ((value & 0xffffffff) != 46) return 4;
    return 0;
}
#if (EL3RST) != 0x2f
#error probe
#endif
long check55() {
    unsigned long value;
    value = EL3RST;
    if ((value >> 32) != 0) return 3;
    if ((value & 0xffffffff) != 47) return 4;
    return 0;
}
#if (ELIBACC) != 0x4f
#error probe
#endif
long check56() {
    unsigned long value;
    value = ELIBACC;
    if ((value >> 32) != 0) return 3;
    if ((value & 0xffffffff) != 79) return 4;
    return 0;
}
#if (ELIBBAD) != 0x50
#error probe
#endif
long check57() {
    unsigned long value;
    value = ELIBBAD;
    if ((value >> 32) != 0) return 3;
    if ((value & 0xffffffff) != 80) return 4;
    return 0;
}
#if (ELIBEXEC) != 0x53
#error probe
#endif
long check58() {
    unsigned long value;
    value = ELIBEXEC;
    if ((value >> 32) != 0) return 3;
    if ((value & 0xffffffff) != 83) return 4;
    return 0;
}
#if (ELIBMAX) != 0x52
#error probe
#endif
long check59() {
    unsigned long value;
    value = ELIBMAX;
    if ((value >> 32) != 0) return 3;
    if ((value & 0xffffffff) != 82) return 4;
    return 0;
}
#if (ELIBSCN) != 0x51
#error probe
#endif
long check60() {
    unsigned long value;
    value = ELIBSCN;
    if ((value >> 32) != 0) return 3;
    if ((value & 0xffffffff) != 81) return 4;
    return 0;
}
#if (ELNRNG) != 0x30
#error probe
#endif
long check61() {
    unsigned long value;
    value = ELNRNG;
    if ((value >> 32) != 0) return 3;
    if ((value & 0xffffffff) != 48) return 4;
    return 0;
}
#if (ELOOP) != 0x28
#error probe
#endif
long check62() {
    unsigned long value;
    value = ELOOP;
    if ((value >> 32) != 0) return 3;
    if ((value & 0xffffffff) != 40) return 4;
    return 0;
}
#if (EMEDIUMTYPE) != 0x7c
#error probe
#endif
long check63() {
    unsigned long value;
    value = EMEDIUMTYPE;
    if ((value >> 32) != 0) return 3;
    if ((value & 0xffffffff) != 124) return 4;
    return 0;
}
#if (EMFILE) != 0x18
#error probe
#endif
long check64() {
    unsigned long value;
    value = EMFILE;
    if ((value >> 32) != 0) return 3;
    if ((value & 0xffffffff) != 24) return 4;
    return 0;
}
#if (EMLINK) != 0x1f
#error probe
#endif
long check65() {
    unsigned long value;
    value = EMLINK;
    if ((value >> 32) != 0) return 3;
    if ((value & 0xffffffff) != 31) return 4;
    return 0;
}
#if (EMSGSIZE) != 0x5a
#error probe
#endif
long check66() {
    unsigned long value;
    value = EMSGSIZE;
    if ((value >> 32) != 0) return 3;
    if ((value & 0xffffffff) != 90) return 4;
    return 0;
}
#if (EMULTIHOP) != 0x48
#error probe
#endif
long check67() {
    unsigned long value;
    value = EMULTIHOP;
    if ((value >> 32) != 0) return 3;
    if ((value & 0xffffffff) != 72) return 4;
    return 0;
}
#if (ENAMETOOLONG) != 0x24
#error probe
#endif
long check68() {
    unsigned long value;
    value = ENAMETOOLONG;
    if ((value >> 32) != 0) return 3;
    if ((value & 0xffffffff) != 36) return 4;
    return 0;
}
#if (ENAVAIL) != 0x77
#error probe
#endif
long check69() {
    unsigned long value;
    value = ENAVAIL;
    if ((value >> 32) != 0) return 3;
    if ((value & 0xffffffff) != 119) return 4;
    return 0;
}
#if (ENETDOWN) != 0x64
#error probe
#endif
long check70() {
    unsigned long value;
    value = ENETDOWN;
    if ((value >> 32) != 0) return 3;
    if ((value & 0xffffffff) != 100) return 4;
    return 0;
}
#if (ENETRESET) != 0x66
#error probe
#endif
long check71() {
    unsigned long value;
    value = ENETRESET;
    if ((value >> 32) != 0) return 3;
    if ((value & 0xffffffff) != 102) return 4;
    return 0;
}
#if (ENETUNREACH) != 0x65
#error probe
#endif
long check72() {
    unsigned long value;
    value = ENETUNREACH;
    if ((value >> 32) != 0) return 3;
    if ((value & 0xffffffff) != 101) return 4;
    return 0;
}
#if (ENFILE) != 0x17
#error probe
#endif
long check73() {
    unsigned long value;
    value = ENFILE;
    if ((value >> 32) != 0) return 3;
    if ((value & 0xffffffff) != 23) return 4;
    return 0;
}
#if (ENOANO) != 0x37
#error probe
#endif
long check74() {
    unsigned long value;
    value = ENOANO;
    if ((value >> 32) != 0) return 3;
    if ((value & 0xffffffff) != 55) return 4;
    return 0;
}
#if (ENOBUFS) != 0x69
#error probe
#endif
long check75() {
    unsigned long value;
    value = ENOBUFS;
    if ((value >> 32) != 0) return 3;
    if ((value & 0xffffffff) != 105) return 4;
    return 0;
}
#if (ENOCSI) != 0x32
#error probe
#endif
long check76() {
    unsigned long value;
    value = ENOCSI;
    if ((value >> 32) != 0) return 3;
    if ((value & 0xffffffff) != 50) return 4;
    return 0;
}
#if (ENODATA) != 0x3d
#error probe
#endif
long check77() {
    unsigned long value;
    value = ENODATA;
    if ((value >> 32) != 0) return 3;
    if ((value & 0xffffffff) != 61) return 4;
    return 0;
}
#if (ENODEV) != 0x13
#error probe
#endif
long check78() {
    unsigned long value;
    value = ENODEV;
    if ((value >> 32) != 0) return 3;
    if ((value & 0xffffffff) != 19) return 4;
    return 0;
}
#if (ENOENT) != 0x2
#error probe
#endif
long check79() {
    unsigned long value;
    value = ENOENT;
    if ((value >> 32) != 0) return 3;
    if ((value & 0xffffffff) != 2) return 4;
    return 0;
}
#if (ENOEXEC) != 0x8
#error probe
#endif
long check80() {
    unsigned long value;
    value = ENOEXEC;
    if ((value >> 32) != 0) return 3;
    if ((value & 0xffffffff) != 8) return 4;
    return 0;
}
#if (ENOKEY) != 0x7e
#error probe
#endif
long check81() {
    unsigned long value;
    value = ENOKEY;
    if ((value >> 32) != 0) return 3;
    if ((value & 0xffffffff) != 126) return 4;
    return 0;
}
#if (ENOLCK) != 0x25
#error probe
#endif
long check82() {
    unsigned long value;
    value = ENOLCK;
    if ((value >> 32) != 0) return 3;
    if ((value & 0xffffffff) != 37) return 4;
    return 0;
}
#if (ENOLINK) != 0x43
#error probe
#endif
long check83() {
    unsigned long value;
    value = ENOLINK;
    if ((value >> 32) != 0) return 3;
    if ((value & 0xffffffff) != 67) return 4;
    return 0;
}
#if (ENOMEDIUM) != 0x7b
#error probe
#endif
long check84() {
    unsigned long value;
    value = ENOMEDIUM;
    if ((value >> 32) != 0) return 3;
    if ((value & 0xffffffff) != 123) return 4;
    return 0;
}
#if (ENOMEM) != 0xc
#error probe
#endif
long check85() {
    unsigned long value;
    value = ENOMEM;
    if ((value >> 32) != 0) return 3;
    if ((value & 0xffffffff) != 12) return 4;
    return 0;
}
#if (ENOMSG) != 0x2a
#error probe
#endif
long check86() {
    unsigned long value;
    value = ENOMSG;
    if ((value >> 32) != 0) return 3;
    if ((value & 0xffffffff) != 42) return 4;
    return 0;
}
#if (ENONET) != 0x40
#error probe
#endif
long check87() {
    unsigned long value;
    value = ENONET;
    if ((value >> 32) != 0) return 3;
    if ((value & 0xffffffff) != 64) return 4;
    return 0;
}
#if (ENOPKG) != 0x41
#error probe
#endif
long check88() {
    unsigned long value;
    value = ENOPKG;
    if ((value >> 32) != 0) return 3;
    if ((value & 0xffffffff) != 65) return 4;
    return 0;
}
#if (ENOPROTOOPT) != 0x5c
#error probe
#endif
long check89() {
    unsigned long value;
    value = ENOPROTOOPT;
    if ((value >> 32) != 0) return 3;
    if ((value & 0xffffffff) != 92) return 4;
    return 0;
}
#if (ENOSPC) != 0x1c
#error probe
#endif
long check90() {
    unsigned long value;
    value = ENOSPC;
    if ((value >> 32) != 0) return 3;
    if ((value & 0xffffffff) != 28) return 4;
    return 0;
}
#if (ENOSR) != 0x3f
#error probe
#endif
long check91() {
    unsigned long value;
    value = ENOSR;
    if ((value >> 32) != 0) return 3;
    if ((value & 0xffffffff) != 63) return 4;
    return 0;
}
#if (ENOSTR) != 0x3c
#error probe
#endif
long check92() {
    unsigned long value;
    value = ENOSTR;
    if ((value >> 32) != 0) return 3;
    if ((value & 0xffffffff) != 60) return 4;
    return 0;
}
#if (ENOSYS) != 0x26
#error probe
#endif
long check93() {
    unsigned long value;
    value = ENOSYS;
    if ((value >> 32) != 0) return 3;
    if ((value & 0xffffffff) != 38) return 4;
    return 0;
}
#if (ENOTBLK) != 0xf
#error probe
#endif
long check94() {
    unsigned long value;
    value = ENOTBLK;
    if ((value >> 32) != 0) return 3;
    if ((value & 0xffffffff) != 15) return 4;
    return 0;
}
#if (ENOTCONN) != 0x6b
#error probe
#endif
long check95() {
    unsigned long value;
    value = ENOTCONN;
    if ((value >> 32) != 0) return 3;
    if ((value & 0xffffffff) != 107) return 4;
    return 0;
}
#if (ENOTDIR) != 0x14
#error probe
#endif
long check96() {
    unsigned long value;
    value = ENOTDIR;
    if ((value >> 32) != 0) return 3;
    if ((value & 0xffffffff) != 20) return 4;
    return 0;
}
#if (ENOTEMPTY) != 0x27
#error probe
#endif
long check97() {
    unsigned long value;
    value = ENOTEMPTY;
    if ((value >> 32) != 0) return 3;
    if ((value & 0xffffffff) != 39) return 4;
    return 0;
}
#if (ENOTNAM) != 0x76
#error probe
#endif
long check98() {
    unsigned long value;
    value = ENOTNAM;
    if ((value >> 32) != 0) return 3;
    if ((value & 0xffffffff) != 118) return 4;
    return 0;
}
#if (ENOTRECOVERABLE) != 0x83
#error probe
#endif
long check99() {
    unsigned long value;
    value = ENOTRECOVERABLE;
    if ((value >> 32) != 0) return 3;
    if ((value & 0xffffffff) != 131) return 4;
    return 0;
}
#if (ENOTSOCK) != 0x58
#error probe
#endif
long check100() {
    unsigned long value;
    value = ENOTSOCK;
    if ((value >> 32) != 0) return 3;
    if ((value & 0xffffffff) != 88) return 4;
    return 0;
}
#if (ENOTTY) != 0x19
#error probe
#endif
long check101() {
    unsigned long value;
    value = ENOTTY;
    if ((value >> 32) != 0) return 3;
    if ((value & 0xffffffff) != 25) return 4;
    return 0;
}
#if (ENOTUNIQ) != 0x4c
#error probe
#endif
long check102() {
    unsigned long value;
    value = ENOTUNIQ;
    if ((value >> 32) != 0) return 3;
    if ((value & 0xffffffff) != 76) return 4;
    return 0;
}
#if (ENXIO) != 0x6
#error probe
#endif
long check103() {
    unsigned long value;
    value = ENXIO;
    if ((value >> 32) != 0) return 3;
    if ((value & 0xffffffff) != 6) return 4;
    return 0;
}
#if (EOF) != (-0-1)
#error probe
#endif
long check104() {
    unsigned long value;
    value = EOF;
    if ((value >> 32) != 4294967295) return 3;
    if ((value & 0xffffffff) != 4294967295) return 4;
    return 0;
}
#if (EOPNOTSUPP) != 0x5f
#error probe
#endif
long check105() {
    unsigned long value;
    value = EOPNOTSUPP;
    if ((value >> 32) != 0) return 3;
    if ((value & 0xffffffff) != 95) return 4;
    return 0;
}
#if (EOVERFLOW) != 0x4b
#error probe
#endif
long check106() {
    unsigned long value;
    value = EOVERFLOW;
    if ((value >> 32) != 0) return 3;
    if ((value & 0xffffffff) != 75) return 4;
    return 0;
}
#if (EOWNERDEAD) != 0x82
#error probe
#endif
long check107() {
    unsigned long value;
    value = EOWNERDEAD;
    if ((value >> 32) != 0) return 3;
    if ((value & 0xffffffff) != 130) return 4;
    return 0;
}
#if (EPERM) != 0x1
#error probe
#endif
long check108() {
    unsigned long value;
    value = EPERM;
    if ((value >> 32) != 0) return 3;
    if ((value & 0xffffffff) != 1) return 4;
    return 0;
}
#if (EPFNOSUPPORT) != 0x60
#error probe
#endif
long check109() {
    unsigned long value;
    value = EPFNOSUPPORT;
    if ((value >> 32) != 0) return 3;
    if ((value & 0xffffffff) != 96) return 4;
    return 0;
}
#if (EPIPE) != 0x20
#error probe
#endif
long check110() {
    unsigned long value;
    value = EPIPE;
    if ((value >> 32) != 0) return 3;
    if ((value & 0xffffffff) != 32) return 4;
    return 0;
}
#if (EPROTO) != 0x47
#error probe
#endif
long check111() {
    unsigned long value;
    value = EPROTO;
    if ((value >> 32) != 0) return 3;
    if ((value & 0xffffffff) != 71) return 4;
    return 0;
}
#if (EPROTONOSUPPORT) != 0x5d
#error probe
#endif
long check112() {
    unsigned long value;
    value = EPROTONOSUPPORT;
    if ((value >> 32) != 0) return 3;
    if ((value & 0xffffffff) != 93) return 4;
    return 0;
}
#if (EPROTOTYPE) != 0x5b
#error probe
#endif
long check113() {
    unsigned long value;
    value = EPROTOTYPE;
    if ((value >> 32) != 0) return 3;
    if ((value & 0xffffffff) != 91) return 4;
    return 0;
}
#if (ERANGE) != 0x22
#error probe
#endif
long check114() {
    unsigned long value;
    value = ERANGE;
    if ((value >> 32) != 0) return 3;
    if ((value & 0xffffffff) != 34) return 4;
    return 0;
}
#if (EREMCHG) != 0x4e
#error probe
#endif
long check115() {
    unsigned long value;
    value = EREMCHG;
    if ((value >> 32) != 0) return 3;
    if ((value & 0xffffffff) != 78) return 4;
    return 0;
}
#if (EREMOTE) != 0x42
#error probe
#endif
long check116() {
    unsigned long value;
    value = EREMOTE;
    if ((value >> 32) != 0) return 3;
    if ((value & 0xffffffff) != 66) return 4;
    return 0;
}
#if (EREMOTEIO) != 0x79
#error probe
#endif
long check117() {
    unsigned long value;
    value = EREMOTEIO;
    if ((value >> 32) != 0) return 3;
    if ((value & 0xffffffff) != 121) return 4;
    return 0;
}
#if (ERESTART) != 0x55
#error probe
#endif
long check118() {
    unsigned long value;
    value = ERESTART;
    if ((value >> 32) != 0) return 3;
    if ((value & 0xffffffff) != 85) return 4;
    return 0;
}
#if (ERFKILL) != 0x84
#error probe
#endif
long check119() {
    unsigned long value;
    value = ERFKILL;
    if ((value >> 32) != 0) return 3;
    if ((value & 0xffffffff) != 132) return 4;
    return 0;
}
#if (EROFS) != 0x1e
#error probe
#endif
long check120() {
    unsigned long value;
    value = EROFS;
    if ((value >> 32) != 0) return 3;
    if ((value & 0xffffffff) != 30) return 4;
    return 0;
}
#if (ESHUTDOWN) != 0x6c
#error probe
#endif
long check121() {
    unsigned long value;
    value = ESHUTDOWN;
    if ((value >> 32) != 0) return 3;
    if ((value & 0xffffffff) != 108) return 4;
    return 0;
}
#if (ESOCKTNOSUPPORT) != 0x5e
#error probe
#endif
long check122() {
    unsigned long value;
    value = ESOCKTNOSUPPORT;
    if ((value >> 32) != 0) return 3;
    if ((value & 0xffffffff) != 94) return 4;
    return 0;
}
#if (ESPIPE) != 0x1d
#error probe
#endif
long check123() {
    unsigned long value;
    value = ESPIPE;
    if ((value >> 32) != 0) return 3;
    if ((value & 0xffffffff) != 29) return 4;
    return 0;
}
#if (ESRCH) != 0x3
#error probe
#endif
long check124() {
    unsigned long value;
    value = ESRCH;
    if ((value >> 32) != 0) return 3;
    if ((value & 0xffffffff) != 3) return 4;
    return 0;
}
#if (ESRMNT) != 0x45
#error probe
#endif
long check125() {
    unsigned long value;
    value = ESRMNT;
    if ((value >> 32) != 0) return 3;
    if ((value & 0xffffffff) != 69) return 4;
    return 0;
}
#if (ESTALE) != 0x74
#error probe
#endif
long check126() {
    unsigned long value;
    value = ESTALE;
    if ((value >> 32) != 0) return 3;
    if ((value & 0xffffffff) != 116) return 4;
    return 0;
}
#if (ESTRPIPE) != 0x56
#error probe
#endif
long check127() {
    unsigned long value;
    value = ESTRPIPE;
    if ((value >> 32) != 0) return 3;
    if ((value & 0xffffffff) != 86) return 4;
    return 0;
}
#if (ETIME) != 0x3e
#error probe
#endif
long check128() {
    unsigned long value;
    value = ETIME;
    if ((value >> 32) != 0) return 3;
    if ((value & 0xffffffff) != 62) return 4;
    return 0;
}
#if (ETIMEDOUT) != 0x6e
#error probe
#endif
long check129() {
    unsigned long value;
    value = ETIMEDOUT;
    if ((value >> 32) != 0) return 3;
    if ((value & 0xffffffff) != 110) return 4;
    return 0;
}
#if (ETOOMANYREFS) != 0x6d
#error probe
#endif
long check130() {
    unsigned long value;
    value = ETOOMANYREFS;
    if ((value >> 32) != 0) return 3;
    if ((value & 0xffffffff) != 109) return 4;
    return 0;
}
#if (ETXTBSY) != 0x1a
#error probe
#endif
long check131() {
    unsigned long value;
    value = ETXTBSY;
    if ((value >> 32) != 0) return 3;
    if ((value & 0xffffffff) != 26) return 4;
    return 0;
}
#if (EUCLEAN) != 0x75
#error probe
#endif
long check132() {
    unsigned long value;
    value = EUCLEAN;
    if ((value >> 32) != 0) return 3;
    if ((value & 0xffffffff) != 117) return 4;
    return 0;
}
#if (EUNATCH) != 0x31
#error probe
#endif
long check133() {
    unsigned long value;
    value = EUNATCH;
    if ((value >> 32) != 0) return 3;
    if ((value & 0xffffffff) != 49) return 4;
    return 0;
}
#if (EUSERS) != 0x57
#error probe
#endif
long check134() {
    unsigned long value;
    value = EUSERS;
    if ((value >> 32) != 0) return 3;
    if ((value & 0xffffffff) != 87) return 4;
    return 0;
}
#if (EWOULDBLOCK) != 0xb
#error probe
#endif
long check135() {
    unsigned long value;
    value = EWOULDBLOCK;
    if ((value >> 32) != 0) return 3;
    if ((value & 0xffffffff) != 11) return 4;
    return 0;
}
#if (EXDEV) != 0x12
#error probe
#endif
long check136() {
    unsigned long value;
    value = EXDEV;
    if ((value >> 32) != 0) return 3;
    if ((value & 0xffffffff) != 18) return 4;
    return 0;
}
#if (EXFULL) != 0x36
#error probe
#endif
long check137() {
    unsigned long value;
    value = EXFULL;
    if ((value >> 32) != 0) return 3;
    if ((value & 0xffffffff) != 54) return 4;
    return 0;
}
#if (INT16_MAX) != 0x7fff
#error probe
#endif
long check138() {
    unsigned long value;
    value = INT16_MAX;
    if ((value >> 32) != 0) return 3;
    if ((value & 0xffffffff) != 32767) return 4;
    return 0;
}
#if (INT16_MIN) != (-32767-1)
#error probe
#endif
long check139() {
    unsigned long value;
    value = INT16_MIN;
    if ((value >> 32) != 4294967295) return 3;
    if ((value & 0xffffffff) != 4294934528) return 4;
    return 0;
}
#if (INT32_MAX) != 0x7fffffff
#error probe
#endif
long check140() {
    unsigned long value;
    value = INT32_MAX;
    if ((value >> 32) != 0) return 3;
    if ((value & 0xffffffff) != 2147483647) return 4;
    return 0;
}
#if (INT32_MIN) != (-2147483647-1)
#error probe
#endif
long check141() {
    unsigned long value;
    value = INT32_MIN;
    if ((value >> 32) != 4294967295) return 3;
    if ((value & 0xffffffff) != 2147483648) return 4;
    return 0;
}
#if (INT64_MAX) != 0x7fffffffffffffff
#error probe
#endif
long check142() {
    unsigned long value;
    value = INT64_MAX;
    if ((value >> 32) != 2147483647) return 3;
    if ((value & 0xffffffff) != 4294967295) return 4;
    return 0;
}
#if (INT64_MIN) != (-9223372036854775807-1)
#error probe
#endif
long check143() {
    unsigned long value;
    value = INT64_MIN;
    if ((value >> 32) != 2147483648) return 3;
    if ((value & 0xffffffff) != 0) return 4;
    return 0;
}
#if (INTMAX_MAX) != 0x7fffffffffffffff
#error probe
#endif
long check144() {
    unsigned long value;
    value = INTMAX_MAX;
    if ((value >> 32) != 2147483647) return 3;
    if ((value & 0xffffffff) != 4294967295) return 4;
    return 0;
}
#if (INTMAX_MIN) != (-9223372036854775807-1)
#error probe
#endif
long check145() {
    unsigned long value;
    value = INTMAX_MIN;
    if ((value >> 32) != 2147483648) return 3;
    if ((value & 0xffffffff) != 0) return 4;
    return 0;
}
#if (INTPTR_MAX) != 0x7fffffffffffffff
#error probe
#endif
long check146() {
    unsigned long value;
    value = INTPTR_MAX;
    if ((value >> 32) != 2147483647) return 3;
    if ((value & 0xffffffff) != 4294967295) return 4;
    return 0;
}
#if (INTPTR_MIN) != (-9223372036854775807-1)
#error probe
#endif
long check147() {
    unsigned long value;
    value = INTPTR_MIN;
    if ((value >> 32) != 2147483648) return 3;
    if ((value & 0xffffffff) != 0) return 4;
    return 0;
}
#if (INT_LEAST16_MAX) != 0x7fff
#error probe
#endif
long check148() {
    unsigned long value;
    value = INT_LEAST16_MAX;
    if ((value >> 32) != 0) return 3;
    if ((value & 0xffffffff) != 32767) return 4;
    return 0;
}
#if (INT_LEAST16_MIN) != (-32767-1)
#error probe
#endif
long check149() {
    unsigned long value;
    value = INT_LEAST16_MIN;
    if ((value >> 32) != 4294967295) return 3;
    if ((value & 0xffffffff) != 4294934528) return 4;
    return 0;
}
#if (INT_LEAST32_MAX) != 0x7fffffff
#error probe
#endif
long check150() {
    unsigned long value;
    value = INT_LEAST32_MAX;
    if ((value >> 32) != 0) return 3;
    if ((value & 0xffffffff) != 2147483647) return 4;
    return 0;
}
#if (INT_LEAST32_MIN) != (-2147483647-1)
#error probe
#endif
long check151() {
    unsigned long value;
    value = INT_LEAST32_MIN;
    if ((value >> 32) != 4294967295) return 3;
    if ((value & 0xffffffff) != 2147483648) return 4;
    return 0;
}
#if (INT_LEAST64_MAX) != 0x7fffffffffffffff
#error probe
#endif
long check152() {
    unsigned long value;
    value = INT_LEAST64_MAX;
    if ((value >> 32) != 2147483647) return 3;
    if ((value & 0xffffffff) != 4294967295) return 4;
    return 0;
}
#if (INT_LEAST64_MIN) != (-9223372036854775807-1)
#error probe
#endif
long check153() {
    unsigned long value;
    value = INT_LEAST64_MIN;
    if ((value >> 32) != 2147483648) return 3;
    if ((value & 0xffffffff) != 0) return 4;
    return 0;
}
#if (INT_MAX) != 0x7fffffff
#error probe
#endif
long check154() {
    unsigned long value;
    value = INT_MAX;
    if ((value >> 32) != 0) return 3;
    if ((value & 0xffffffff) != 2147483647) return 4;
    return 0;
}
#if (INT_MIN) != (-2147483647-1)
#error probe
#endif
long check155() {
    unsigned long value;
    value = INT_MIN;
    if ((value >> 32) != 4294967295) return 3;
    if ((value & 0xffffffff) != 2147483648) return 4;
    return 0;
}
#if (LONG_MAX) != 0x7fffffffffffffff
#error probe
#endif
long check156() {
    unsigned long value;
    value = LONG_MAX;
    if ((value >> 32) != 2147483647) return 3;
    if ((value & 0xffffffff) != 4294967295) return 4;
    return 0;
}
#if (LONG_MIN) != (-9223372036854775807-1)
#error probe
#endif
long check157() {
    unsigned long value;
    value = LONG_MIN;
    if ((value >> 32) != 2147483648) return 3;
    if ((value & 0xffffffff) != 0) return 4;
    return 0;
}
#if (NULL) != 0x0
#error probe
#endif
long check158() {
    unsigned long value;
    value = NULL;
    if ((value >> 32) != 0) return 3;
    if ((value & 0xffffffff) != 0) return 4;
    return 0;
}
#if (PTRDIFF_MAX) != 0x7fffffffffffffff
#error probe
#endif
long check159() {
    unsigned long value;
    value = PTRDIFF_MAX;
    if ((value >> 32) != 2147483647) return 3;
    if ((value & 0xffffffff) != 4294967295) return 4;
    return 0;
}
#if (PTRDIFF_MIN) != (-9223372036854775807-1)
#error probe
#endif
long check160() {
    unsigned long value;
    value = PTRDIFF_MIN;
    if ((value >> 32) != 2147483648) return 3;
    if ((value & 0xffffffff) != 0) return 4;
    return 0;
}
#if (SCHAR_MAX) != 0x7f
#error probe
#endif
long check161() {
    unsigned long value;
    value = SCHAR_MAX;
    if ((value >> 32) != 0) return 3;
    if ((value & 0xffffffff) != 127) return 4;
    return 0;
}
#if (SCHAR_MIN) != (-127-1)
#error probe
#endif
long check162() {
    unsigned long value;
    value = SCHAR_MIN;
    if ((value >> 32) != 4294967295) return 3;
    if ((value & 0xffffffff) != 4294967168) return 4;
    return 0;
}
#if (SHRT_MAX) != 0x7fff
#error probe
#endif
long check163() {
    unsigned long value;
    value = SHRT_MAX;
    if ((value >> 32) != 0) return 3;
    if ((value & 0xffffffff) != 32767) return 4;
    return 0;
}
#if (SHRT_MIN) != (-32767-1)
#error probe
#endif
long check164() {
    unsigned long value;
    value = SHRT_MIN;
    if ((value >> 32) != 4294967295) return 3;
    if ((value & 0xffffffff) != 4294934528) return 4;
    return 0;
}
#if (UCHAR_MAX) != 0xff
#error probe
#endif
long check165() {
    unsigned long value;
    value = UCHAR_MAX;
    if ((value >> 32) != 0) return 3;
    if ((value & 0xffffffff) != 255) return 4;
    return 0;
}
#if (UINT16_MAX) != 0xffff
#error probe
#endif
long check166() {
    unsigned long value;
    value = UINT16_MAX;
    if ((value >> 32) != 0) return 3;
    if ((value & 0xffffffff) != 65535) return 4;
    return 0;
}
#if (UINT8_MAX) != 0xff
#error probe
#endif
long check167() {
    unsigned long value;
    value = UINT8_MAX;
    if ((value >> 32) != 0) return 3;
    if ((value & 0xffffffff) != 255) return 4;
    return 0;
}
#if (UINT_LEAST16_MAX) != 0xffff
#error probe
#endif
long check168() {
    unsigned long value;
    value = UINT_LEAST16_MAX;
    if ((value >> 32) != 0) return 3;
    if ((value & 0xffffffff) != 65535) return 4;
    return 0;
}
#if (UINT_LEAST8_MAX) != 0xff
#error probe
#endif
long check169() {
    unsigned long value;
    value = UINT_LEAST8_MAX;
    if ((value >> 32) != 0) return 3;
    if ((value & 0xffffffff) != 255) return 4;
    return 0;
}
#if (USHRT_MAX) != 0xffff
#error probe
#endif
long check170() {
    unsigned long value;
    value = USHRT_MAX;
    if ((value >> 32) != 0) return 3;
    if ((value & 0xffffffff) != 65535) return 4;
    return 0;
}
#if (__bool_true_false_are_defined) != 0x1
#error probe
#endif
long check171() {
    unsigned long value;
    value = __bool_true_false_are_defined;
    if ((value >> 32) != 0) return 3;
    if ((value & 0xffffffff) != 1) return 4;
    return 0;
}
#if (false) != 0x0
#error probe
#endif
long check172() {
    unsigned long value;
    value = false;
    if ((value >> 32) != 0) return 3;
    if ((value & 0xffffffff) != 0) return 4;
    return 0;
}
long check173() {
    int16_t x;
    x = -1;
    if (sizeof(int16_t) != 2) return 1;
    if ((x < 0) != 1) return 2;
    return 0;
}
long check174() {
    int32_t x;
    x = -1;
    if (sizeof(int32_t) != 4) return 1;
    if ((x < 0) != 1) return 2;
    return 0;
}
long check175() {
    int64_t x;
    x = -1;
    if (sizeof(int64_t) != 8) return 1;
    if ((x < 0) != 1) return 2;
    return 0;
}
long check176() {
    int_least16_t x;
    x = -1;
    if (sizeof(int_least16_t) != 2) return 1;
    if ((x < 0) != 1) return 2;
    return 0;
}
long check177() {
    int_least32_t x;
    x = -1;
    if (sizeof(int_least32_t) != 4) return 1;
    if ((x < 0) != 1) return 2;
    return 0;
}
long check178() {
    int_least64_t x;
    x = -1;
    if (sizeof(int_least64_t) != 8) return 1;
    if ((x < 0) != 1) return 2;
    return 0;
}
long check179() {
    intmax_t x;
    x = -1;
    if (sizeof(intmax_t) != 8) return 1;
    if ((x < 0) != 1) return 2;
    return 0;
}
long check180() {
    intptr_t x;
    x = -1;
    if (sizeof(intptr_t) != 8) return 1;
    if ((x < 0) != 1) return 2;
    return 0;
}
long check181() {
    ptrdiff_t x;
    x = -1;
    if (sizeof(ptrdiff_t) != 8) return 1;
    if ((x < 0) != 1) return 2;
    return 0;
}
long check182() {
    size_t x;
    x = -1;
    if (sizeof(size_t) != 8) return 1;
    if ((x < 0) != 0) return 2;
    return 0;
}
long check183() {
    ssize_t x;
    x = -1;
    if (sizeof(ssize_t) != 8) return 1;
    if ((x < 0) != 1) return 2;
    return 0;
}
#if (true) != 0x1
#error probe
#endif
long check184() {
    unsigned long value;
    value = true;
    if ((value >> 32) != 0) return 3;
    if ((value & 0xffffffff) != 1) return 4;
    return 0;
}
long check185() {
    uint16_t x;
    x = -1;
    if (sizeof(uint16_t) != 2) return 1;
    if ((x < 0) != 0) return 2;
    return 0;
}
long check186() {
    uint32_t x;
    x = -1;
    if (sizeof(uint32_t) != 4) return 1;
    if ((x < 0) != 0) return 2;
    return 0;
}
long check187() {
    uint64_t x;
    x = -1;
    if (sizeof(uint64_t) != 8) return 1;
    if ((x < 0) != 0) return 2;
    return 0;
}
long check188() {
    uint8_t x;
    x = -1;
    if (sizeof(uint8_t) != 1) return 1;
    if ((x < 0) != 0) return 2;
    return 0;
}
long check189() {
    uint_least16_t x;
    x = -1;
    if (sizeof(uint_least16_t) != 2) return 1;
    if ((x < 0) != 0) return 2;
    return 0;
}
long check190() {
    uint_least32_t x;
    x = -1;
    if (sizeof(uint_least32_t) != 4) return 1;
    if ((x < 0) != 0) return 2;
    return 0;
}
long check191() {
    uint_least64_t x;
    x = -1;
    if (sizeof(uint_least64_t) != 8) return 1;
    if ((x < 0) != 0) return 2;
    return 0;
}
long check192() {
    uint_least8_t x;
    x = -1;
    if (sizeof(uint_least8_t) != 1) return 1;
    if ((x < 0) != 0) return 2;
    return 0;
}
long check193() {
    uintmax_t x;
    x = -1;
    if (sizeof(uintmax_t) != 8) return 1;
    if ((x < 0) != 0) return 2;
    return 0;
}
long check194() {
    uintptr_t x;
    x = -1;
    if (sizeof(uintptr_t) != 8) return 1;
    if ((x < 0) != 0) return 2;
    return 0;
}
long main() {
    if (check1()) return 1;
    if (check2()) return 2;
    if (check3()) return 3;
    if (check4()) return 4;
    if (check5()) return 5;
    if (check6()) return 6;
    if (check7()) return 7;
    if (check8()) return 8;
    if (check9()) return 9;
    if (check10()) return 10;
    if (check11()) return 11;
    if (check12()) return 12;
    if (check13()) return 13;
    if (check14()) return 14;
    if (check15()) return 15;
    if (check16()) return 16;
    if (check17()) return 17;
    if (check18()) return 18;
    if (check19()) return 19;
    if (check20()) return 20;
    if (check21()) return 21;
    if (check22()) return 22;
    if (check23()) return 23;
    if (check24()) return 24;
    if (check25()) return 25;
    if (check26()) return 26;
    if (check27()) return 27;
    if (check28()) return 28;
    if (check29()) return 29;
    if (check30()) return 30;
    if (check31()) return 31;
    if (check32()) return 32;
    if (check33()) return 33;
    if (check34()) return 34;
    if (check35()) return 35;
    if (check36()) return 36;
    if (check37()) return 37;
    if (check38()) return 38;
    if (check39()) return 39;
    if (check40()) return 40;
    if (check41()) return 41;
    if (check42()) return 42;
    if (check43()) return 43;
    if (check44()) return 44;
    if (check45()) return 45;
    if (check46()) return 46;
    if (check47()) return 47;
    if (check48()) return 48;
    if (check49()) return 49;
    if (check50()) return 50;
    if (check51()) return 51;
    if (check52()) return 52;
    if (check53()) return 53;
    if (check54()) return 54;
    if (check55()) return 55;
    if (check56()) return 56;
    if (check57()) return 57;
    if (check58()) return 58;
    if (check59()) return 59;
    if (check60()) return 60;
    if (check61()) return 61;
    if (check62()) return 62;
    if (check63()) return 63;
    if (check64()) return 64;
    if (check65()) return 65;
    if (check66()) return 66;
    if (check67()) return 67;
    if (check68()) return 68;
    if (check69()) return 69;
    if (check70()) return 70;
    if (check71()) return 71;
    if (check72()) return 72;
    if (check73()) return 73;
    if (check74()) return 74;
    if (check75()) return 75;
    if (check76()) return 76;
    if (check77()) return 77;
    if (check78()) return 78;
    if (check79()) return 79;
    if (check80()) return 80;
    if (check81()) return 81;
    if (check82()) return 82;
    if (check83()) return 83;
    if (check84()) return 84;
    if (check85()) return 85;
    if (check86()) return 86;
    if (check87()) return 87;
    if (check88()) return 88;
    if (check89()) return 89;
    if (check90()) return 90;
    if (check91()) return 91;
    if (check92()) return 92;
    if (check93()) return 93;
    if (check94()) return 94;
    if (check95()) return 95;
    if (check96()) return 96;
    if (check97()) return 97;
    if (check98()) return 98;
    if (check99()) return 99;
    if (check100()) return 100;
    if (check101()) return 101;
    if (check102()) return 102;
    if (check103()) return 103;
    if (check104()) return 104;
    if (check105()) return 105;
    if (check106()) return 106;
    if (check107()) return 107;
    if (check108()) return 108;
    if (check109()) return 109;
    if (check110()) return 110;
    if (check111()) return 111;
    if (check112()) return 112;
    if (check113()) return 113;
    if (check114()) return 114;
    if (check115()) return 115;
    if (check116()) return 116;
    if (check117()) return 117;
    if (check118()) return 118;
    if (check119()) return 119;
    if (check120()) return 120;
    if (check121()) return 121;
    if (check122()) return 122;
    if (check123()) return 123;
    if (check124()) return 124;
    if (check125()) return 125;
    if (check126()) return 126;
    if (check127()) return 127;
    if (check128()) return 128;
    if (check129()) return 129;
    if (check130()) return 130;
    if (check131()) return 131;
    if (check132()) return 132;
    if (check133()) return 133;
    if (check134()) return 134;
    if (check135()) return 135;
    if (check136()) return 136;
    if (check137()) return 137;
    if (check138()) return 138;
    if (check139()) return 139;
    if (check140()) return 140;
    if (check141()) return 141;
    if (check142()) return 142;
    if (check143()) return 143;
    if (check144()) return 144;
    if (check145()) return 145;
    if (check146()) return 146;
    if (check147()) return 147;
    if (check148()) return 148;
    if (check149()) return 149;
    if (check150()) return 150;
    if (check151()) return 151;
    if (check152()) return 152;
    if (check153()) return 153;
    if (check154()) return 154;
    if (check155()) return 155;
    if (check156()) return 156;
    if (check157()) return 157;
    if (check158()) return 158;
    if (check159()) return 159;
    if (check160()) return 160;
    if (check161()) return 161;
    if (check162()) return 162;
    if (check163()) return 163;
    if (check164()) return 164;
    if (check165()) return 165;
    if (check166()) return 166;
    if (check167()) return 167;
    if (check168()) return 168;
    if (check169()) return 169;
    if (check170()) return 170;
    if (check171()) return 171;
    if (check172()) return 172;
    if (check173()) return 173;
    if (check174()) return 174;
    if (check175()) return 175;
    if (check176()) return 176;
    if (check177()) return 177;
    if (check178()) return 178;
    if (check179()) return 179;
    if (check180()) return 180;
    if (check181()) return 181;
    if (check182()) return 182;
    if (check183()) return 183;
    if (check184()) return 184;
    if (check185()) return 185;
    if (check186()) return 186;
    if (check187()) return 187;
    if (check188()) return 188;
    if (check189()) return 189;
    if (check190()) return 190;
    if (check191()) return 191;
    if (check192()) return 192;
    if (check193()) return 193;
    if (check194()) return 194;
    return 0;
}
