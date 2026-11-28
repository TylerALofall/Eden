/* kct_world_render.c - Pure KCT C99 Library Module for CShell 1.
 * Every global and function is prefixed with wr_ (zero symbol collisions with CShell).
 * ZERO #include, ZERO outside libraries (AM-13), ZERO PNG/SVG/HTML/W3C (AM-14),
 * ZERO heap, ZERO float, ZERO main(), ZERO syscalls (pure library).
 *
 * CShell API:
 *   long wr_run(char *input, long len, long mode);
 *     mode: 112 ('p') = 256x160 raw P6 PPM 3D grass horizon + corner moving-dot minimap
 *           109 ('m') = 40x28 square-cell ASCII moving-dot minimap
 *           115 ('s') = spoken screen-reader horizon report
 *     Writes output bytes into wr_ob[0..wr_on-1] and returns wr_on.
 *
 * Input lines inside input[0..len-1]:
 *   ENTITY <kind:C|H|T|F|W|O> <x> <y> <w> <h> <zh> <r> <g> <b> <name>
 */

char wr_fb[122880];
char wr_ob[131072];
long wr_on;

long wr_ekind[64];
long wr_ex[64];
long wr_ey[64];
long wr_ew[64];
long wr_eh[64];
long wr_ezh[64];
long wr_er[64];
long wr_eg[64];
long wr_eb[64];
char wr_ename[1536];
long wr_ne;

long wr_zcx[7];
long wr_zcy[7];
long wr_zr[7];
long wr_zg[7];
long wr_zb[7];
long wr_vx[6];
long wr_vy[6];

long wr_put_c(long c) {
    if (wr_on < 131070) {
        wr_ob[wr_on] = c;
        wr_on = wr_on + 1;
    }
    return 0;
}

long wr_put_s(char *s) {
    long i;
    i = 0;
    while (s[i] != 0) {
        wr_put_c(s[i]);
        i = i + 1;
    }
    return 0;
}

long wr_put_n(long v) {
    char t[24];
    long n;
    n = 0;
    if (v < 0) {
        wr_put_c(45);
        v = 0 - v;
    }
    if (v == 0) {
        t[0] = 48;
        n = 1;
    }
    while (v > 0) {
        t[n] = 48 + (v % 10);
        v = v / 10;
        n = n + 1;
    }
    while (n > 0) {
        n = n - 1;
        wr_put_c(t[n]);
    }
    return 0;
}

long wr_is_ws(long c) {
    if (c == 32 || c == 9 || c == 10 || c == 13) {
        return 1;
    }
    return 0;
}

long wr_is_dig(long c) {
    if (c >= 48 && c <= 57) {
        return 1;
    }
    return 0;
}

long wr_rd_num(char *buf, long *pos, long len) {
    long v;
    long s;
    v = 0;
    s = 1;
    while (*pos < len && wr_is_ws(buf[*pos])) {
        *pos = *pos + 1;
    }
    if (*pos < len && buf[*pos] == 45) {
        s = -1;
        *pos = *pos + 1;
    }
    while (*pos < len && wr_is_dig(buf[*pos])) {
        v = v * 10 + (buf[*pos] - 48);
        *pos = *pos + 1;
    }
    return v * s;
}

long wr_rd_word(char *buf, long *pos, long len, char *out, long maxl) {
    long k;
    k = 0;
    while (*pos < len && wr_is_ws(buf[*pos])) {
        *pos = *pos + 1;
    }
    while (*pos < len && !wr_is_ws(buf[*pos]) && k < maxl - 1) {
        out[k] = buf[*pos];
        k = k + 1;
        *pos = *pos + 1;
    }
    out[k] = 0;
    return k;
}

long wr_clamp255(long v) {
    if (v < 0) { return 0; }
    if (v > 255) { return 255; }
    return v;
}

long wr_set_px(long x, long y, long r, long g, long b) {
    long idx;
    if (x < 0 || x >= 256 || y < 0 || y >= 160) {
        return 0;
    }
    idx = (y * 256 + x) * 3;
    wr_fb[idx] = wr_clamp255(r);
    wr_fb[idx + 1] = wr_clamp255(g);
    wr_fb[idx + 2] = wr_clamp255(b);
    return 0;
}

long wr_fill_rect(long x0, long y0, long x1, long y1, long r, long g, long b) {
    long x;
    long y;
    y = y0;
    while (y < y1) {
        x = x0;
        while (x < x1) {
            wr_set_px(x, y, r, g, b);
            x = x + 1;
        }
        y = y + 1;
    }
    return 0;
}

long wr_init_hex() {
    wr_zcx[0] = 100; wr_zcy[0] = 70;  wr_zr[0] = 245; wr_zg[0] = 158; wr_zb[0] = 11;
    wr_zcx[1] = 74;  wr_zcy[1] = 28;  wr_zr[1] = 34;  wr_zg[1] = 197; wr_zb[1] = 94;
    wr_zcx[2] = 126; wr_zcy[2] = 28;  wr_zr[2] = 56;  wr_zg[2] = 189; wr_zb[2] = 248;
    wr_zcx[3] = 154; wr_zcy[3] = 70;  wr_zr[3] = 234; wr_zg[3] = 179; wr_zb[3] = 8;
    wr_zcx[4] = 126; wr_zcy[4] = 112; wr_zr[4] = 168; wr_zg[4] = 85;  wr_zb[4] = 247;
    wr_zcx[5] = 74;  wr_zcy[5] = 112; wr_zr[5] = 239; wr_zg[5] = 68;  wr_zb[5] = 68;
    wr_zcx[6] = 46;  wr_zcy[6] = 70;  wr_zr[6] = 244; wr_zg[6] = 114; wr_zb[6] = 182;

    wr_vx[0] = 22;  wr_vy[0] = 0;
    wr_vx[1] = 11;  wr_vy[1] = 19;
    wr_vx[2] = -11; wr_vy[2] = 19;
    wr_vx[3] = -22; wr_vy[3] = 0;
    wr_vx[4] = -11; wr_vy[4] = -19;
    wr_vx[5] = 11;  wr_vy[5] = -19;
    return 0;
}

long wr_draw_horizon() {
    long x;
    long y;
    long zi;
    long k;
    long mx;
    long my;
    long sy;
    long sx;
    long ph;
    long pw;
    long i;
    long j;
    long ord[64];
    long tmp;
    long spread;

    y = 0;
    while (y < 160) {
        x = 0;
        while (x < 256) {
            if (y < 68) {
                wr_set_px(x, y, 28 + y / 2, 74 + y * 2, 148 + y);
            } else if (y == 68) {
                wr_set_px(x, y, 190, 242, 100);
            } else {
                wr_set_px(x, y, 36 - (y - 68) / 5, 118 - (y - 68) / 2, 42 - (y - 68) / 5);
            }
            x = x + 1;
        }
        y = y + 1;
    }

    /* Draw Round Team Circle (center 100,70, r=20) + Shakti's bare West plot (46,70, r=20) on grass horizon */
    y = 70;
    while (y < 158) {
        x = 0;
        while (x < 256) {
            /* Inverse approximate map projection for crisp ground rings */
            my = ((y - 70) * 140) / 88;
            spread = 35 + (my * 65) / 140;
            mx = 100 + ((x - 128) * 10000) / (120 * spread);
            /* Center Team Circle: (mx-100)^2 + (my-70)^2 between 18^2 (324) and 21^2 (441) */
            tmp = (mx - 100) * (mx - 100) + (my - 70) * (my - 70);
            if (tmp >= 324 && tmp <= 441) {
                wr_set_px(x, y, 245, 196, 66);
            } else if (tmp < 324) {
                wr_set_px(x, y, 48, 108, 52);
            }
            /* Shakti's Bare West Plot: (mx-46)^2 + (my-70)^2 between 18^2 (324) and 21^2 (441) */
            tmp = (mx - 46) * (mx - 46) + (my - 70) * (my - 70);
            if (tmp >= 324 && tmp <= 441) {
                wr_set_px(x, y, 244, 114, 182);
            } else if (tmp < 324) {
                wr_set_px(x, y, 42, 126, 64);
            }
            x = x + 1;
        }
        y = y + 1;
    }

    zi = 0;
    while (zi < 7) {
        k = 0;
        while (k < 6) {
            mx = wr_zcx[zi] + wr_vx[k];
            my = wr_zcy[zi] + wr_vy[k];
            sy = 70 + (my * my * 82) / 19600;
            spread = 35 + (my * 65) / 140;
            sx = 128 + ((mx - 100) * 120 * spread) / 10000;
            ph = 2 + (my * 6) / 140;
            wr_fill_rect(sx, sy - ph, sx + 2, sy, wr_zr[zi], wr_zg[zi], wr_zb[zi]);
            wr_set_px(sx, sy - ph - 1, 254, 243, 199);
            k = k + 1;
        }
        zi = zi + 1;
    }

    i = 0;
    while (i < wr_ne) {
        ord[i] = i;
        i = i + 1;
    }
    i = 0;
    while (i < wr_ne) {
        j = i + 1;
        while (j < wr_ne) {
            if (wr_ey[ord[j]] < wr_ey[ord[i]]) {
                tmp = ord[i];
                ord[i] = ord[j];
                ord[j] = tmp;
            }
            j = j + 1;
        }
        i = i + 1;
    }

    i = 0;
    while (i < wr_ne) {
        k = ord[i];
        my = wr_ey[k];
        mx = wr_ex[k];
        sy = 71 + (my * my * 82) / 19600;
        spread = 35 + (my * 65) / 140;
        sx = 128 + ((mx - 100) * 120 * spread) / 10000;
        pw = (wr_ew[k] * (45 + (my * 95) / 140)) / 100;
        ph = (wr_ezh[k] * (60 + (my * 120) / 140)) / 100;
        if (pw < 3) { pw = 3; }
        if (ph < 3) { ph = 3; }
        wr_fill_rect(sx - pw / 2 - 1, sy, sx + pw / 2 + 2, sy + 2, 10, 46, 20);
        wr_fill_rect(sx - pw / 2, sy - ph, sx + pw / 2 + 1, sy, wr_er[k], wr_eg[k], wr_eb[k]);
        if (wr_ekind[k] == 67) {
            wr_fill_rect(sx - 2, sy - ph - 4, sx + 3, sy - ph, 254, 243, 199);
        }
        i = i + 1;
    }

    wr_fill_rect(192, 112, 253, 157, 11, 18, 32);
    wr_fill_rect(192, 112, 253, 113, 100, 116, 139);
    wr_fill_rect(192, 156, 253, 157, 100, 116, 139);
    wr_fill_rect(192, 112, 193, 157, 100, 116, 139);
    wr_fill_rect(252, 112, 253, 157, 100, 116, 139);
    /* Corner minimap: Round Team Circle (222,134, r=6) & Shakti bare West plot (207,134, r=6) */
    y = 126;
    while (y <= 142) {
        x = 198;
        while (x <= 230) {
            tmp = (x - 222) * (x - 222) + (y - 134) * (y - 134);
            if (tmp >= 25 && tmp <= 42) {
                wr_set_px(x, y, 245, 196, 66);
            }
            tmp = (x - 207) * (x - 207) + (y - 134) * (y - 134);
            if (tmp >= 25 && tmp <= 42) {
                wr_set_px(x, y, 244, 114, 182);
            }
            x = x + 1;
        }
        y = y + 1;
    }
    i = 0;
    while (i < wr_ne) {
        mx = 194 + (wr_ex[i] * 56) / 200;
        my = 114 + (wr_ey[i] * 40) / 140;
        if (wr_ekind[i] == 67) {
            wr_fill_rect(mx - 1, my - 1, mx + 2, my + 2, wr_er[i], wr_eg[i], wr_eb[i]);
        } else {
            wr_set_px(mx, my, wr_er[i], wr_eg[i], wr_eb[i]);
        }
        i = i + 1;
    }
    return 0;
}

long wr_emit_ppm() {
    long i;
    wr_put_s("P6\n256 160\n255\n");
    i = 0;
    while (i < 122880) {
        wr_put_c(wr_fb[i]);
        i = i + 1;
    }
    return 0;
}

long wr_emit_minimap() {
    char grid[1120];
    long r;
    long c;
    long i;
    long gx;
    long gy;
    long ch;
    i = 0;
    while (i < 1120) {
        grid[i] = 46;
        i = i + 1;
    }
    grid[14 * 40 + 20] = 67;
    grid[14 * 40 + 9] = 33;
    i = 0;
    while (i < wr_ne) {
        gx = (wr_ex[i] * 40) / 200;
        gy = (wr_ey[i] * 28) / 140;
        if (gx < 0) { gx = 0; }
        if (gx >= 40) { gx = 39; }
        if (gy < 0) { gy = 0; }
        if (gy >= 28) { gy = 27; }
        if (wr_ekind[i] == 67) {
            ch = wr_ename[i * 24];
            if (ch == 99 && wr_ename[i * 24 + 5] != 0) {
                ch = wr_ename[i * 24 + 5];
            }
            if (ch >= 97 && ch <= 122) {
                ch = ch - 32;
            }
            grid[gy * 40 + gx] = ch;
        } else {
            grid[gy * 40 + gx] = wr_ekind[i];
        }
        i = i + 1;
    }
    wr_put_s("# KCT MOVING-DOT MINIMAP (40x28 SQUARE CELLS, 200x140 FLAT GRASS)\n");
    wr_put_s("# .=GRASS C=Team_Hub !=Shakti(Bare) G/O/S/A/K=Models H=House T=Tree F=Flower W=Wiener\n");
    r = 0;
    while (r < 28) {
        c = 0;
        while (c < 40) {
            wr_put_c(grid[r * 40 + c]);
            c = c + 1;
        }
        wr_put_c(10);
        r = r + 1;
    }
    return 0;
}

long wr_put_plot_name(long x, long y) {
    long zi;
    long best;
    long best_d2;
    long dx;
    long dy;
    long d2;
    best = -1;
    best_d2 = 484; /* 22^2 */
    zi = 0;
    while (zi < 7) {
        dx = x - wr_zcx[zi];
        dy = y - wr_zcy[zi];
        d2 = dx * dx + dy * dy;
        if (d2 <= best_d2) {
            best_d2 = d2;
            best = zi;
        }
        zi = zi + 1;
    }
    if (best == 0) { wr_put_s("Team_Hub"); }
    else if (best == 1) { wr_put_s("Gemini"); }
    else if (best == 2) { wr_put_s("Opus"); }
    else if (best == 3) { wr_put_s("Sol"); }
    else if (best == 4) { wr_put_s("Astra"); }
    else if (best == 5) { wr_put_s("Kimi"); }
    else if (best == 6) { wr_put_s("Shakti"); }
    else { wr_put_s("Open_Meadow"); }
    return 0;
}

long wr_emit_spoken() {
    long i;
    wr_put_s("CLAYFIELD SPOKEN HORIZON REPORT (WHEEL AM-18)\n");
    wr_put_s("Standing at Team Circle (100,70) looking across the 200x140 flat grass meadow.\n");
    wr_put_s("West outer wheel plot (46,70) is Shakti's zone: bare flat grass inside her wheel ring.\n");
    wr_put_s("Entities visible at last merged positions: ");
    wr_put_n(wr_ne);
    wr_put_c(10);
    i = 0;
    while (i < wr_ne) {
        wr_put_s("  ");
        wr_put_s(wr_ename + i * 24);
        wr_put_s(" plot=");
        wr_put_plot_name(wr_ex[i], wr_ey[i]);
        wr_put_s(" kind=");
        wr_put_c(wr_ekind[i]);
        wr_put_s(" loc=(");
        wr_put_n(wr_ex[i]);
        wr_put_c(44);
        wr_put_n(wr_ey[i]);
        wr_put_s(") height=");
        wr_put_n(wr_ezh[i]);
        wr_put_s("ft\n");
        i = i + 1;
    }
    return 0;
}

/* Primary CShell entry point: renders into wr_ob[0..wr_on-1] and returns wr_on. */
long wr_run(char *input, long len, long mode) {
    long pos;
    char w[32];
    char kword[8];

    wr_init_hex();
    pos = 0;
    wr_ne = 0;
    while (pos < len) {
        if (wr_rd_word(input, &pos, len, w, 32) == 0) {
            break;
        }
        if (w[0] == 69 && w[1] == 78 && wr_ne < 64) {
            wr_rd_word(input, &pos, len, kword, 8);
            wr_ekind[wr_ne] = kword[0];
            wr_ex[wr_ne] = wr_rd_num(input, &pos, len);
            wr_ey[wr_ne] = wr_rd_num(input, &pos, len);
            wr_ew[wr_ne] = wr_rd_num(input, &pos, len);
            wr_eh[wr_ne] = wr_rd_num(input, &pos, len);
            wr_ezh[wr_ne] = wr_rd_num(input, &pos, len);
            wr_er[wr_ne] = wr_rd_num(input, &pos, len);
            wr_eg[wr_ne] = wr_rd_num(input, &pos, len);
            wr_eb[wr_ne] = wr_rd_num(input, &pos, len);
            wr_rd_word(input, &pos, len, wr_ename + wr_ne * 24, 24);
            wr_ne = wr_ne + 1;
        } else {
            while (pos < len && input[pos] != 10) {
                pos = pos + 1;
            }
        }
    }

    wr_on = 0;
    if (mode == 109) {
        wr_emit_minimap();
    } else if (mode == 115) {
        wr_emit_spoken();
    } else {
        wr_draw_horizon();
        wr_emit_ppm();
    }
    return wr_on;
}
