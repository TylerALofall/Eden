# NOTE 101 - THE TUNNEL MAP v1.2 | KCT LIB | test equipment (host awk, A-41): read a GNU .mo/.gmo binary catalog, written from the published .mo format, independent of gettext
# Usage: od -An -v -tu1 FILE | LC_ALL=C awk -f TOOL_mo_read.awk
# Output, one line per entry:  ORIGINAL<TAB>TRANSLATION   in the canonical form below
#   canonical: bytes 32-126 as themselves except backslash; backslash as \\; every other byte as \ooo
#   (so a context separator is \004 and a plural separator is \000)
# Revision 0: the two tables. Revision 0.1 adds system-dependent strings; their segments are
#   written back in .po notation, <NAME> (e.g. <PRIdMAX>). In that section the file stores each
#   segment name and each whole string with its terminating zero byte; one is dropped from each
#   (found by the probe probe_pri.po, compiled by msgfmt: without the drop, false mismatches).
#   On stderr: one line of counts.
# Exit 3: bad magic.
{ for (i = 1; i <= NF; i++) b[n++] = $i + 0 }
function u32(o) {
  if (be) return ((b[o] * 256 + b[o+1]) * 256 + b[o+2]) * 256 + b[o+3]
  return ((b[o+3] * 256 + b[o+2]) * 256 + b[o+1]) * 256 + b[o]
}
function cb(c) {
  if (c == 92) return "\\\\"
  if (c >= 32 && c <= 126) return sprintf("%c", c)
  return sprintf("\\%03o", c)
}
function canon(off, len,   i, s) { s = ""; for (i = 0; i < len; i++) s = s cb(b[off + i]); return s }
function sysdep(d,   off, p, s, size, ref) {
  off = u32(d); p = d + 4; s = ""
  while (1) {
    size = u32(p); ref = u32(p + 4); p += 8
    s = s canon(off, size); off += size
    if (ref == 4294967295) break
    s = s "<" segname[ref] ">"
  }
  sub(/\\000$/, "", s)
  return s
}
END {
  if (b[0] == 222 && b[1] == 18 && b[2] == 4 && b[3] == 149) be = 0
  else if (b[0] == 149 && b[1] == 4 && b[2] == 18 && b[3] == 222) be = 1
  else { print "BAD_MAGIC" > "/dev/stderr"; exit 3 }
  rev = u32(4); major = int(rev / 65536); minor = rev % 65536
  N = u32(8); O = u32(12); T = u32(16)
  for (k = 0; k < N; k++) print canon(u32(O + 8*k + 4), u32(O + 8*k)) "\t" canon(u32(T + 8*k + 4), u32(T + 8*k))
  NS = 0
  if (minor >= 1) {
    M = u32(28); SO = u32(32); NS = u32(36); OS = u32(40); TS = u32(44)
    for (s = 0; s < M; s++) { segname[s] = canon(u32(SO + 8*s + 4), u32(SO + 8*s)); sub(/\\000$/, "", segname[s]) }
    for (k = 0; k < NS; k++) print sysdep(u32(OS + 4*k)) "\t" sysdep(u32(TS + 4*k))
  }
  printf "COUNTS rev=%d.%d plain=%d sysdep=%d bytes=%d\n", major, minor, N, NS, n > "/dev/stderr"
}
