/* G006 crc8_step - Pure KCT C99 Atom (CRC-8-CCITT 0x07, Gemini Turn 2) */
long fn_crc8_step(long x) {
    long c;
    long i;
    c = x & 255;
    i = 0;
    while (i < 8) {
        if ((c & 128) != 0) {
            c = ((c << 1) ^ 7) & 255;
        } else {
            c = (c << 1) & 255;
        }
        i = i + 1;
    }
    return c;
}
