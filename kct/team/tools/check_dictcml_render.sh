#!/bin/sh
# EYES ONLY (host awk, rule A-38): an outside check of kct_dictcml's render against the source. It shares no code
# with the converter. Usage: sh check_render.sh <source.xml> <render.xml> <workdir>
SRC="$1"; REN="$2"; W="$3"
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
