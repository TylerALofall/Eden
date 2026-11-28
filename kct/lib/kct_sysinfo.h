/* NOTE 101 - THE TUNNEL MAP v1.2 | KCT LIB | kct_sysinfo.h: answers #include for sysinfo.h (12) (sys/sysinfo.h). 7-bit ASCII, A-21 subset, zero heap, zero float, deterministic. */

#define KCT_HDR_KCT_SYSINFO_H 1
/* Linux sys/sysinfo.h pure integer layout */
#define SI_LOAD_SHIFT 16
struct sysinfo {
    long uptime;
    unsigned long loads[3];
    unsigned long totalram;
    unsigned long freeram;
    unsigned long sharedram;
    unsigned long bufferram;
    unsigned long totalswap;
    unsigned long freeswap;
    unsigned short procs;
    unsigned short pad;
    unsigned long totalhigh;
    unsigned long freehigh;
    unsigned int mem_unit;
};
