#ifndef KCT_ZIP_H
#define KCT_ZIP_H

long sys_read(long fd, char *buf, long n);
long sys_open(char *path, long flags, long mode);
long sys_close(long fd);
long sys_write(long fd, char *buf, long n);

/* Original four in-memory calls (unchanged) */
long kz_load(char *path, char *buf, long cap);
long kz_count(char *z, long n);
long kz_name(char *z, long n, long i, char *dst, long cap);
long kz_get(char *z, long n, long i, char *dst, long cap);

/* Streaming two-pass reader (ported from junzip_nomalloc + P1-P3 + Addendum 1 A-G) */
long kzs_open(char *path);
long kzs_count(void);
long kzs_name(long i, char *dst, long cap);
long kzs_usize(long i);
long kzs_csize(long i);
long kzs_crc(long i);
long kzs_walk_begin(char *path);
long kzs_walk_order(long pos);
long kzs_walk_read_mem(long idx, char *dst, long cap);
long kzs_walk_read_fd(long idx, long out_fd);
long kzs_walk_read_null(long idx);
long kzs_walk_end(void);
long kzs_get_mem(char *path, long idx, char *dst, long cap);

#endif
