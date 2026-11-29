long fn_px_edge_pair(long x)
{
    return ((x & 255) - ((x >> 8) & 255) + 256) >> 1;
}
