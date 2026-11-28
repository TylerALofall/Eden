# NOTE 101 - THE TUNNEL MAP v1.2 | KCT LIB | test equipment (host awk, A-41): the line numbers of a file's include guard, or nothing (spec: kct/stack/STACK_RUN_3.txt)
# Usage: awk -f TOOL_guard_lines.awk FILE   -> prints "L1,L2,L3," or nothing
# A guard, strictly: the first # line that is not an include is "#ifndef X";
# the next # line is "#define X" with nothing or 1 after X; the #endif that
# closes that #ifndef is the file's last # line; no #else or #elif at the
# guard's own level. Anything else prints nothing and the file is unchanged.
/^[ \t]*#/ {
  s = $0
  sub(/^[ \t]*#[ \t]*/, "", s)
  n = split(s, w, /[ \t]+/)
  if (w[1] == "include" || w[1] == "include_next") next
  nd++; dl[nd] = NR; dd[nd] = w[1]; da[nd] = w[2]; dv[nd] = (n >= 3 ? w[3] : "")
}
END {
  if (nd < 3) exit
  if (dd[1] != "ifndef" || dd[2] != "define") exit
  if (da[1] == "" || da[1] != da[2]) exit
  if (!(dv[2] == "" || dv[2] == "1")) exit
  depth = 0
  for (i = 1; i <= nd; i++) {
    if (dd[i] == "if" || dd[i] == "ifdef" || dd[i] == "ifndef") depth++
    else if (dd[i] == "else" || dd[i] == "elif") { if (depth == 1) exit }
    else if (dd[i] == "endif") { depth--; if (depth == 0) { close_at = i; break } }
  }
  if (close_at != nd) exit
  print dl[1] "," dl[2] "," dl[nd] ","
}
