# NOTE 101 - THE TUNNEL MAP v1.2 | KCT | gate bookkeeping (host awk, A-41): EYES ONLY. Reads the rows of kct/stack/TOOL_gate_kcc.sh - what kct_cc said - and applies the Architect's admission passes; compiles nothing, changes nothing.
# Usage: awk -v root=<tree-root> -v passes=<n> -f TOOL_gate_admit.awk <rows>
# Gate 1: compiled (kct_cc 0, m0 0) and opened no tree file -> generation 0.
# Gate 2, pass k: compiled, and every tree file it opened was admitted in an
# earlier pass -> generation 1 + the largest generation among them.
# After the asked passes, the passes go on to the fixed point, reported apart
# (what lies beyond, never admitted).
function norm(p,    n, a, i, k, o, out) {
  if (index(p, root "/") == 1) p = substr(p, length(root) + 2)
  n = split(p, a, "/"); k = 0
  for (i = 1; i <= n; i++) {
    if (a[i] == "." || a[i] == "") continue
    if (a[i] == "..") { if (k > 0) k--; continue }
    o[++k] = a[i]
  }
  out = o[1]; for (i = 2; i <= k; i++) out = out "/" o[i]
  return out
}
{
  f = $1; nf++; files[nf] = f
  comp[f] = ($2 == "kcc=0" && $3 == "m0=0")
  op = $5; sub(/^opened=/, "", op); deps[f] = ""
  if (op != "-") {
    m = split(op, d, ",")
    for (i = 1; i <= m; i++) if (d[i] != "") { x = norm(d[i]); if (x != f && index(" " deps[f], " " x " ") == 0) deps[f] = deps[f] x " " }
  }
}
END {
  for (i = 1; i <= nf; i++) { f = files[i]; if (comp[f] && deps[f] == "") { gen[f] = 0; g1++ } }
  printf "gate 1: compiled with no tree file opened (generation 0): %d\n", g1
  total = g1
  for (pass = 1; pass <= 50; pass++) {
    nn = 0
    for (i = 1; i <= nf; i++) {
      f = files[i]
      if (!comp[f] || (f in gen)) continue
      m = split(deps[f], d, " "); ok = 1; g = 0
      for (j = 1; j <= m; j++) { if (!(d[j] in gen)) { ok = 0; break }; if (gen[d[j]] > g) g = gen[d[j]] }
      if (ok) { nn++; nf_new[nn] = f; ng[nn] = g + 1 }
    }
    for (j = 1; j <= nn; j++) gen[nf_new[j]] = ng[j]
    total += nn
    if (pass <= passes) printf "gate 2 pass %d: admitted %d, total %d\n", pass, nn, total
    else if (nn > 0) printf "beyond the asked passes, pass %d: %d more (not admitted), total %d\n", pass, nn, total
    if (nn == 0) { printf "fixed point after pass %d\n", pass; break }
  }
  held = 0; for (i = 1; i <= nf; i++) { f = files[i]; if (comp[f] && !(f in gen)) held++ }
  printf "compiled but never admitted (a tree file it opened did not compile alone): %d\n", held
  for (i = 1; i <= nf; i++) { f = files[i]; if (f in gen) print "ADMIT", gen[f], f > "/dev/stderr" }
}
