/* NOTE 101 - THE TUNNEL MAP v1.2 | KCT | kct_clay_mover.c - the merger's character mover (game logic in KCT, not shell).
   BY: Claude. Each turn a character walks from where it stands toward where its pass file wants it: at most 40 feet per
   axis per turn (character_base step_locs 4 x 10 beats - PROPOSED), never outside the world (x 0..199, y 0..139).
   stdin, one line per character:  name x_now y_now x_want y_want
   stdout, one line per character: name x_new y_new
   A-21 subset; no include, no heap, no float; syscalls: read, write. Exit 0, or 2 on a malformed line. */

long sys_read(long fd, char *buf, long n);
long sys_write(long fd, char *buf, long n);

long step_toward(long now, long want, long most)
{
    if (want > now) {
        if (want - now > most) return now + most;
        return want;
    }
    if (now - want > most) return now - most;
    return want;
}

long clamp(long v, long hi)
{
    if (v < 0) return 0;
    if (v > hi) return hi;
    return v;
}

long put_num(char *out, long at, long v)
{
    char tmp[24];
    long n;
    n = 0;
    if (v == 0) {
        tmp[0] = '0';
        n = 1;
    }
    while (v > 0) {
        tmp[n] = '0' + v % 10;
        v = v / 10;
        n++;
    }
    while (n > 0) {
        n--;
        out[at] = tmp[n];
        at++;
    }
    return at;
}

long main()
{
    char in[65536];
    char out[65536];
    long val[4];
    long len;
    long r;
    long i;
    long o;
    long k;
    long name_start;
    long name_end;
    long x;
    long y;
    len = 0;
    r = sys_read(0, in, 65536);
    while (r > 0) {
        len += r;
        if (len >= 65536) return 2;
        r = sys_read(0, in + len, 65536 - len);
    }
    i = 0;
    o = 0;
    while (i < len) {
        if (in[i] == 10) {
            i++;
        } else {
            name_start = i;
            while (i < len && in[i] != 32 && in[i] != 10) i++;
            name_end = i;
            k = 0;
            while (k < 4) {
                if (i >= len || in[i] != 32) return 2;
                i++;
                if (i >= len || in[i] < '0' || in[i] > '9') return 2;
                val[k] = 0;
                while (i < len && in[i] >= '0' && in[i] <= '9') {
                    val[k] = val[k] * 10 + (in[i] - '0');
                    i++;
                }
                k++;
            }
            if (i < len && in[i] != 10) return 2;
            x = clamp(step_toward(val[0], val[2], 40), 199);
            y = clamp(step_toward(val[1], val[3], 40), 139);
            while (name_start < name_end) {
                out[o] = in[name_start];
                o++;
                name_start++;
            }
            out[o] = 32;
            o++;
            o = put_num(out, o, x);
            out[o] = 32;
            o++;
            o = put_num(out, o, y);
            out[o] = 10;
            o++;
            if (o > 65000) return 2;
        }
    }
    if (o > 0) sys_write(1, out, o);
    return 0;
}
