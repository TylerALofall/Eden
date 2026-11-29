long fn_px_edge_strength(long x)
{
    long offset;
    offset = (x & 255) - 128;
    if (offset < 0) offset = 0 - offset;
    if (offset == 128) return 255;
    return offset * 2;
}
