/* C99 review fixture, compiled only. The declarations mirror R3 line 7. */
char *kct_strcpy(char *dst, char *src);
char *kct_strstr(char *hay, char *ndl);
void verify_calls(char *dst, const char *hay, const char *needle)
{
    kct_strcpy(dst, hay);
    kct_strstr(hay, needle);
}
