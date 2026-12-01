#!/bin/sh
# EYES ONLY (host awk, rule A-38): an outside check of kct_dictcml's render against the source. It shares no code
# with the converter. Usage: sh check_render_2.sh <source.xml> <render.xml> <workdir> <kaikki dir> <rfc2119.txt>
# (version 2: also the Wiktionary entries, from jq over the kaikki files, and the RFC 2119 rule words, from awk
# over the RFC text; the kaikki dir holds the 10 kind-of-word files and words/ with the helper-verb pages)
SRC="$1"; REN="$2"; W="$3"; K="$4"; RFC="$5"
export LC_ALL=C

# ---- the source, as fact lines ----
awk '
function dec(s) { gsub(/&lt;/,"<",s); gsub(/&gt;/,">",s); gsub(/&quot;/,"\"",s); gsub(/&apos;/,"\047",s); gsub(/&amp;/,"\\&",s); return s }
function at(n,   r) { if (match($0, " " n "=\"[^\"]*\"")) { r = substr($0, RSTART + length(n) + 3, RLENGTH - length(n) - 4); return r } return "\001" }
function txt(t,   s) { s = $0; sub(".*<" t "[^>]*>", "", s); sub("</" t ">.*", "", s); return dec(s) }
/<LexicalEntry / { e = at("id"); jp = 0; js = 0 }
/<Lemma / { print "E\t" e "\t" dec(at("writtenForm")) "\t" at("partOfSpeech") }
/<Pronunciation/ { jp++; print "P\t" e "\t" jp "\t" txt("Pronunciation"); v = at("variety"); if (v != "\001") print "PA\t" e "\t" jp "\t" v }
/<Form / { print "F\t" dec(at("writtenForm")) "\t" e }
/<Sense / { js++; s = at("id"); print "S\t" e "\t" js "\t" s; print "SM\t" s "\t" at("synset");
            v = at("adjposition"); if (v != "\001") print "SA\t" s "\t" v;
            v = at("subcat"); if (v != "\001") { n = split(v, a, " "); for (i = 1; i <= n; i++) print "SF\t" s "\t" i "\t" a[i] } }
/<SenseRelation / { t = at("relType"); k = s SUBSEP t; ri[k]++; print "R\t" s "\t" t "\t" ri[k] "\t" at("target");
                    v = at("dc:type"); if (v != "\001") print "RK\t" s "\t" t "\t" ri[k] "\t" v }
/<Synset / { y = at("id"); di = 0; xi = 0; print "MP\t" y "\tpos\t" at("partOfSpeech"); print "MP\t" y "\tlexfile\t" at("lexfile");
             print "MP\t" y "\tili\t" at("ili"); v = at("dc:source"); if (v != "\001") print "MP\t" y "\tsource\t" dec(v) }
/<Definition>/ { di++; print "D\t" y "\t" di "\t" txt("Definition") }
/<ILIDefinition>/ { print "MP\t" y "\tili_definition\t" txt("ILIDefinition") }
/<Example/ { xi++; print "X\t" y "\t" xi "\t" txt("Example"); v = at("dc:source"); if (v != "\001") print "XS\t" y "\t" xi "\t" dec(v) }
/<SynsetRelation / { t = at("relType"); k = y SUBSEP t; yi[k]++; print "Y\t" y "\t" t "\t" yi[k] "\t" at("target") }
/<SyntacticBehaviour / { print "FR\t" at("id") "\t" dec(at("subcategorizationFrame")) }
' "$SRC" | sort > "$W/facts_source.txt"

# ---- the render: pass 1 = every path, and the cite under each; pass 2 = the same fact lines ----
awk '
function dec(s) { gsub(/&lt;/,"<",s); gsub(/&gt;/,">",s); gsub(/&quot;/,"\"",s); gsub(/&#9;/,"\t",s); gsub(/&#10;/,"\n",s); gsub(/&#13;/,"\r",s); gsub(/&amp;/,"\\&",s); return s }
function seg(s) { s = dec(s); gsub(/%/,"%25",s); gsub(/\//,"%2F",s); return s }
function grab(k,   r) { if (match($0, " " k "=\"[^\"]*\"")) return substr($0, RSTART + length(k) + 3, RLENGTH - length(k) - 4); return "\001" }
function path(dd,   p, i) { p = ""; for (i = 2; i <= dd; i++) p = p "/" sg[i]; return p }
FNR == 1 { pass++ ; d = 0 }
/^<item / {
  name = grab("name"); val = grab("value"); ref = grab("ref"); self = ($0 ~ /\/>$/)
  d++; nm[d] = dec(name); sg[d] = seg(name); p = path(d)
  if (pass == 1) {
    seen[p]++; if (seen[p] == 2) print "DUP\t" p > "/dev/stderr"
    if (nm[d] == "cite") cite[path(d - 1)] = dec(val)
    if (ref != "\001") { nref++; refs[nref] = dec(ref) }
  } else emit()
  if (self) d--
  next
}
/^<\/item>/ { d--; next }
function emit(   e, i, sp, r, ent, sen, syn, t) {
  if (nm[2] == "frames" && d == 3) { print "FR\t" nm[3] "\t" dec(val); return }
  if (nm[2] != "forms") return
  e = 0; for (i = 3; i <= d; i++) if (nm[i] == "end") { e = i; break }
  if (!e || d == e) return
  sp = ""; for (i = 3; i < e; i++) sp = sp nm[i]
  r = d - e
  if (r == 2 && nm[e+1] == "form_of") { print "F\t" sp "\t" cite[dec(ref)]; return }
  if (nm[e+1] == "form_of") return
  if (nm[e+1] != "n" && nm[e+1] != "v" && nm[e+1] != "a" && nm[e+1] != "s" && nm[e+1] != "r") {
    if (r < 3) return
    if (nm[e+1] == "rule") {
      if (r == 3 && nm[d] == "cite") print "RC\t" sp "\t" nm[e+2] "\t" dec(val)
      if (r == 3 && nm[d] == "definition") print "RD\t" sp "\t" dec(val)
      if (r == 3 && nm[d] == "same_as") { t = dec(ref); sub(/^\/forms\//, "", t); sub(/\/end\/rule\/[0-9]+$/, "", t); gsub(/\//, "", t); print "RS\t" sp "\t" t }
      return
    }
    if (r == 3 && nm[d] == "cite") { print "W\t" dec(val) "\t" sp "\t" nm[e+1]; return }
    if (val != "\001") {
      rel = ""; for (i = e + 3; i <= d; i++) rel = rel (i > e + 3 ? "/" : "") nm[i]
      v = dec(val); gsub(/\n/, "<NL>", v); gsub(/\t/, "<TAB>", v); gsub(/\r/, "<CR>", v)
      print "WV\t" cite[path(e + 2)] "\t" rel "\t" v
    }
    return
  }
  ent = cite[path(e + 2)]
  if (r == 3 && nm[d] == "cite") { print "E\t" ent "\t" sp "\t" nm[e+1]; return }
  if (r == 4 && nm[e+3] == "pronunciation") { print "P\t" ent "\t" nm[d] "\t" dec(val); return }
  if (r == 5 && nm[e+3] == "pronunciation" && nm[d] == "accent") { print "PA\t" ent "\t" nm[d-1] "\t" dec(val); return }
  if (nm[e+3] == "pronunciation" || r < 3) return
  sen = cite[path(e + 3)]
  if (r == 4 && nm[d] == "cite") { print "S\t" ent "\t" nm[e+3] "\t" sen; return }
  if (r == 4 && nm[d] == "adjposition") { print "SA\t" sen "\t" dec(val); return }
  if (r == 5 && nm[d-1] == "frame") { t = dec(ref); sub(/^\/frames\//, "", t); print "SF\t" sen "\t" nm[d] "\t" t; return }
  if (r == 4 && nm[d] == "meaning") { if (ref != "\001") print "SM\t" sen "\t" cite[dec(ref)]; return }
  if (nm[e+4] == "meaning" && r >= 5) {
    syn = cite[path(e + 4)]
    if (r == 5 && (nm[d] == "pos" || nm[d] == "lexfile" || nm[d] == "ili" || nm[d] == "source" || nm[d] == "ili_definition")) { print "MP\t" syn "\t" nm[d] "\t" dec(val); return }
    if (r == 5 && nm[d] == "cite") { print "SM\t" sen "\t" syn; return }
    if (r == 6 && nm[d-1] == "definition") { print "D\t" syn "\t" nm[d] "\t" dec(val); return }
    if (r == 6 && nm[d-1] == "example") { print "X\t" syn "\t" nm[d] "\t" dec(val); return }
    if (r == 7 && nm[d-2] == "example" && nm[d] == "source") { print "XS\t" syn "\t" nm[d-1] "\t" dec(val); return }
    if (r == 6 && nm[d-1] != "definition" && nm[d-1] != "example") { print "Y\t" syn "\t" nm[d-1] "\t" nm[d] "\t" cite[dec(ref)]; return }
    return
  }
  if (r == 5 && nm[d-1] != "frame") { print "R\t" sen "\t" nm[d-1] "\t" nm[d] "\t" cite[dec(ref)]; return }
  if (r == 6 && nm[d] == "kind") { print "RK\t" sen "\t" nm[d-2] "\t" nm[d-1] "\t" dec(val); return }
}
END {
  if (pass >= 1) {
    bad = 0; for (i = 1; i <= nref; i++) if (seen[refs[i]] != 1) { bad++; if (bad <= 5) print "UNRESOLVED\t" refs[i] > "/dev/stderr" }
    print "refs " nref " unresolved " bad > "/dev/stderr"
    n = 0; for (k in seen) n++; print "items " n > "/dev/stderr"
  }
}
' "$REN" "$REN" | sort > "$W/facts_render.txt"

# ---- version 2: the Wiktionary entries, as jq reads them, with the same fields set aside ----
CLEAN='del(.head_templates,.etymology_links,.etymology_templates,.wikipedia,.categories,.translations,.descendants,.original_title,.source)
 | if .senses then .senses |= map(del(.id,.senseid,.categories,.links,.translations,.attestations,.wikipedia,.wikidata,.head_nr,.info_templates,.taxonomic,.raw_glosses,.raw_tags)
     | if .examples then .examples |= map(del(.bold_text_offsets,.bold_translation_offsets,.bold_roman_offsets,.raw_tags,.ruby)) else . end) else . end
 | if .forms then .forms |= map(del(.raw_tags,.links,.head_nr)) else . end'
EMIT='($f + ":" + (input_line_number | tostring)) as $c
 | (["W", $c, .word, .pos] | join("\t")),
   ('"$CLEAN"' | del(.word, .pos, .lang, .lang_code) | paths(type != "object" and type != "array") as $p
     | ["WV", $c, ($p | map(if type == "number" then (. + 1 | tostring) else . end) | join("/")),
        (getpath($p) | tostring | gsub("\n"; "<NL>") | gsub("\t"; "<TAB>") | gsub("\r"; "<CR>"))] | join("\t"))'
{
  for p in article pron prep conj det particle postp contraction intj num; do
    jq -r --arg f "$p.jsonl" "$EMIT" "$K/$p.jsonl"
  done
  for f in $(ls "$K"/words/*.jsonl | sort); do
    b=$(basename "$f")
    jq -r --arg f "$b" "if .pos == \"verb\" then ($EMIT) else empty end" "$f"
  done
} > "$W/facts_wikt_expected.txt"

# ---- version 2: the RFC 2119 rule words, as awk reads the RFC ----
awk '
function trim(s) { sub(/^ +/, "", s); sub(/[ \r]+$/, "", s); return s }
function emit(   s, syn) {
  print "RC\t" kw "\t1\tRFC 2119 section " n; print "RD\t" kw "\t" para
  s = para
  while (match(s, /"[A-Z ]+"/)) { syn = substr(s, RSTART + 1, RLENGTH - 2); print "RC\t" syn "\t1\tRFC 2119 section " n; print "RS\t" syn "\t" kw; s = substr(s, RSTART + RLENGTH) }
}
inpara { if ($0 ~ /^[ \r]*$/) { emit(); inpara = 0 } else para = para " " trim($0); next }
/^[1-9]\. [A-Z][A-Z ]*   / { n = substr($0, 1, 1); line = $0; sub(/^[1-9]\. /, "", line); kw = line; sub(/   .*/, "", kw); rest = line; sub(/^[A-Z ]*   +/, "", rest); para = trim(rest); inpara = 1; next }
END { if (inpara) emit() }
' "$RFC" > "$W/facts_rfc_expected.txt"

sort "$W/facts_source.txt" "$W/facts_wikt_expected.txt" "$W/facts_rfc_expected.txt" > "$W/facts_expected_all.txt"
