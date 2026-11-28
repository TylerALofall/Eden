#include <linux/fadvise.h>
extern int printf(const char *, ...);
int main(void) {
 printf("POSIX_FADV_DONTNEED %ld\n",(long)POSIX_FADV_DONTNEED);
 printf("POSIX_FADV_NOREUSE %ld\n",(long)POSIX_FADV_NOREUSE);
 printf("POSIX_FADV_NORMAL %ld\n",(long)POSIX_FADV_NORMAL);
 printf("POSIX_FADV_RANDOM %ld\n",(long)POSIX_FADV_RANDOM);
 printf("POSIX_FADV_SEQUENTIAL %ld\n",(long)POSIX_FADV_SEQUENTIAL);
 printf("POSIX_FADV_WILLNEED %ld\n",(long)POSIX_FADV_WILLNEED);
 return 0;
}
