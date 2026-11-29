/* Convert signed hundredth-foot substeps to a containing whole-foot cell. */
long fn_sol_floor_feet(long substeps)
{
    long feet;
    feet = substeps / 100;
    if (substeps % 100 < 0) return feet - 1;
    return feet;
}
