/* Host fixture generator. With no arguments emit the 1 MiB specimen. */
#include <stdio.h>
#include <string.h>
int main(int argc, char **argv)
{
    const char *mode = argc == 2 ? argv[1] : "mib";
    unsigned long i, length = 1048576;
    int byte;
    if (argc > 2) return 2;
    if (!strcmp(mode,"all")) length = 256;
    else if (!strcmp(mode,"high")) length = 130;
    else if (!strcmp(mode,"minus")) length = 4095;
    else if (!strcmp(mode,"exact")) length = 4096;
    else if (!strcmp(mode,"plus")) length = 4097;
    else if (!strcmp(mode,"long")) length = 10003;
    else if (strcmp(mode,"mib")) return 2;
    for (i=0; i<length; i++) {
        if (!strcmp(mode,"all")) byte = (int)i;
        else if (!strcmp(mode,"high")) byte = i==0 || i==129 ? 32 : (int)(127+i);
        else if (!strcmp(mode,"mib")) byte = (int)((i*73+i/257)%256);
        else byte = 'x';
        if (putchar(byte)==EOF) return 1;
    }
    return fflush(stdout)==EOF;
}
