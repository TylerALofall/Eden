/* NOTE 101 - THE TUNNEL MAP v1.2 | KCT LIB | kct_gshadow.h: answers #include for gshadow.h (16). 7-bit ASCII, A-21 subset, zero heap, zero float, deterministic. */

#define KCT_HDR_KCT_GSHADOW_H 1
/* Linux gshadow.h sgrp record layout */
struct sgrp {
    char *sg_namp;
    char *sg_passwd;
    char **sg_adm;
    char **sg_mem;
};
