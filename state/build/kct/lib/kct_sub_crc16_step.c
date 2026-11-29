/* G053 crc16_step - Pure KCT C99 Atom (Gemini Turn 4, 2026-11-28) */
long fn_crc16_step(long x) {
    long crc;
    long i;
    crc = (x & 255) << 8;
    i = 0;
    while (i < 8) {
        if ((crc & 32768) != 0) {
            crc = ((crc << 1) ^ 4129) & 65535;
        } else {
            crc = (crc << 1) & 65535;
        }
        i = i + 1;
    }
    return crc;
}
