/* kmain.c - Pure KCT C99 Shakti Gate 3 boot verifier (zero casts, zero stdint.h).
 *
 * Fixed physical layout:
 *   0x00102000 (1056768): mailbox long mb[1] -> mb[0] = light_len
 *   0x00103000 (1060864): COM1 output buffer (null-terminated)
 *   0x00400000 (4194304): Light (.text + .rodata of kmain.elf)
 *   0x00420000 (4325376): Immutable Dark (.shakti_night = ~Light)
 * Returns 0 if Light/Dark covenant holds, 1 on tamper/mismatch.
 */
#include "kct_elf_gate.c"

long km_app(char *dst, long at, char *s)
{
    long i;
    i = 0;
    while (s[i]) { dst[at] = s[i]; at++; i++; }
    dst[at] = 0;
    return at;
}

long km_apphex(char *dst, long at, long v)
{
    char *hx;
    long s;
    long idx;
    hx = "0123456789ABCDEF";
    s = 60;
    while (s >= 0) {
        idx = (v >> s) & 15;
        dst[at] = hx[idx];
        at++;
        s = s - 4;
    }
    dst[at] = 0;
    return at;
}

long kct_gate3_check(long light_len, char *light_p, char *night_p, char *out_p)
{
    long bad_pos;
    long off;
    long mask;
    long pos;

    if (light_len <= 0) {
        km_app(out_p, 0, "PANIC: reason=ELF_GATE_BAD_LENGTH\n");
        return 1;
    }
    bad_pos = elf_verify_range(light_p, night_p, light_len);
    if (bad_pos != 0) {
        off = bad_pos - 1;
        mask = (255 - ((night_p[off] & 255) ^ (light_p[off] & 255))) & 255;
        pos = 0;
        pos = km_app(out_p, pos, "ELF_GATE: TAMPER_DETECTED offset=0x");
        pos = km_apphex(out_p, pos, off);
        pos = km_app(out_p, pos, " mask=0x");
        pos = km_apphex(out_p, pos, mask);
        km_app(out_p, pos, "\nPANIC: reason=ELF_GATE_LIGHT_DARK_MISMATCH\n");
        return 1;
    }
    pos = 0;
    pos = km_app(out_p, pos, "ELF_GATE: LIGHT_DARK=OK bytes=0x");
    pos = km_apphex(out_p, pos, light_len);
    km_app(out_p, pos, "\n");
    return 0;
}

long main(void)
{
    long *mb;
    char *light_p;
    char *night_p;
    char *out_p;
    long light_len;
    long r;

    mb = 0;
    mb = mb + (1056768 / 8);
    light_p = 0;
    light_p = light_p + 4194304;
    night_p = 0;
    night_p = night_p + 4325376;
    out_p = 0;
    out_p = out_p + 1060864;
    light_len = mb[0];

    r = kct_gate3_check(light_len, light_p, night_p, out_p);
    return r;
}
