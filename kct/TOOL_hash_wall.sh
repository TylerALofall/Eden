# NOTE 101 - THE TUNNEL MAP v1.2 | KCT LIB | test equipment (host bash + awk, A-41): how many include lines the # wall blocks
# Step 1: every .c/.h, gate_scan's # words other than include/include_next (comments skipped)
#   -> g_pp_words.txt: path n_other_hash words(comma list, in file order)
# Step 2: every include line resolved against the WHOLE tree (quoted: same folder first; else
#   every tree file whose path is the name or ends with /name). Target class:
#   OUTSIDE  no file of that name in glibc (system, gcc or generated)
#   HASH     every matching file has # lines other than includes (the wall stops it)
#   GUARD    every matching file's only other # lines look like a guard: exactly ifndef, define, endif
#   MIXED    matches differ
#   CLEAN    every matching file has no # line other than includes
#   NOSCAN   matches are not .c/.h (not scanned)
set -u
export LC_ALL=C
S=/tmp/claude-0/-home-user-Shakti-No-Dream-WithOut-The-Team/6c6f0ae9-8e35-5226-b4a9-359600d1f32c/scratchpad
Q=$S/quarantine
GS=$S/pkg_kct/hypervision/funnel/gate_scan
SRC=$Q/glibc_src/glibc-2.44
cd "$SRC" || exit 99
: > "$Q/g_pp_words.txt"
cat "$Q/g_all_c.txt" "$Q/g_all_h.txt" | while IFS= read -r f; do
  "$GS" < "$f" 2>/dev/null | awk -v f="$f" '$1=="FIND" && $2=="PREPROC" && $5 !~ /^include/ {w[++n]=$5} END{s=""; for(i=1;i<=n;i++){s=s (i>1?",":"") w[i]} print f, n+0, (s==""?"-":s)}' >> "$Q/g_pp_words.txt"
done
awk '
function cls(f,   n, a, i, c, k) {
  if (!(f in nw)) return "NOSCAN"
  if (nw[f] == 0) return "CLEAN"
  n = split(ws[f], a, ","); c["ifndef"]=0; c["define"]=0; c["endif"]=0; k=0
  for (i = 1; i <= n; i++) { if (a[i] in c) c[a[i]]++; else k++ }
  if (k == 0 && n == 3 && c["ifndef"]==1 && c["define"]==1 && c["endif"]==1) return "GUARD"
  return "HASH"
}
function norm(p,   n, i, a, out, k) {
  n = split(p, a, "/"); k = 0
  for (i = 1; i <= n; i++) { if (a[i] == "." || a[i] == "") continue; if (a[i] == ".." && k > 0) { k--; continue }; out[++k] = a[i] }
  p = ""; for (i = 1; i <= k; i++) p = p (i > 1 ? "/" : "") out[i]; return p
}
FILENAME == ARGV[1] { tree[$0] = 1; tl[++nt] = $0; next }
FILENAME == ARGV[2] { nw[$1] = $2; ws[$1] = $3; next }
$3 ~ /^SCAN_RC/ { next }
{
  f = $1; kind = $4; name = $5
  if (kind == "computed") { print f, "COMPUTED", name; next }
  t = ""
  if (kind == "quoted") { d = f; sub(/\/[^\/]*$/, "", d); if (d == f) d = ""; p = norm((d == "" ? "" : d "/") name); if (p in tree) t = cls(p) }
  if (t == "") {
    if (!(name in memo)) {
      seen = ""
      for (i = 1; i <= nt; i++) { a = tl[i]; if (a == name || substr(a, length(a) - length(name)) == "/" name) { c = cls(a); if (seen == "") seen = c; else if (seen != c) seen = "MIXED" } }
      memo[name] = (seen == "" ? "OUTSIDE" : seen)
    }
    t = memo[name]
  }
  print f, t, name
}' "$Q/g_tree.txt" "$Q/g_pp_words.txt" "$Q/g2_includes.txt" > "$Q/hash_wall.txt"
wc -l < "$Q/hash_wall.txt"
