#include <errno.h>
#include <sys/stat.h>
#include <unistd.h>
struct kct_obj { char *base; unsigned long cap; };
long kct_fdinfo(int fd, struct kct_obj *out)
{
    struct stat st;
    unsigned long size;
    if (!out || !out->base) return -4101;
    if (out->cap < 9) return -4102;
    if (fstat(fd, &st)) return -errno;
    out->base[0] = S_ISREG(st.st_mode) ? 1 : S_ISFIFO(st.st_mode) ? 2 : 3;
    size = S_ISREG(st.st_mode) ? (unsigned long)st.st_size : 0;
    for (int i=1; i<=8; ++i) {
        out->base[i] = (char)(size & 255);
        size >>= 8;
    }
    return 0;
}
long sys_read(long fd, char *buf, long n) { return read(fd,buf,n); }
long sys_write(long fd, char *buf, long n) { return write(fd,buf,n); }
long blind_main(void);
int main(void) { return (int)blind_main(); }
