#include <linux/fs.h>
extern int printf(const char *, ...);
int main(void) {
 printf("SEEK_CUR %ld\n",(long)SEEK_CUR);
 printf("SEEK_END %ld\n",(long)SEEK_END);
 printf("SEEK_SET %ld\n",(long)SEEK_SET);
 return 0;
}
