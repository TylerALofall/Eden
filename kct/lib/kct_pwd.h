/* NOTE 101 - THE TUNNEL MAP v1.2 | KCT LIB | kct_pwd.h: answers #include for pwd.h (26). 7-bit ASCII, A-21 subset, zero heap, zero float, deterministic. */

#define KCT_HDR_KCT_PWD_H 1
/* POSIX pwd.h passwd entry layout */
struct passwd {
    char *pw_name;
    char *pw_passwd;
    unsigned int pw_uid;
    unsigned int pw_gid;
    char *pw_gecos;
    char *pw_dir;
    char *pw_shell;
};
