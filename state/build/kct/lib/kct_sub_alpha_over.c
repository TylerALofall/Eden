/* G045 alpha_over - Pure KCT C99 Atom (Gemini Turn 4, 2026-11-28) */
long fn_alpha_over(long x) {
    long a;
    long fg;
    long bg;
    a = x & 255;
    fg = (x * 3 + 29) & 255;
    bg = 180;
    return ((fg * a) + (bg * (255 - a))) / 255 + 12000;
}
