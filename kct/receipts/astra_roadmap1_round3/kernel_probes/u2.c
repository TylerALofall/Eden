#include <linux/stat.h>
extern int printf(const char *, ...);
int main(void) {
 printf("S_IFBLK %ld\n",(long)S_IFBLK);
 printf("S_IFCHR %ld\n",(long)S_IFCHR);
 printf("S_IFDIR %ld\n",(long)S_IFDIR);
 printf("S_IFIFO %ld\n",(long)S_IFIFO);
 printf("S_IFLNK %ld\n",(long)S_IFLNK);
 printf("S_IFMT %ld\n",(long)S_IFMT);
 printf("S_IFREG %ld\n",(long)S_IFREG);
 printf("S_IFSOCK %ld\n",(long)S_IFSOCK);
 printf("S_IRGRP %ld\n",(long)S_IRGRP);
 printf("S_IROTH %ld\n",(long)S_IROTH);
 printf("S_IRUSR %ld\n",(long)S_IRUSR);
 printf("S_IRWXG %ld\n",(long)S_IRWXG);
 printf("S_IRWXO %ld\n",(long)S_IRWXO);
 printf("S_IRWXU %ld\n",(long)S_IRWXU);
 printf("S_ISGID %ld\n",(long)S_ISGID);
 printf("S_ISUID %ld\n",(long)S_ISUID);
 printf("S_IWGRP %ld\n",(long)S_IWGRP);
 printf("S_IWOTH %ld\n",(long)S_IWOTH);
 printf("S_IWUSR %ld\n",(long)S_IWUSR);
 printf("S_IXGRP %ld\n",(long)S_IXGRP);
 printf("S_IXOTH %ld\n",(long)S_IXOTH);
 printf("S_IXUSR %ld\n",(long)S_IXUSR);
 return 0;
}
