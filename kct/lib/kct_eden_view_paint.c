/* Integer raster. The final depth winners also drive the readable view. */
#define EV_W 736
#define EV_H 448
#define EV_SCENE_W 560
#define EV_TOP 64
#define EV_PIXELS 329728
#define EV_PPM_BYTES 989199
char ev_ppm[EV_PPM_BYTES];
long ev_depth[EV_PIXELS];
int ev_hit[EV_PIXELS];
long ev_px[10];
long ev_py[10];
long ev_pz[10];
long ev_draw;
long ev_visible;
struct ev_place *ev_subject;
struct ev_item *ev_shape;

long ev_min(long a, long b) { if (a < b) return a; return b; }
long ev_max(long a, long b) { if (a > b) return a; return b; }

void ev_pixel(long at, long rgb)
{
    long p;
    p = 15 + 3 * at;
    ev_ppm[p] = (char)(rgb >> 16);
    ev_ppm[p + 1] = (char)(rgb >> 8);
    ev_ppm[p + 2] = (char)rgb;
}

long ev_shade(long rgb, long pct)
{
    long r;
    long g;
    long b;
    r = ev_min(255, ((rgb >> 16) & 255) * pct / 100);
    g = ev_min(255, ((rgb >> 8) & 255) * pct / 100);
    b = ev_min(255, (rgb & 255) * pct / 100);
    return (r << 16) | (g << 8) | b;
}

void ev_rect(long x0, long y0, long x1, long y1, long rgb)
{
    long x;
    long y;
    for (y = ev_max(0, y0); y < ev_min(EV_H, y1); y++) {
        for (x = ev_max(0, x0); x < ev_min(EV_W, x1); x++) {
            ev_pixel(y * EV_W + x, rgb);
        }
    }
}

long ev_wave(long a, long span)
{
    a = a % (span * 2);
    if (a > span) a = span * 2 - a;
    return a;
}

void ev_background(void)
{
    long x;
    long y;
    long at;
    long c;
    long a;
    long b;
    long v;
    char *header;
    header = "P6\n736 448\n255\n";
    for (x = 0; x < 15; x++) ev_ppm[x] = header[x];
    at = 0;
    for (y = 0; y < EV_H; y++) {
        for (x = 0; x < EV_W; x++) {
            ev_depth[at] = -1000000000;
            if (x >= EV_SCENE_W || y < EV_TOP) c = 0x132320;
            else {
                c = 0x799997;
                a = x - 427;
                b = y - 122;
                if (a * a + b * b < 1296) c = 0xe8cd91;
                if (y >= 155 - ev_wave(x + 45, 88) / 2) c = 0x5d8581;
                if (y >= 166 - ev_wave(x + 107, 64) / 2) c = 0x416d64;
                if (y >= 182 - ev_wave(x + 24, 42) / 2) c = 0x335a51;
                if (y >= 174) {
                    v = ((x / 4 + y / 4 * 313) * 103) % 31;
                    c = ev_shade(0x395944, 87 + (y - 174) / 11 + v / 5);
                }
            }
            ev_pixel(at, c);
            at++;
        }
    }
}

void ev_project(long i, long x, long y, long z)
{
    long u;
    long v;
    x = x - ev_x;
    y = y - ev_y;
    z = z - ev_z;
    u = x;
    v = y;
    if (ev_head == 1) { u = y; v = -x; }
    if (ev_head == 2) { u = -x; v = -y; }
    if (ev_head == 3) { u = -y; v = x; }
    ev_px[i] = EV_SCENE_W / 2 + (u + v) * ev_scale / 100;
    ev_py[i] = 279 + (u - v - 2 * z) * ev_scale / 200;
    ev_pz[i] = u - v + z;
}

void ev_point(long i, long x, long y, long z)
{
    long a;
    long b;
    a = x;
    b = y;
    if (ev_subject->face == 1) { a = 1000 - y; b = x; }
    if (ev_subject->face == 2) { a = 1000 - x; b = 1000 - y; }
    if (ev_subject->face == 3) { a = y; b = 1000 - x; }
    ev_project(i, ev_subject->x + a * ev_shape->w / 1000,
               ev_subject->y + b * ev_shape->d / 1000,
               ev_subject->z + z * ev_shape->h / 1000);
}

long ev_edge(long i, long j, long x, long y)
{
    return (ev_px[j] - ev_px[i]) * (y - ev_py[i]) -
           (ev_py[j] - ev_py[i]) * (x - ev_px[i]);
}

void ev_tri(long i, long j, long k, long rgb)
{
    long a;
    long b;
    long c;
    long area;
    long x;
    long y;
    long x0;
    long x1;
    long y0;
    long y1;
    long d;
    long at;
    area = ev_edge(i, j, ev_px[k], ev_py[k]);
    if (!area) return;
    x0 = ev_max(0, ev_min(ev_px[i], ev_min(ev_px[j], ev_px[k])));
    x1 = ev_min(EV_SCENE_W - 1, ev_max(ev_px[i], ev_max(ev_px[j], ev_px[k])));
    y0 = ev_max(EV_TOP, ev_min(ev_py[i], ev_min(ev_py[j], ev_py[k])));
    y1 = ev_min(EV_H - 1, ev_max(ev_py[i], ev_max(ev_py[j], ev_py[k])));
    for (y = y0; y <= y1; y++) {
        for (x = x0; x <= x1; x++) {
            a = ev_edge(j, k, x, y);
            b = ev_edge(k, i, x, y);
            c = area - a - b;
            if (area > 0 && (a < 0 || b < 0 || c < 0)) continue;
            if (area < 0 && (a > 0 || b > 0 || c > 0)) continue;
            d = (a * ev_pz[i] + b * ev_pz[j] + c * ev_pz[k]) / area;
            at = y * EV_W + x;
            if (d >= ev_depth[at]) {
                ev_depth[at] = d;
                ev_hit[at] = ev_draw;
                ev_pixel(at, rgb);
            }
        }
    }
}

void ev_face(long i, long j, long k, long l, long rgb)
{
    ev_tri(i, j, k, rgb);
    ev_tri(i, k, l, rgb);
}

void ev_box(long a, long b, long c, long d, long e, long f, long rgb)
{
    ev_point(0, a, c, e); ev_point(1, b, c, e);
    ev_point(2, b, d, e); ev_point(3, a, d, e);
    ev_point(4, a, c, f); ev_point(5, b, c, f);
    ev_point(6, b, d, f); ev_point(7, a, d, f);
    ev_face(0, 1, 5, 4, ev_shade(rgb, 88));
    ev_face(1, 2, 6, 5, ev_shade(rgb, 76));
    ev_face(2, 3, 7, 6, ev_shade(rgb, 70));
    ev_face(3, 0, 4, 7, ev_shade(rgb, 96));
    ev_face(4, 5, 6, 7, ev_shade(rgb, 118));
}

void ev_house(long rgb, long detail)
{
    ev_box(55, 945, 70, 930, 0, 640, rgb);
    ev_point(0, 0, 0, 620); ev_point(1, 1000, 0, 620);
    ev_point(2, 1000, 1000, 620); ev_point(3, 0, 1000, 620);
    ev_point(4, 0, 500, 1000); ev_point(5, 1000, 500, 1000);
    ev_face(0, 1, 5, 4, 0xa86749);
    ev_face(2, 3, 4, 5, 0x794639);
    ev_tri(0, 3, 4, 0x563e31); ev_tri(1, 2, 5, 0x593f32);
    if (!detail) return;
    ev_box(936, 960, 405, 615, 0, 385, 0x3a2e29);
    ev_box(939, 961, 165, 315, 270, 450, 0xf9cf81);
    ev_box(939, 961, 690, 836, 270, 450, 0xf9cf81);
    ev_box(850, 946, 78, 925, 588, 632, 0xddaf7e);
}

void ev_tree(long rgb, long detail)
{
    ev_box(432, 565, 430, 575, 0, 749, 0x7b5b3d);
    ev_box(0, 1000, 130, 870, 460, 778, ev_shade(rgb, 86));
    ev_box(94, 908, 16, 981, 567, 885, rgb);
    ev_box(252, 748, 207, 798, 754, 1000, ev_shade(rgb, 118));
    if (!detail) return;
    ev_box(904, 960, 223, 288, 610, 689, 0xe4a85d);
    ev_box(950, 997, 640, 692, 579, 652, 0xdb7658);
    ev_box(530, 591, 32, 85, 615, 683, 0xedb861);
}

void ev_gate(long rgb, long detail)
{
    ev_box(0, 222, 17, 983, 0, 884, rgb);
    ev_box(778, 1000, 17, 983, 0, 884, rgb);
    ev_box(18, 982, 70, 930, 723, 912, rgb);
    ev_box(73, 927, 104, 896, 882, 961, ev_shade(rgb, 112));
    ev_box(430, 570, 88, 912, 915, 1000, 0xd8af6b);
    if (!detail) return;
    ev_box(85, 915, 0, 110, 785, 816, 0xdbbd84);
    ev_box(110, 189, 0, 94, 117, 722, 0x917557);
    ev_box(817, 891, 0, 94, 117, 722, 0x917557);
    ev_box(472, 528, 0, 90, 700, 803, 0xf5d98f);
}

void ev_snail(long phase, long detail)
{
    ev_box(0, 974, 167, 833, 0, 181, 0x6e9858);
    ev_box(104, 675, 65, 935, 129, 469, 0x9b633d);
    ev_box(156, 616, 94, 906, 230, 588, 0xce955b);
    ev_box(711, 970, 247, 743, 104, 389, 0x8cb56a);
    ev_box(327, 546, 284, 702, 550, 870, 0x487c94);
    ev_box(363, 516, 322, 662, 852, 1000, 0xe1b26a);
    if (!detail) return;
    ev_box(842, 908, 259, 314, 364, 474 + phase * 4, 0x9ac977);
    ev_box(819, 874, 674, 738, 358, 491 - phase * 4, 0x9ac977);
    ev_box(833, 921, 235, 329, 465 + phase * 4, 520 + phase * 4, 0xeed7a3);
    ev_box(809, 903, 651, 753, 482 - phase * 4, 537 - phase * 4, 0xeed7a3);
    ev_box(374, 523, 311, 683, 819, 872, 0x243c44);
    ev_box(534, 711, 274, 312, 641, 690, 0xd7dece);
    ev_box(229, 547, 56, 93, 449, 488, 0xedbb76);
    ev_box(229, 278, 56, 93, 309, 462, 0xedbb76);
    ev_box(277, 419, 56, 93, 301, 339, 0xedbb76);
}

void ev_dragon(long phase, long detail)
{
    long tip;
    tip = 485 + 32 * phase;
    ev_box(0, 211, 571, 691, 165, 213, 0x393e50);
    ev_box(134, 305, 507, 644, 182, 266, 0x353848);
    ev_box(259, 445, 457, 562, 204, 314, 0x343543);
    ev_box(312, 808, 369, 651, 222, 448, 0x24262f);
    ev_box(688, 793, 421, 566, 392, 610, 0x313343);
    ev_box(747, 1000, 369, 615, 538, 686, 0x292835);
    ev_point(0, 613, 493, 437); ev_point(1, 517, 0, tip);
    ev_point(2, 101, 73, 466); ev_point(3, 351, 484, 318);
    ev_face(0, 1, 2, 3, 0x943b48);
    ev_point(0, 634, 548, 462); ev_point(1, 529, 1000, tip);
    ev_point(2, 107, 922, 447); ev_point(3, 357, 551, 322);
    ev_face(0, 1, 2, 3, 0x71303e);
    ev_box(453, 605, 404, 673, 445, 676, 0xab4351);
    ev_box(474, 595, 460, 622, 669, 806, 0xefba78);
    if (!detail) return;
    ev_box(828, 892, 361, 385, 603, 643, 0xf2c275);
    ev_box(752, 794, 465, 507, 665, 778, 0xd8a95e);
    ev_box(476, 570, 420, 627, 804, 852, 0x342936);
    ev_box(537, 590, 450, 609, 833, 879, 0xe1b16c);
}

void ev_art(long detail)
{
    long k;
    long rgb;
    long phase;
    long i;
    long rise;
    struct ev_part *part;
    k = ev_shape->kind;
    rgb = ev_shape->rgb;
    phase = 0;
    if (ev_subject->motion) phase = ev_wave(ev_slot, 16);
    if (ev_shape->first) {
        i = ev_shape->first;
        while (i) {
            part = &ev_parts[i - 1];
            if (detail || !part->close) {
                rise = phase * part->rise / 16;
                ev_box(part->x0, part->x1, part->y0, part->y1,
                       part->z0 + rise, part->z1 + rise, part->rgb);
            }
            i = part->next;
        }
        return;
    }
    if (k == 1) ev_tree(rgb, detail);
    else if (k == 2) ev_house(rgb, detail);
    else if (k == 3) ev_gate(rgb, detail);
    else if (k == 4) {
        for (i = 0; i < 850; i = i + 211) {
            ev_box(i, i + 22, i % 331, i % 331 + 110, 0, 540, 0x51844b);
            ev_box(i, i + 134, i % 331, i % 331 + 152, 540, 850, rgb);
        }
    } else if (k == 5) ev_snail(phase, detail);
    else if (k == 6) ev_dragon(phase, detail);
    else if (k == 9) {
        ev_box(200, 433, 245, 757, 0, 354 + phase * 4, 0x36464a);
        ev_box(552, 812, 245, 757, 0, 418 - phase * 4, 0x36464a);
        ev_box(93, 912, 233, 757, 347, 735, rgb);
        ev_box(305, 710, 285, 715, 707, 1000, 0xd9aa7e);
    } else {
        ev_box(0, 1000, 0, 1000, 0, 1000, rgb);
        if (k == 8 && detail) {
            ev_box(52, 87, 60, 841, 979, 1000, 0x83b9a4);
            ev_box(760, 783, 113, 698, 979, 1000, 0x83b9a4);
        }
    }
}

void ev_scene(void)
{
    long i;
    long dx;
    long dy;
    long dz;
    long d;
    ev_background();
    for (i = 0; i < ev_np; i++) {
        ev_subject = &ev_places[i];
        ev_shape = &ev_items[ev_subject->item];
        dx = ev_subject->x + ev_shape->w / 2 - ev_x;
        dy = ev_subject->y + ev_shape->d / 2 - ev_y;
        dz = ev_subject->z - ev_z;
        d = dx * dx + dy * dy + dz * dz;
        ev_subject->detail = d <= ev_near * ev_near;
        if (d > ev_far * ev_far) continue;
        if (!ev_shape->first && ev_shape->kind == 4 && !ev_subject->detail) continue;
        ev_draw = i + 1;
        ev_art(ev_subject->detail);
    }
    for (i = 0; i < EV_PIXELS; i++) {
        if (ev_hit[i] > 0) ev_places[ev_hit[i] - 1].seen = 1;
    }
    for (i = 0; i < ev_np; i++) {
        if (ev_places[i].seen) ev_visible++;
    }
}
