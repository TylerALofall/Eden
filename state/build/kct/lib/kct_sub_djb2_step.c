/* G062 djb2_step - Pure KCT C99 Atom (Gemini Turn 5, 2026-11-28) */
long fn_djb2_step(long x) {
    long h;
    h = 5381;
    h = ((h << 5) + h) + (x & 255);
    return (h & 16777215) + 26000;
}
