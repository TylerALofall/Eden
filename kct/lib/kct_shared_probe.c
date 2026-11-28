/* Standalone probe driver linked by #include with the reviewed submission. */
#include "eden_io.h"

long sol_eval(long input);

int main(void)
{
    char byte[1];
    char answer[8];
    unsigned long value;
    long beat;
    long result;
    long i;
    long sent;
    beat = 0;
    while (beat < 7) {
        result = sys_read(0, byte, 1);
        if (result != 1) return 2;
        value = (unsigned long)sol_eval(byte[0] & 255);
        i = 0;
        while (i < 8) {
            answer[i] = (char)(value & 255);
            value = value >> 8;
            i++;
        }
        sent = 0;
        while (sent < 8) {
            result = sys_write(1, answer + sent, 8 - sent);
            if (result <= 0) return 3;
            sent = sent + result;
        }
        beat++;
    }
    if (sys_read(0, byte, 1) != 0) return 2;
    return 0;
}
