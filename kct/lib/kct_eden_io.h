#ifndef SOL_EDEN_IO
#define SOL_EDEN_IO
long sys_read(long fd, char *bytes, long count);
long sys_write(long fd, char *bytes, long count);
long sys_open(char *path, long flags, long mode);
long sys_close(long fd);
#endif
