/* kct_w03a_gen.c - fixture generator for Wave 2 job 03A. Writes into the working folder, create-new only
 * (open flags 193): pic_2x1.ppm, wav128.wav, wav48k.wav. If any file already exists it writes nothing more,
 * prints the refused name and exits 1. Fixtures only; never the live school or memory.
 */
long sys_open(char *path, long flags, long mode);
long sys_write(long fd, char *buf, long n);
long sys_close(long fd);

char g_buf[2048];

long put_text(char *s)
{
    unsigned long n;
    n = 0;
    while (s[n] != 0) {
        n = n + 1;
    }
    sys_write(1, s, n);
    return 0;
}

long le(unsigned long at, unsigned long v, unsigned long count)
{
    unsigned long i;
    i = 0;
    while (i < count) {
        g_buf[at + i] = v & 255;
        v = v >> 8;
        i = i + 1;
    }
    return 0;
}

long tag(unsigned long at, unsigned long a, unsigned long b, unsigned long c, unsigned long d)
{
    g_buf[at] = a;
    g_buf[at + 1] = b;
    g_buf[at + 2] = c;
    g_buf[at + 3] = d;
    return 0;
}

/* RIFF/WAVE PCM16 mono header for rate and data bytes */
long wav_header(unsigned long rate, unsigned long data)
{
    tag(0, 82, 73, 70, 70);
    le(4, 36 + data, 4);
    tag(8, 87, 65, 86, 69);
    tag(12, 102, 109, 116, 32);
    le(16, 16, 4);
    le(20, 1, 2);
    le(22, 1, 2);
    le(24, rate, 4);
    le(28, rate * 2, 4);
    le(32, 2, 2);
    le(34, 16, 2);
    tag(36, 100, 97, 116, 97);
    le(40, data, 4);
    return 0;
}

int write_new(char *name, unsigned long n)
{
    long fd;
    long k;
    fd = sys_open(name, 193, 420);
    if (fd < 0) {
        put_text("REFUSED exists ");
        put_text(name);
        put_text("\n");
        return 0;
    }
    k = sys_write(fd, g_buf, n);
    sys_close(fd);
    if (k != n) {
        put_text("REFUSED short write ");
        put_text(name);
        put_text("\n");
        return 0;
    }
    put_text("WROTE ");
    put_text(name);
    put_text("\n");
    return 1;
}

int main()
{
    unsigned long i;

    /* P6 2x1 picture: "P6\n2 1\n255\n" then 10 20 30 40 50 60 */
    g_buf[0] = 80;
    g_buf[1] = 54;
    g_buf[2] = 10;
    g_buf[3] = 50;
    g_buf[4] = 32;
    g_buf[5] = 49;
    g_buf[6] = 10;
    g_buf[7] = 50;
    g_buf[8] = 53;
    g_buf[9] = 53;
    g_buf[10] = 10;
    i = 0;
    while (i < 6) {
        g_buf[11 + i] = (i + 1) * 10;
        i = i + 1;
    }
    if (write_new("pic_2x1.ppm", 17) == 0) {
        return 1;
    }

    /* 128 Hz mono PCM16, 16 frames: slices 0-3 = 1..16, 4 = 69 100 101 110, 5 = 83 104 97 107, 6-7 = 17..24 */
    wav_header(128, 32);
    i = 0;
    while (i < 16) {
        g_buf[44 + i] = i + 1;
        i = i + 1;
    }
    g_buf[60] = 69;
    g_buf[61] = 100;
    g_buf[62] = 101;
    g_buf[63] = 110;
    g_buf[64] = 83;
    g_buf[65] = 104;
    g_buf[66] = 97;
    g_buf[67] = 107;
    i = 0;
    while (i < 8) {
        g_buf[68 + i] = 17 + i;
        i = i + 1;
    }
    if (write_new("wav128.wav", 76) == 0) {
        return 1;
    }

    /* 48000 Hz mono PCM16, 750 frames = 1500 data bytes (one whole 1/64 s slice): byte k = k mod 256 */
    wav_header(48000, 1500);
    i = 0;
    while (i < 1500) {
        g_buf[44 + i] = i & 255;
        i = i + 1;
    }
    if (write_new("wav48k.wav", 1544) == 0) {
        return 1;
    }
    return 0;
}
