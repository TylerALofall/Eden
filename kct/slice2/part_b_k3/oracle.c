long sys_read(long fd, char *b, long n);
long sys_write(long fd, char *b, long n);
void sys_exit(long c);

#define OBJ_A_CAP 16
#define OBJ_B_CAP 8
char obj_a[OBJ_A_CAP];
char obj_b[OBJ_B_CAP];
char out_area[4096];
long out_len;

void ob(char c) { if (out_len < 4096) { out_area[out_len] = c; out_len++; } }
void put_dec(long n) {
  char t[24]; long k;
  if (n < 0) { ob(45); n = 0 - n; }
  if (n == 0) { ob(48); return; }
  k = 0; while (n > 0) { t[k] = 48 + (n % 10); n = n / 10; k++; }
  while (k > 0) { k--; ob(t[k]); }
}
void hex_of(char *b, long n) {
  char *h; long i; long v;
  h = "0123456789abcdef";
  i = 0;
  while (i < n) { v = b[i] & 255; ob(h[v / 16]); ob(h[v % 16]); i++; }
}
void reset_obj_a() { long i; i = 0; while (i < OBJ_A_CAP) { obj_a[i] = 97; i++; } }
void reset_obj_b() { long i; i = 0; while (i < OBJ_B_CAP) { obj_b[i] = 98; i++; } }

long j_read(long fd, char *dst, unsigned long cap, unsigned long doff, unsigned long n) {
  long r;
  if (dst == 0) { return -1; }
  if (doff > cap) { return -3; }
  if (n > cap - doff) { return -3; }
  r = sys_read(fd, dst + doff, n);
  if (r < 0) { return -9; }
  return r;
}
long j_write(long fd, char *src, unsigned long cap, unsigned long soff, unsigned long n) {
  long r;
  if (src == 0) { return -2; }
  if (soff > cap) { return -4; }
  if (n > cap - soff) { return -4; }
  r = sys_write(fd, src + soff, n);
  if (r < 0) { return -9; }
  return r;
}
void vline(long k, long ret, char *obj, long cap) {
  ob(86); put_dec(k); ob(32); ob(114); ob(101); ob(116); ob(61); put_dec(ret);
  ob(32); ob(100); ob(115); ob(116); ob(61);
  if (obj != 0) { hex_of(obj, cap); }
  ob(10);
}
long main() {
  long t;
  unsigned long w;
  out_len = 0;
  reset_obj_a(); reset_obj_b();
  t = j_read(0, obj_a, OBJ_A_CAP, 0, 16); vline(1, t, obj_a, OBJ_A_CAP);
  reset_obj_a(); reset_obj_b();
  t = j_read(0, obj_a, OBJ_A_CAP, 0, 17); vline(2, t, obj_a, OBJ_A_CAP);
  reset_obj_a(); reset_obj_b();
  t = j_read(0, obj_b, OBJ_B_CAP, 0, 4); vline(3, t, obj_b, OBJ_B_CAP);
  reset_obj_a(); reset_obj_b();
  t = j_read(0, obj_a, OBJ_A_CAP, 8, 8); vline(4, t, obj_a, OBJ_A_CAP);
  reset_obj_a(); reset_obj_b();
  t = j_read(0, obj_a, OBJ_A_CAP, 0, 16); vline(5, t, obj_a, OBJ_A_CAP);
  reset_obj_a(); reset_obj_b();
  t = j_read(0, obj_b, OBJ_B_CAP, 0, 8); vline(6, t, obj_b, OBJ_B_CAP);
  reset_obj_a(); reset_obj_b();
  t = j_read(0, obj_a, OBJ_A_CAP, 16, 0); vline(7, t, obj_a, OBJ_A_CAP);
  reset_obj_a(); reset_obj_b();
  w = 0; w = w - 1; t = j_read(0, obj_a, OBJ_A_CAP, 0, w);
  vline(8, t, obj_a, OBJ_A_CAP);
  reset_obj_a(); reset_obj_b();
  t = j_read(0, 0, OBJ_A_CAP, 0, 4); vline(9, t, 0, 0);
  reset_obj_a(); reset_obj_b();
  t = j_read(97, obj_a, OBJ_A_CAP, 0, 4); vline(10, t, obj_a, OBJ_A_CAP);
  reset_obj_a(); reset_obj_b();
  t = j_write(1, obj_a, OBJ_A_CAP, 0, 8); vline(11, t, obj_a, OBJ_A_CAP);
  reset_obj_a(); reset_obj_b();
  t = j_write(1, obj_b, OBJ_B_CAP, 0, 4); vline(12, t, obj_b, OBJ_B_CAP);
  reset_obj_a(); reset_obj_b();
  t = j_write(1, obj_b, OBJ_B_CAP, 4, 8); vline(13, t, obj_b, OBJ_B_CAP);
  reset_obj_a(); reset_obj_b();
  t = j_write(1, 0, OBJ_A_CAP, 0, 4); vline(14, t, 0, 0);
  reset_obj_a(); reset_obj_b();
  t = j_write(98, obj_a, OBJ_A_CAP, 0, 4); vline(15, t, obj_a, OBJ_A_CAP);
  reset_obj_a(); reset_obj_b();
  t = j_write(0, obj_a, OBJ_A_CAP, 0, 4); vline(16, t, obj_a, OBJ_A_CAP);
  reset_obj_a(); reset_obj_b();
  t = j_read(0, obj_a, OBJ_A_CAP, 17, 1); vline(17, t, obj_a, OBJ_A_CAP);
  sys_write(2, out_area, out_len);
  return 0;
}
