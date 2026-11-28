/* lamp_glow - the script the caliper lamp (O002) runs. No atom record of its own on purpose: it tests the menu rule
   (a script with no atom record earns no script silver). One whole-number action: x XOR 85. */
long fn_lamp_glow(long x)
{
    return x ^ 85;
}
