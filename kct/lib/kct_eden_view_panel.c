/* P02 chrome and north-up radar. Text uses the same visible placements. */
void ev_glyph(long x, long y, long c, long s, long rgb)
{
    char *font;
    long i;
    font = "0111010001100011111110001100011000111110100011000111110100011000111110011111000010000100001000010000011111111010001100011000110001100011111011111100001000011110100001000011111111111000010000111101000010000100000111110000100001011110001100010111110001100011000111111100011000110001111110010000100001000010000100111110011100010000100001000010100100110010001100101010011000101001001010001100001000010000100001000010000111111000111011101011010110001100011000110001110011010110011100011000110001011101000110001100011000110001011101111010001100011111010000100001000001110100011000110001101011001001101111101000110001111101010010010100010111110000100000111000001000011111011111001000010000100001000010000100100011000110001100011000110001011101000110001100011000110001010100010010001100011000110101101011101110001100011000101010001000101010001100011000110001010100010000100001000010011111000010001000100010001000011111011101000110011101011100110001011100010001100001000010000100001000111001110100010000100110010001000011111111100000100001011100000100001111100001000110010101001011111000100001011111100001000011110000010000111110011101000010000111101000110001011101111100001000100010001000010000100001110100011000101110100011000101110011101000110001011110000100001011100000000000000001111100000000000000000001000010001000100010001000010000";
    if (c >= 97 && c <= 122) c = c - 32;
    if (c >= 65 && c <= 90) c = c - 65;
    else if (c >= 48 && c <= 57) c = c - 22;
    else if (c == 45) c = 36;
    else if (c == 47) c = 37;
    else return;
    for (i = 0; i < 35; i++) {
        if (font[35 * c + i] == 49) {
            ev_rect(x + i % 5 * s, y + i / 5 * s,
                    x + (i % 5 + 1) * s, y + (i / 5 + 1) * s, rgb);
        }
    }
}

void ev_caption(long x, long y, long s, long rgb, char *word, long limit)
{
    long i;
    for (i = 0; word[i] && i < limit; i++) {
        ev_glyph(x + i * s * 6, y, word[i], s, rgb);
    }
}

void ev_print_n(long x, long y, long s, long rgb, long value)
{
    if (value >= 10) {
        ev_print_n(x - 6 * s, y, s, rgb, value / 10);
    }
    ev_glyph(x, y, 48 + value % 10, s, rgb);
}

void ev_dot(long cx, long cy, long radius, long rgb)
{
    long x;
    long y;
    for (y = -radius; y <= radius; y++) {
        for (x = -radius; x <= radius; x++) {
            if (x * x + y * y <= radius * radius &&
                cx + x >= EV_SCENE_W && cx + x < EV_W &&
                cy + y >= EV_TOP && cy + y < EV_H) {
                ev_pixel((cy + y) * EV_W + cx + x, rgb);
            }
        }
    }
}

void ev_radar(void)
{
    struct ev_place *p;
    struct ev_item *m;
    long i;
    long x;
    long y;
    long color;
    ev_dot(648, 198, 66, 0x466157);
    ev_dot(648, 198, 65, 0x182d28);
    ev_dot(648, 198, 36, 0x335246);
    ev_dot(648, 198, 35, 0x182d28);
    ev_rect(588, 198, 709, 199, 0x335246);
    ev_rect(648, 138, 649, 259, 0x335246);
    ev_caption(645, 119, 1, 0xdcd8ad, "N", 1);
    for (i = 0; i < ev_np; i++) {
        p = &ev_places[i];
        if (!p->seen) continue;
        m = &ev_items[p->item];
        x = (p->x + m->w / 2 - ev_x) * 62 / ev_far;
        y = (p->y + m->d / 2 - ev_y) * 62 / ev_far;
        color = ev_shade(m->rgb, 145);
        if (!p->detail) color = 0xd1b28d;
        ev_dot(648 + x, 198 + y, 3, color);
    }
    ev_dot(648, 198, 3, 0xf0cf8a);
}

void ev_panel(void)
{
    ev_rect(0, 62, EV_W, 64, 0xd6b278);
    ev_rect(560, 64, 561, EV_H, 0x577168);
    ev_caption(21, 13, 1, 0xe2bb7b, "EDEN / VISION", 13);
    ev_caption(20, 31, 3, 0xf7edd4, ev_zone, 29);
    ev_caption(582, 23, 2, 0xe8dfc2, "PAGE TWO", 8);
    ev_caption(581, 83, 2, 0xe8dfc2, "RADAR", 5);
    ev_radar();
    ev_rect(580, 278, 716, 279, 0x466157);
    ev_caption(581, 293, 1, 0xe2bb7b, "OBSERVER", 8);
    ev_caption(581, 308, 2, 0xf7edd4, ev_observer, 11);
    ev_caption(581, 340, 1, 0xd6dbc2, "IN VIEW", 7);
    ev_print_n(704, 337, 2, 0xf7edd4, ev_visible);
    ev_caption(581, 370, 1, 0xd6dbc2, "BEAT", 4);
    ev_print_n(704, 367, 2, 0xf7edd4, ev_beat);
    ev_caption(581, 400, 1, 0xd6dbc2, "SIGHT SLOT", 10);
    ev_print_n(704, 397, 2, 0xf7edd4, ev_slot);
}
