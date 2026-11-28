// NOTE 101 - FUNNEL CARTRIDGE 1 - THE GATE SCANNER
// Drafted by the second lineage (K3) 2026-11-19 per FUNNEL_PILOT_PLAN s5.
// Written in the A-21 subset, compiled by m2 (KCT-ShaktiCompiler).
// No includes. Syscalls: read(0), write(1), exit(60) only.
// Input: one C source on stdin. Over 1048575 bytes: exit 9.
// Output: FIND lines, COUNT lines, STACK verdict line, SCANNED line.
// Exit 0 scan complete; 3 read error; 4 write error; 9 input too big.

long sys_read(long fd, char *b, long n);
long sys_write(long fd, char *b, long n);
void sys_exit(long c);

char in_buf[1048576];
char line_buf[256];
char kw_word[640];
long kw_len[40];
long kw_kind[40];
long kw_n;
long found[8];
long in_len;
long pos;
long line_no;
long col_no;
long bol;
long in_str;
long in_chr;
long in_lc;
long in_bc;
long in_max;

long is_dig(long c) { if (c >= 48 && c <= 57) { return 1; } return 0; }
long is_hex(long c) {
  if (c >= 48 && c <= 57) { return 1; }
  if (c >= 97 && c <= 102) { return 1; }
  if (c >= 65 && c <= 70) { return 1; }
  return 0;
}
long is_w0(long c) {
  if (c >= 97 && c <= 122) { return 1; }
  if (c >= 65 && c <= 90) { return 1; }
  if (c == 95) { return 1; }
  return 0;
}
long is_wc(long c) { if (is_w0(c) == 1) { return 1; } if (is_dig(c) == 1) { return 1; } return 0; }
long is_blank(long c) {
  if (c == 32 || c == 9 || c == 11 || c == 12 || c == 13) { return 1; }
  return 0;
}
long memeq(char *a, char *b, long n) {
  long i;
  i = 0;
  while (i < n) {
    if (a[i] != b[i]) { return 0; }
    i++;
  }
  return 1;
}

void wr(char *p, long n) {
  long r;
  while (n > 0) {
    r = sys_write(1, p, n);
    if (r <= 0) { sys_exit(4); }
    p = p + r;
    n = n - r;
  }
}

long dec_put(char *b, long n) {
  char t[24];
  long i;
  long k;
  long m;
  i = 0;
  if (n == 0) { b[0] = 48; return 1; }
  if (n < 0) { b[0] = 45; i = 1; n = 0 - n; }
  k = 0;
  while (n > 0) { t[k] = 48 + (n % 10); n = n / 10; k++; }
  m = i;
  while (k > 0) { k--; b[m] = t[k]; m++; }
  return m;
}

char *kname(long k) {
  if (k == 0) { return "INCLUDE"; }
  if (k == 1) { return "PREPROC"; }
  if (k == 2) { return "FLOAT"; }
  if (k == 3) { return "HEAP"; }
  if (k == 4) { return "ASM"; }
  return "UNSUP";
}

long knl(long k) {
  if (k == 0) { return 7; }
  if (k == 1) { return 7; }
  if (k == 2) { return 5; }
  if (k == 3) { return 4; }
  if (k == 4) { return 3; }
  return 5;
}

void emit_find(long k, char *txt, long tn, long fl, long fc) {
  long n;
  found[k]++;
  wr("FIND ", 5);
  wr(kname(k), knl(k));
  wr(" ", 1);
  n = dec_put(line_buf, fl);
  wr(line_buf, n);
  wr(" ", 1);
  n = dec_put(line_buf, fc);
  wr(line_buf, n);
  wr(" ", 1);
  wr(txt, tn);
  wr("\n", 1);
}

void kw_add(char *w, long len, long k) {
  long i;
  i = 0;
  while (i < len) { kw_word[kw_n * 16 + i] = w[i]; i++; }
  kw_len[kw_n] = len;
  kw_kind[kw_n] = k;
  kw_n++;
}

long kw_lookup(char *w, long len) {
  long i;
  i = 0;
  while (i < kw_n) {
    if (kw_len[i] == len) {
      if (memeq(kw_word + i * 16, w, len) == 1) { return kw_kind[i]; }
    }
    i++;
  }
  return -1;
}

void eat(long n) {
  while (n > 0) { col_no++; pos++; n--; }
}

void scan_number() {
  long fs;
  long fc;
  long isflt;
  long firstc;
  fs = pos;
  fc = col_no;
  isflt = 0;
  firstc = in_buf[pos];
  pos++;
  if (firstc == 48 && pos < in_len && in_buf[pos] == 120) {
    eat(1);
    while (pos < in_len && is_hex(in_buf[pos]) == 1) { eat(1); }
    return;
  }
  if (firstc == 46) { isflt = 1; }
  while (pos < in_len && is_dig(in_buf[pos]) == 1) { eat(1); }
  if (pos < in_len && in_buf[pos] == 46) {
    isflt = 1;
    eat(1);
    while (pos < in_len && is_dig(in_buf[pos]) == 1) { eat(1); }
  }
  if (pos < in_len && (in_buf[pos] == 101 || in_buf[pos] == 69)) {
    if (pos + 1 < in_len && (is_dig(in_buf[pos + 1]) == 1 || in_buf[pos + 1] == 43 || in_buf[pos + 1] == 45)) {
      isflt = 1;
      eat(1);
      if (in_buf[pos] == 43 || in_buf[pos] == 45) { eat(1); }
      while (pos < in_len && is_dig(in_buf[pos]) == 1) { eat(1); }
    }
  }
  if (isflt == 1) { emit_find(2, in_buf + fs, pos - fs, line_no, fc); }
}

void scan_word() {
  long ws;
  long wl;
  long fc;
  long k;
  ws = pos;
  fc = col_no;
  pos++;
  while (pos < in_len && is_wc(in_buf[pos]) == 1) { eat(1); }
  wl = pos - ws;
  k = kw_lookup(in_buf + ws, wl);
  if (k >= 0) { emit_find(k, in_buf + ws, wl, line_no, fc); }
}

void scan() {
  long c;
  long fl;
  long fc;
  long ws;
  long wl;
  pos = 0;
  line_no = 1;
  col_no = 0;
  bol = 1;
  in_str = 0;
  in_chr = 0;
  in_lc = 0;
  in_bc = 0;
  while (pos < in_len) {
    c = in_buf[pos];
    if (c == 10) { line_no++; col_no = 0; bol = 1; in_lc = 0; pos++; continue; }
    col_no++;
    if (in_bc == 1) {
      if (c == 42 && pos + 1 < in_len && in_buf[pos + 1] == 47) { col_no++; pos = pos + 2; in_bc = 0; continue; }
      pos++;
      continue;
    }
    if (in_lc == 1) { pos++; continue; }
    if (in_str == 1) {
      if (c == 92 && pos + 1 < in_len) {
        if (in_buf[pos + 1] == 10) { line_no++; col_no = 0; bol = 1; } else { col_no++; }
        pos = pos + 2;
        continue;
      }
      if (c == 34) { in_str = 0; }
      pos++;
      continue;
    }
    if (in_chr == 1) {
      if (c == 92 && pos + 1 < in_len) { col_no++; pos = pos + 2; continue; }
      if (c == 39) { in_chr = 0; }
      pos++;
      continue;
    }
    if (bol == 1 && is_blank(c) == 1) { pos++; continue; }
    if (bol == 1 && c == 35) {
      fl = line_no;
      fc = col_no;
      pos++;
      bol = 0;
      while (pos < in_len && is_blank(in_buf[pos]) == 1) { col_no++; pos++; }
      ws = pos;
      while (pos < in_len && is_wc(in_buf[pos]) == 1) { col_no++; pos++; }
      wl = pos - ws;
      if (wl == 7 && memeq(in_buf + ws, "include", 7) == 1) { emit_find(0, "include", 7, fl, fc); while (pos < in_len && in_buf[pos] != 10) { pos++; } }
      else if (wl == 0) { emit_find(1, "#", 1, fl, fc); }
      else { emit_find(1, in_buf + ws, wl, fl, fc); }
      continue;
    }
    bol = 0;
    if (c == 34) { in_str = 1; pos++; continue; }
    if (c == 39) { in_chr = 1; pos++; continue; }
    if (c == 47 && pos + 1 < in_len && in_buf[pos + 1] == 47) { in_lc = 1; col_no++; pos = pos + 2; continue; }
    if (c == 47 && pos + 1 < in_len && in_buf[pos + 1] == 42) { in_bc = 1; col_no++; pos = pos + 2; continue; }
    if (is_dig(c) == 1 || (c == 46 && pos + 1 < in_len && is_dig(in_buf[pos + 1]) == 1)) { scan_number(); continue; }
    if (is_w0(c) == 1) { scan_word(); continue; }
    if (c == 63) { emit_find(5, "?", 1, line_no, col_no); pos++; continue; }
    if (c == 46 && pos + 2 < in_len && in_buf[pos + 1] == 46 && in_buf[pos + 2] == 46) {
      emit_find(5, "...", 3, line_no, col_no);
      col_no = col_no + 2;
      pos = pos + 3;
      continue;
    }
    pos++;
  }
}

void build_kw() {
  kw_n = 0;
  kw_add("float", 5, 2);
  kw_add("double", 6, 2);
  kw_add("malloc", 6, 3);
  kw_add("calloc", 6, 3);
  kw_add("realloc", 7, 3);
  kw_add("free", 4, 3);
  kw_add("alloca", 6, 3);
  kw_add("xmalloc", 7, 3);
  kw_add("xcalloc", 7, 3);
  kw_add("xrealloc", 8, 3);
  kw_add("xzalloc", 7, 3);
  kw_add("xmemdup", 7, 3);
  kw_add("xstrdup", 7, 3);
  kw_add("strdup", 6, 3);
  kw_add("aligned_alloc", 13, 3);
  kw_add("posix_memalign", 14, 3);
  kw_add("memalign", 8, 3);
  kw_add("valloc", 6, 3);
  kw_add("asm", 3, 4);
  kw_add("__asm__", 7, 4);
  kw_add("__asm", 5, 4);
  kw_add("switch", 6, 5);
  kw_add("case", 4, 5);
  kw_add("default", 7, 5);
  kw_add("enum", 4, 5);
  kw_add("union", 5, 5);
  kw_add("typedef", 7, 5);
  kw_add("static", 6, 5);
  kw_add("extern", 6, 5);
  kw_add("const", 5, 5);
  kw_add("volatile", 8, 5);
  kw_add("register", 8, 5);
  kw_add("do", 2, 5);
  kw_add("goto", 4, 5);
  kw_add("inline", 6, 5);
  kw_add("restrict", 8, 5);
  kw_add("_Bool", 5, 5);
  kw_add("bool", 4, 5);
}

void report() {
  long k;
  long n;
  k = 0;
  while (k < 6) {
    if (found[k] > 0) {
      wr("COUNT ", 6);
      wr(kname(k), knl(k));
      wr(" ", 1);
      n = dec_put(line_buf, found[k]);
      wr(line_buf, n);
      wr("\n", 1);
    }
    k++;
  }
  if (found[2] > 0 || found[4] > 0) { wr("STACK REFUSED\n", 14); }
  else if (found[1] > 0 || found[3] > 0 || found[5] > 0) { wr("STACK WORKFLOW\n", 15); }
  else if (found[0] > 0) { wr("STACK DERIVED\n", 14); }
  else { wr("STACK ATOMS\n", 12); }
  wr("SCANNED ", 8);
  n = dec_put(line_buf, in_len);
  wr(line_buf, n);
  wr(" ", 1);
  n = dec_put(line_buf, line_no);
  wr(line_buf, n);
  wr("\n", 1);
}

long main() {
  long r;
  in_max = 1048575;
  in_len = 0;
  while (1 == 1) {
    if (in_len > in_max) { sys_exit(9); }
    r = in_max + 1 - in_len;
    r = sys_read(0, in_buf + in_len, r);
    if (r < 0) { sys_exit(3); }
    if (r == 0) { break; }
    in_len = in_len + r;
  }
  if (in_len > in_max) { sys_exit(9); }
  build_kw();
  scan();
  report();
  return 0;
}
