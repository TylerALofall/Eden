/* animal_chicken_vermilion.c - Lantern Hearth build (K3, 2026-11-28)
 * CShell 15 contract: long fn_<name>(long x), no static, no UL.
 */
long animal_chicken_vermilion(long x)
{
    unsigned long b = (unsigned long)x & 255;
    return (long)(b ^ 10007);
}
