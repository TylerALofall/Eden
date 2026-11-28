#include <string.h>
void verify_standard_calls(char *dst, const char *hay, const char *needle)
{
    strcpy(dst, hay);
    (void)strstr(hay, needle);
}
