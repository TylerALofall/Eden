/* Unfold one 32-slot beat into a triangular wing pose, from 0 to 16. */
long fn_sol_wing_lift(long sample)
{
    long slot;
    if (sample < 0) return -1;
    slot = sample % 32;
    if (slot > 16) return 32 - slot;
    return slot;
}
