/* NOTE 101 - THE TUNNEL MAP v1.2 | KCT LIB | TEST EQUIPMENT ONLY (A-22), never lineage: the outside oracle for library batch 3 - GNU's C library in the C locale (setlocale never called), hosted gcc build; prints the lines of kct/lib/tests/ctype_driver.c */
#include <ctype.h>
#include <stdio.h>

int main(void)
{
    int c;
    for (c = -1; c < 256; c++) {
        printf("C %d %d %d %d %d\n", c, isspace(c) != 0, isdigit(c) != 0, tolower(c), toupper(c));
    }
    return 0;
}
