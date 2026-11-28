#include <stdio.h>
#include <stddef.h>
#include <sys/stat.h>
#include <sys/syscall.h>
int main(void)
{
    printf("sizeof(struct stat)=%zu\n", sizeof(struct stat));
    printf("offsetof st_mode=%zu size=%zu\n", offsetof(struct stat, st_mode), sizeof(((struct stat *)0)->st_mode));
    printf("offsetof st_size=%zu size=%zu\n", offsetof(struct stat, st_size), sizeof(((struct stat *)0)->st_size));
    printf("S_IFMT=0%o S_IFREG=0%o S_IFIFO=0%o S_IFCHR=0%o S_IFSOCK=0%o\n", S_IFMT, S_IFREG, S_IFIFO, S_IFCHR, S_IFSOCK);
    printf("SYS_fstat=%d\n", SYS_fstat);
    return 0;
}
