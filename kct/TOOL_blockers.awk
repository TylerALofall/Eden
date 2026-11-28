# NOTE 101 - THE TUNNEL MAP v1.2 | KCT LIB | test equipment (host awk, A-41): which missing include blocks the most files that could otherwise build (measurement only)
# Usage: awk -f TOOL_blockers.awk tree.txt accepted.txt gate1.txt nonascii.txt includes.txt
#   tree.txt      every file path in the tree
#   accepted.txt  the main set (ATOMS + DERIVED paths)
#   gate1.txt     gate_scan diagnosis rows: path rc= inc= grep= pre= float= heap= asm= unsup= stack=
#   nonascii.txt  path count_of_bytes_above_127 (from kct_bytes)
#   includes.txt  path line directive kind name (real include lines)
# A missing include is keyed by the file it must mean: a quoted name found beside the including file
# keys as that path; anything else keys as <name>; #include MACRO keys as COMPUTED.
# CLEAN file: gate_scan exit 0; no # line but includes; no float, heap, asm or word m2 lacks; no byte above 127.
# Output (stdout):
#   RANK key sole_clean any_clean any_blocked   - sole_clean: clean files for which this key is the ONLY missing include
#   GREEDY step key freed_now freed_total       - fix keys in this order (direct includes only, no chains)
#   SUMMARY lines
function norm(p,   n, i, a, out, k) {
  n = split(p, a, "/"); k = 0
  for (i = 1; i <= n; i++) { if (a[i] == "." || a[i] == "") continue; if (a[i] == ".." && k > 0) { k--; continue }; out[++k] = a[i] }
  p = ""; for (i = 1; i <= k; i++) p = p (i > 1 ? "/" : "") out[i]; return p
}
FILENAME == ARGV[1] { tree[$0] = 1; next }
FILENAME == ARGV[2] { acc[$1] = 1; accl[++na] = $1; next }
FILENAME == ARGV[3] {
  for (i = 2; i <= NF; i++) { split($i, kv, "="); d[kv[1]] = kv[2] }
  g_rc[$1] = d["rc"]; g_pre[$1] = d["pre"]; g_bad[$1] = d["float"] + d["heap"] + d["asm"] + d["unsup"]; next
}
FILENAME == ARGV[4] { nona[$1] = $2; next }
{
  f = $1; if ($3 ~ /^SCAN_RC/) next
  if (f in acc) next
  hasinc[f] = 1
  if ($3 == "include_next") nx[f]++
  kind = $4; name = $5; key = ""
  if (kind == "computed") key = "COMPUTED"
  else {
    if (kind == "quoted") {
      dd = f; sub(/\/[^\/]*$/, "", dd); if (dd == f) dd = ""
      p = norm((dd == "" ? "" : dd "/") name)
      if (p in tree) { if (p in acc && p != f) next; key = p }
    }
    if (key == "") {
      if (!(name in memo)) {
        r = 0
        for (i = 1; i <= na; i++) { a = accl[i]; if (a == name || substr(a, length(a) - length(name)) == "/" name) { r = 1; break } }
        memo[name] = r
      }
      if (memo[name]) next
      key = "<" name ">"
    }
  }
  if (!((f, key) in seen)) { seen[f, key] = 1; miss[f] = miss[f] (miss[f] == "" ? "" : SUBSEP) key; nmiss[f]++ }
}
END {
  for (f in hasinc) {
    if (!(f in miss)) continue
    nb++
    cl = (g_rc[f] == "0" && g_pre[f] - nx[f] == 0 && g_bad[f] == 0 && (nona[f] + 0) == 0) ? 1 : 0
    if (cl) { ncl++; clean[f] = 1 }
    m = split(miss[f], ks, SUBSEP)
    for (j = 1; j <= m; j++) { any_all[ks[j]]++; if (cl) { any_cl[ks[j]]++; if (m == 1) sole[ks[j]]++ } }
  }
  for (k in any_all) printf "RANK %s %d %d %d\n", k, sole[k] + 0, any_cl[k] + 0, any_all[k]
  # greedy over the clean files, direct includes only
  for (step = 1; step <= 15; step++) {
    best = ""; bg = 0
    for (k in any_cl) {
      if (k in picked || k == "COMPUTED") continue
      gain = 0
      for (f in clean) {
        if (f in freed) continue
        m = split(miss[f], ks, SUBSEP); ok = 1; uses = 0
        for (j = 1; j <= m; j++) { if (ks[j] == k) { uses = 1; continue }; if (!(ks[j] in picked)) { ok = 0; break } }
        if (ok && uses) gain++
      }
      if (gain > bg || (gain == bg && gain > 0 && k < best)) { bg = gain; best = k }
    }
    if (bg == 0) break
    picked[best] = 1
    for (f in clean) {
      if (f in freed) continue
      m = split(miss[f], ks, SUBSEP); ok = 1
      for (j = 1; j <= m; j++) if (!(ks[j] in picked)) { ok = 0; break }
      if (ok) { freed[f] = 1; tot++ }
    }
    printf "GREEDY %d %s %d %d\n", step, best, bg, tot
  }
  printf "SUMMARY blocked_files %d clean_blocked_files %d\n", nb, ncl
}
