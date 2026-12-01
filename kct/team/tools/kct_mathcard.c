/* Run from the Eden root. Closed card grammar, integer pixel centers.
 * A filed picture is fitted to an 18 by 30 cell with nearest sampling.
 * Missing file lists contain one character per line, in reading order.
 * The three output names must be new. PPM is published last.
 */
struct kct_obj { char *base; long cap; };
long sys_open(char *path, long flags, long mode);
long sys_read(long fd, char *buf, long n);
long sys_write(long fd, char *buf, long n);
long sys_close(long fd);
#include "kct_argc.c"
#include "kct_arg.c"

char card[65536];
char pixels[1048576];
char picture[1048576];
char classes[65536];
char caption[256];
char missing[512];
char input_path[4096];
char output_path[4096];
char text_path[4096];
char missing_path[4096];
char glyph_path[128];
char header[64];
long member[128];
long lesson_id[128];
long layer_id[128];
long pos;
long width;
long height;
long anchor;
long baseline;
long count;
long misses;

long read_all(char *path, char *buf, long cap)
{
    long fd;
    long n;
    long got;
    fd = sys_open(path, 0, 0);
    if (fd == -2) return -1;
    if (fd < 0) return -2;
    n = 0;
    while (n < cap) {
        got = sys_read(fd, buf+n, cap-n);
        if (got <= 0) {
            if (sys_close(fd) < 0 || got < 0) return -2;
            buf[n] = 0;
            return n;
        }
        n += got;
    }
    sys_close(fd);
    return -2;
}

long length(char *s)
{
    long n;
    n = 0;
    while (s[n]) n++;
    return n;
}

long match(char *s, char *word)
{
    long i;
    i = 0;
    while (word[i]) {
        if (s[i] != word[i]) return 0;
        i++;
    }
    return 1;
}

long take(char *s)
{
    if (!match(card+pos,s)) return 0;
    pos += length(s);
    return 1;
}

long decimal(char *buf, long n)
{
    long k;
    k = 0;
    if (n >= 10) k = decimal(buf,n/10);
    buf[k] = 48+n%10;
    return k+1;
}

long number(void)
{
    long n;
    n = 0;
    if (card[pos] < 48 || card[pos] > 57) return -1;
    while (card[pos] >= 48 && card[pos] <= 57) {
        n = n*10+card[pos]-48;
        if (n > 32767) return -1;
        pos++;
    }
    return n;
}

long color(void)
{
    long i;
    long c;
    long rgb;
    rgb = 0;
    i = 0;
    if (!take(" fill=\"#")) return -1;
    while (i < 6) {
        c = card[pos];
        if (c >= 48 && c <= 57) c -= 48;
        else if (c >= 97 && c <= 102) c -= 87;
        else if (c >= 65 && c <= 70) c -= 55;
        else return -1;
        rgb = rgb*16+c;
        pos++;
        i++;
    }
    if (!take("\"")) return -1;
    return rgb;
}

void paint(long at, long rgb)
{
    pixels[at] = rgb>>16;
    pixels[at+1] = rgb>>8;
    pixels[at+2] = rgb;
}

long circle(void)
{
    long cx;
    long cy;
    long r;
    long rgb;
    long x;
    long y;
    long dx;
    long dy;
    cx = number();
    if (!take("\" cy=\"")) return 0;
    cy = number();
    if (!take("\" r=\"")) return 0;
    r = number();
    if (!take("\"")) return 0;
    rgb = color();
    if (rgb < 0 || !take("/>\n")) return 0;
    if (r <= 0 || cx-r < 0 || cy-r < 0 || cx+r > width || cy+r > height) return 0;
    y = cy-r;
    while (y < cy+r) {
        x = cx-r;
        dy = 2*y+1-2*cy;
        while (x < cx+r) {
            dx = 2*x+1-2*cx;
            if (dx*dx+dy*dy <= 4*r*r) paint(3*(y*width+x),rgb);
            x++;
        }
        y++;
    }
    return 1;
}

long parse_card(long size)
{
    long rgb;
    long i;
    /* Validate the namespace in the source; it is never resolved. */
    if (!take("<svg xmlns=\"http:") || !take("//www.") ||
        !take("w3.org") || !take("/2000/svg\" viewBox=\"0 0 ")) return 0;
    width = number();
    if (!take(" ")) return 0;
    height = number();
    if (width <= 0 || height <= 0 || width*height > 349525) return 0;
    if (!take("\" width=\"") || number()!=width ||
        !take("\" height=\"") || number()!=height || !take("\">\n")) return 0;
    if (!take("<rect width=\"") || number()!=width ||
        !take("\" height=\"") || number()!=height || !take("\"")) return 0;
    rgb = color();
    if (rgb < 0 || !take("/>\n")) return 0;
    i = 0;
    while (i < width*height*3) {
        paint(i,rgb);
        i += 3;
    }
    while (take("<circle cx=\"")) {
        if (!circle()) return 0;
    }
    if (!take("<text x=\"")) return 0;
    anchor = number();
    if (!take("\" y=\"")) return 0;
    baseline = number();
    if (anchor < 0 || anchor > width || baseline < 0 || baseline > height) return 0;
    if (!take("\" font-family=\"monospace\" font-size=\"30\"") ||
        color()<0 || !take(" text-anchor=\"middle\">")) return 0;
    while (card[pos] != 60) {
        i = card[pos];
        if (i < 32 || i > 126 || i == 38 || count >= 255) return 0;
        if (match(card+pos,"]]>")) return 0;
        caption[count] = i;
        count++;
        pos++;
    }
    if (!count || !take("</text>\n</svg>")) return 0;
    take("\n");
    return pos == size;
}

/* Read member ordinals from the actual parent rows. */
void class_rows(void)
{
    long i;
    long j;
    long lesson;
    long layer;
    long ordinal;
    long c;
    long end;
    if (read_all("kct/school/CLASS_LIST_1.txt",classes,65536)<0) return;
    i = 0;
    lesson = 0;
    while (classes[i]) {
        end = i;
        while (classes[end] && classes[end]!=10) end++;
        if (match(classes+i,"LESSON ")) lesson = classes[i+7]-48;
        j = i;
        while (j<end && classes[j]==32) j++;
        if (match(classes+j,"LAYER ")) {
            j += 6;
            layer = classes[j]-48;
            j++;
            while (j<end && classes[j]==32) j++;
            if ((lesson==1 && layer==1 && match(classes+j,"digits ")) ||
                (lesson==2 && layer==1 && match(classes+j,"capitals ")) ||
                (lesson==2 && layer==2 && match(classes+j,"small ")) ||
                (lesson==5 && layer>=0 && layer<=9 && match(classes+j,"marks "))) {
                while (j<end && classes[j]!=32) j++;
                ordinal = 0;
                while (j<end) {
                    while (j<end && classes[j]==32) j++;
                    if (j==end || classes[j]==40) break;
                    c = classes[j];
                    ordinal++;
                    j++;
                    if (j==end || classes[j]==32) {
                        if (c>32 && c<127) {
                            member[c] = ordinal;
                            lesson_id[c] = lesson;
                            layer_id[c] = layer;
                        }
                    }
                    while (j<end && classes[j]!=32) j++;
                }
            }
        }
        i = end;
        if (classes[i]) i++;
    }
}

long append(char *buf, long at, char *s)
{
    while (*s) {
        buf[at] = *s;
        at++;
        s++;
    }
    buf[at] = 0;
    return at;
}

long ws(long c)
{
    return c==32 || c==9 || c==13 || c==10;
}

long pic_pos;
long pic_number(void)
{
    long v;
    while (ws(picture[pic_pos]) || picture[pic_pos]==35) {
        if (picture[pic_pos]==35) {
            while (picture[pic_pos] && picture[pic_pos]!=10) pic_pos++;
        } else pic_pos++;
    }
    v = 0;
    if (picture[pic_pos]<48 || picture[pic_pos]>57) return -1;
    while (picture[pic_pos]>=48 && picture[pic_pos]<=57) {
        v = v*10+picture[pic_pos]-48;
        if (v>32767) return -1;
        pic_pos++;
    }
    return v;
}

long glyph(long c, long left)
{
    long n;
    long w;
    long h;
    long x;
    long y;
    long dst;
    long src;
    long top;
    if (member[c]==0) return 0;
    n = append(glyph_path,0,"kct/school/library/sight/");
    n += decimal(glyph_path+n,lesson_id[c]);
    glyph_path[n] = 46;
    n++;
    n += decimal(glyph_path+n,layer_id[c]);
    glyph_path[n] = 46;
    n++;
    n += decimal(glyph_path+n,member[c]);
    append(glyph_path,n,".ppm");
    n = read_all(glyph_path,picture,1048576);
    if (n==-1) return 0;
    if (n<0) return -1;
    if (!match(picture,"P6") || !ws(picture[2])) return -1;
    pic_pos = 2;
    w = pic_number();
    h = pic_number();
    if (w<=0 || h<=0 || pic_number()!=255 || !ws(picture[pic_pos])) return -1;
    pic_pos++;
    if (n-pic_pos != w*h*3) return -1;
    top = baseline-30;
    y = 0;
    while (y<30) {
        x = 0;
        while (x<18) {
            if (left+x>=0 && left+x<width && top+y>=0 && top+y<height) {
                dst = 3*((top+y)*width+left+x);
                src = pic_pos+3*((y*h/30)*w+x*w/18);
                pixels[dst] = picture[src];
                pixels[dst+1] = picture[src+1];
                pixels[dst+2] = picture[src+2];
            }
            x++;
        }
        y++;
    }
    return 1;
}

long emit(long fd, char *buf, long n)
{
    long k;
    while (n>0) {
        k = sys_write(fd,buf,n);
        if (k<=0) return 0;
        n -= k;
        buf += k;
    }
    return 1;
}

long exists(char *path)
{
    long fd;
    fd = sys_open(path,0,0);
    if (fd<0) return 0;
    sys_close(fd);
    return 1;
}

long save(char *path, char *prefix, long p, char *buf, long n)
{
    long fd;
    long ok;
    fd = sys_open(path,O_WRONLY | O_CREAT | O_EXCL,420);
    if (fd<0) return 0;
    ok = emit(fd,prefix,p) && emit(fd,buf,n);
    if (sys_close(fd)<0) return 0;
    return ok;
}

int main(void)
{
    struct kct_obj arg;
    long n;
    long i;
    long c;
    long result;
    if (kct_argc()!=3) return 1;
    arg.base = input_path;
    arg.cap = 4096;
    n = kct_arg(1,&arg);
    if (n<5 || input_path[0]!=47 || !match(input_path+n-4,".svg")) return 1;
    arg.base = output_path;
    n = kct_arg(2,&arg);
    if (n<5 || n>4086 || output_path[0]!=47 || !match(output_path+n-4,".ppm")) return 1;
    append(text_path,0,output_path);
    append(text_path,n-4,".txt");
    append(missing_path,0,output_path);
    append(missing_path,n-4,".missing.txt");
    if (exists(output_path) || exists(text_path) || exists(missing_path)) return 1;
    n = read_all(input_path,card,65536);
    if (n<0 || !parse_card(n)) return 1;
    class_rows();
    i = 0;
    while (i<count) {
        c = caption[i];
        if (c!=32) {
            result = glyph(c,anchor-9*count+18*i);
            if (result<0) return 1;
            if (!result) {
                missing[misses] = c;
                missing[misses+1] = 10;
                misses += 2;
            }
        }
        i++;
    }
    if (!save(text_path,caption,count,"\n",1)) return 1;
    if (!save(missing_path,"",0,missing,misses)) return 1;
    n = append(header,0,"P6\n");
    n += decimal(header+n,width);
    header[n] = 32;
    n++;
    n += decimal(header+n,height);
    n = append(header,n,"\n255\n");
    if (!save(output_path,header,n,pixels,width*height*3)) return 1;
    return 0;
}
