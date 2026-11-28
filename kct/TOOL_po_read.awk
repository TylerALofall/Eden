# NOTE 101 - THE TUNNEL MAP v1.2 | KCT LIB | test equipment (host awk, A-41): read a GNU .po text catalog into the same canonical form as TOOL_mo_read.awk, independent of gettext
# Usage: LC_ALL=C awk -f TOOL_po_read.awk FILE.po
# Output, one line per entry:  STATUS<TAB>ORIGINAL<TAB>TRANSLATION<TAB>FLAGS<TAB>LINE
#   STATUS: IN (a catalog compiler must include it: not fuzzy, not obsolete, translation not empty)
#           FUZZY | EMPTY (left out by the compiler). Obsolete (#~) entries are skipped entirely.
#   ORIGINAL: [context \004] msgid [\000 msgid_plural] ; TRANSLATION: msgstr or msgstr[0] \000 msgstr[1] ...
#   FLAGS: the #, flag words joined by + (or -); LINE: the line of its msgid
BEGIN {
  for (i = 1; i < 256; i++) ord[sprintf("%c", i)] = i
  E["n"] = 10; E["t"] = 9; E["\""] = 34; E["\\"] = 92; E["a"] = 7; E["b"] = 8; E["f"] = 12; E["r"] = 13; E["v"] = 11
  H["0"]=0; H["1"]=1; H["2"]=2; H["3"]=3; H["4"]=4; H["5"]=5; H["6"]=6; H["7"]=7; H["8"]=8; H["9"]=9
  H["a"]=10; H["b"]=11; H["c"]=12; H["d"]=13; H["e"]=14; H["f"]=15; H["A"]=10; H["B"]=11; H["C"]=12; H["D"]=13; H["E"]=14; H["F"]=15
  reset()
}
function cb(c) { if (c == 92) return "\\\\"; if (c >= 32 && c <= 126) return sprintf("%c", c); return sprintf("\\%03o", c) }
function canon(s,   r, n, i, c, d, o, k) {
  r = ""; n = length(s); i = 1
  while (i <= n) {
    c = substr(s, i, 1)
    if (c == "\\") {
      d = substr(s, i + 1, 1)
      if (d in E) { r = r cb(E[d]); i += 2; continue }
      if (d ~ /[0-7]/) { o = 0; k = 0; while (k < 3 && substr(s, i + 1 + k, 1) ~ /[0-7]/) { o = o * 8 + substr(s, i + 1 + k, 1); k++ }; r = r cb(o); i += 1 + k; continue }
      if (d == "x") { o = 0; k = 0; while (substr(s, i + 2 + k, 1) in H) { o = o * 16 + H[substr(s, i + 2 + k, 1)]; k++ }; r = r cb(o % 256); i += 2 + k; continue }
      r = r cb(92); i++; continue
    }
    r = r cb(ord[c]); i++
  }
  return r
}
function lit(line) { sub(/^[^"]*"/, "", line); sub(/"[ \t\r]*$/, "", line); return line }
function reset() { ctx = ""; hasctx = 0; id = ""; pl = ""; haspl = 0; split("", st); maxst = -1; field = ""; seen = 0; flags = ""; idline = 0 }
function start() { flags = pending; pending = ""; seen = 1 }
function flush(   o, t, k, status, empty) {
  if (seen) {
    o = (hasctx ? canon(ctx) "\\004" : "") canon(id) (haspl ? "\\000" canon(pl) : "")
    t = ""; empty = 1
    for (k = 0; k <= maxst; k++) { t = t (k > 0 ? "\\000" : "") canon(st[k]); if (st[k] != "") empty = 0 }
    if (haspl && st[0] == "") empty = 1
    status = (flags ~ /(^|\+)fuzzy(\+|$)/) ? "FUZZY" : (empty ? "EMPTY" : "IN")
    print status "\t" o "\t" t "\t" (flags == "" ? "-" : flags) "\t" idline
  }
  reset()
}
/^#~/ { next }
/^#,/ { f = $0; sub(/^#,[ \t]*/, "", f); gsub(/,[ \t]*/, "+", f); gsub(/[ \t\r]+$/, "", f); if (seen) flush(); pending = (pending == "" ? f : pending "+" f); next }
/^#/ { next }
/^msgctxt[ \t]/ { if (seen) flush(); start(); ctx = lit($0); hasctx = 1; field = "ctx"; next }
/^msgid[ \t]/ { if (seen && field != "ctx") flush(); if (!seen) start(); id = lit($0); field = "id"; idline = NR; next }
/^msgid_plural[ \t]/ { pl = lit($0); haspl = 1; field = "pl"; next }
/^msgstr\[[0-9]+\][ \t]/ { k = $0; sub(/^msgstr\[/, "", k); sub(/\].*/, "", k); k += 0; st[k] = lit($0); if (k > maxst) maxst = k; field = "st" k; next }
/^msgstr[ \t]/ { st[0] = lit($0); maxst = 0; field = "st0"; next }
/^[ \t]*"/ {
  s = lit($0)
  if (field == "ctx") ctx = ctx s
  else if (field == "id") id = id s
  else if (field == "pl") pl = pl s
  else if (field ~ /^st/) { k = substr(field, 3) + 0; st[k] = st[k] s }
  next
}
/^[ \t\r]*$/ { if (seen) flush(); pending = ""; next }
END { if (seen) flush() }
