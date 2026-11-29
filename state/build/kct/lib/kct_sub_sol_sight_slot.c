/* Map a nonnegative sight sample index to its slot in a 32-slot beat. */
long fn_sol_sight_slot(long sample)
{
    if (sample < 0) return -1;
    return sample % 32;
}
