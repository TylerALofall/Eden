#ifndef KCT_ZIP_H
#define KCT_ZIP_H

long sys_read(long fd, char *buf, long n);
long sys_open(char *path, long flags, long mode);
long sys_close(long fd);

long kz_load(char *path, char *buf, long cap);
long kz_count(char *z, long n);
long kz_name(char *z, long n, long i, char *dst, long cap);
long kz_get(char *z, long n, long i, char *dst, long cap);

#endif
