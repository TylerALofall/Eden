# NOTE 101 - THE TUNNEL MAP v1.2 | KCT LIB | test equipment (host awk, A-41): resolve include names against the accepted set
# Usage: awk -f gate2_resolve.awk tree_files.txt accepted.txt includes.txt
# Rule: quoted "n" -> the file dirname(F)/n if it exists in the tree (accepted
# or not, that IS the file); otherwise, and for <n> and include_next, every
# accepted file whose path is n or ends with /n. computed -> unresolved.
# Output per file with includes: path status n_inc n_unres n_ambig deps
#   status CANDIDATE (every include resolves) or BLOCKED
#   deps: comma list of resolved accepted paths, each once; ambiguous names
#   list all matches joined by |
function norm(p,   n, i, a, out, k) {
  n = split(p, a, "/"); k = 0
  for (i = 1; i <= n; i++) {
    if (a[i] == "." || a[i] == "") continue
    if (a[i] == ".." && k > 0) { k--; continue }
    out[++k] = a[i]
  }
  p = ""
  for (i = 1; i <= k; i++) p = p (i > 1 ? "/" : "") out[i]
  return p
}
FILENAME == ARGV[1] { tree[$0] = 1; next }
FILENAME == ARGV[2] { acc[$0] = 1; nacc++; accl[nacc] = $0; next }
{
  f = $1; dir = $3; kind = $4; name = $5
  if (dir ~ /^SCAN_RC/) next
  if (!(f in seen)) { seen[f] = 1; order[++nf] = f }
  ninc[f]++
  res = ""
  if (kind == "computed") { nunres[f]++; next }
  if (kind == "quoted") {
    d = f; sub(/\/[^\/]*$/, "", d); if (d == f) d = ""
    p = norm((d == "" ? "" : d "/") name)
    if (p in tree) {
      if (p in acc && p != f) res = p
      else { nunres[f]++; next }
    }
  }
  if (res == "") {
    cnt = 0; m = ""
    for (i = 1; i <= nacc; i++) {
      a = accl[i]
      if (a == f) continue
      if (a == name || substr(a, length(a) - length(name)) == "/" name) { cnt++; m = m (cnt > 1 ? "|" : "") a }
    }
    if (cnt == 0) { nunres[f]++; next }
    if (cnt > 1) nambig[f]++
    res = m
  }
  if (index("," deps[f] ",", "," res ",") == 0) deps[f] = deps[f] (deps[f] == "" ? "" : ",") res
}
END {
  for (j = 1; j <= nf; j++) {
    f = order[j]
    if (f in acc) continue
    st = (nunres[f] + 0 == 0) ? "CANDIDATE" : "BLOCKED"
    print f, st, ninc[f] + 0, nunres[f] + 0, nambig[f] + 0, (deps[f] == "" ? "-" : deps[f])
  }
}
