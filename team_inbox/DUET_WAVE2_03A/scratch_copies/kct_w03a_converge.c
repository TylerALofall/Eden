/* kct_shakti_converge.c - WO-C1: Shakti S3 sensory convergence and release gate */
/* Releases ("CONVERGENCE_NOW") only when in_use == 1, queued_mask == req_mask,
 * taken == 0, held == 0, and S2 pos64 has reached the group's moment slot.
 * Refuses incomplete, held, already-taken, or premature groups with zero mutation.
 * 7-bit ASCII, zero casts, zero heap, whole numbers only.
 */




unsigned long g_released_count;
unsigned long g_refused_count;

int req_mask_valid(unsigned long m)
{
    unsigned long one;
    unsigned long six;
    unsigned long seven;

    one = 1;
    six = 6;
    seven = 7;

    if (m == one) {
        return 1;
    }
    if (m == six) {
        return 1;
    }
    if (m == seven) {
        return 1;
    }
    return 0;
}

/* 03A scratch addition: a group's window read from the Q core's own storage (stored pos64 / 2 of its lowest queued lane), in place of C1's manually filled g_grp_window */
unsigned long s3_group_window(unsigned long grp)
{
    unsigned long lane;
    unsigned long three;
    unsigned long one;
    unsigned long two;
    unsigned long bit;
    unsigned long slot;

    one = 1;
    two = 2;
    three = 3;
    lane = 0;
    while (lane < three) {
        bit = one << lane;
        if ((g_grp_q_mask[grp] & bit) != 0) {
            slot = (grp * three) + lane;
            return g_part_pos64[slot] / two;
        }
        lane = lane + 1;
    }
    return 0;
}

int group_ready_at(unsigned long grp, unsigned long pos64)
{
    unsigned long one;
    unsigned long two;
    unsigned long zero;
    unsigned long u64_max;
    unsigned long max_win;
    unsigned long req;
    unsigned long win;
    unsigned long min_pos;

    one = 1;
    two = 2;
    zero = 0;
    u64_max = zero - one;
    max_win = (u64_max - one) / two;

    if (g_grp_in_use[grp] == 0) {
        return 0;
    }
    req = g_grp_req_mask[grp];
    if (req_mask_valid(req) == 0) {
        return 0;
    }
    if (g_grp_taken[grp] != 0) {
        return 0;
    }
    if (g_grp_held[grp] != 0) {
        return 0;
    }
    if (g_grp_q_mask[grp] != req) {
        return 0;
    }

    win = s3_group_window(grp);
    if (win > max_win) {
        return 0;
    }
    if (req == one) {
        min_pos = win * two;
    } else {
        min_pos = (win * two) + one;
    }
    if (pos64 < min_pos) {
        return 0;
    }
    return 1;
}

int shakti_converge_group(unsigned long grp, unsigned long *out_order, unsigned long *out_mask, unsigned long *out_pos64)
{
    unsigned long pos_box[4];
    unsigned long four;
    int pst;

    four = 4;
    if (grp >= four) {
        g_refused_count = g_refused_count + 1;
        return 0;
    }
    if (out_order == 0) {
        g_refused_count = g_refused_count + 1;
        return 0;
    }
    if (out_mask == 0) {
        g_refused_count = g_refused_count + 1;
        return 0;
    }
    if (out_pos64 == 0) {
        g_refused_count = g_refused_count + 1;
        return 0;
    }

    pos_box[0] = 0;
    pst = shakti_clock_pos64(pos_box);
    if (pst != 0) {
        g_refused_count = g_refused_count + 1;
        return 0;
    }

    if (group_ready_at(grp, pos_box[0]) == 0) {
        g_refused_count = g_refused_count + 1;
        return 0;
    }

    g_grp_taken[grp] = 1;
    g_released_count = g_released_count + 1;
    out_order[0] = g_grp_order[grp];
    out_mask[0] = g_grp_q_mask[grp];
    out_pos64[0] = pos_box[0];
    return 1;
}

int shakti_converge_next(unsigned long *out_grp, unsigned long *out_order, unsigned long *out_mask, unsigned long *out_pos64)
{
    unsigned long pos_box[4];
    unsigned long i;
    unsigned long four;
    unsigned long best_grp;
    unsigned long best_ord;
    int pst;
    int found;

    four = 4;
    if (out_grp == 0) {
        g_refused_count = g_refused_count + 1;
        return 0;
    }
    if (out_order == 0) {
        g_refused_count = g_refused_count + 1;
        return 0;
    }
    if (out_mask == 0) {
        g_refused_count = g_refused_count + 1;
        return 0;
    }
    if (out_pos64 == 0) {
        g_refused_count = g_refused_count + 1;
        return 0;
    }

    pos_box[0] = 0;
    pst = shakti_clock_pos64(pos_box);
    if (pst != 0) {
        g_refused_count = g_refused_count + 1;
        return 0;
    }

    found = 0;
    best_grp = four;
    best_ord = 0;
    i = 0;
    while (i < four) {
        if (group_ready_at(i, pos_box[0]) == 1) {
            if (found == 0) {
                found = 1;
                best_grp = i;
                best_ord = g_grp_order[i];
            } else {
                if (g_grp_order[i] < best_ord) {
                    best_grp = i;
                    best_ord = g_grp_order[i];
                }
            }
        }
        i = i + 1;
    }

    if (found == 0) {
        g_refused_count = g_refused_count + 1;
        return 0;
    }

    out_grp[0] = best_grp;
    return shakti_converge_group(best_grp, out_order, out_mask, out_pos64);
}

