# NOTE 101 - THE TUNNEL MAP v1.2 | KCT LIB | library batch 3 checks (test equipment, host bash, A-41): the predictions of kct/lib/LIB_BATCH_3_ctype.txt, every build redone fresh; portable - each check prints what it got and what it wants; the last line is one VERDICT
# Run:  cd hypervision && bash kct/lib/BATCH3_CHECKS.sh
set -u
export LC_ALL=C
T=${TMPDIR:-/tmp}/kct_batch3_checks
rm -rf "${T:?}" && mkdir -p "$T"
n=0; bad=0
chk() { n=$((n+1)); if [ "$2" = "$3" ]; then echo "PASS B3.$n $1 [$2]"; else echo "FAIL B3.$n $1 [got $2, want $3]"; bad=$((bad+1)); fi; }
L="kct_isspace kct_isdigit kct_tolower kct_toupper"
G=kct/receipts/gemini_atoms_pack1/kct_atoms
GCC="gcc -std=c99 -pedantic -Wall -Wextra -Werror -funsigned-char -ffreestanding -fno-stack-protector -fno-pie -nostdlib -static -O0"
M2=./layer6_m2/m2; M0=./layer5_m0/m0; HX=./layer3_hex2_gen2/hex2_gen2

# the record and the log
h=$(head -n 49 kct/lib/LIB_BATCH_3_ctype.txt | sha256sum | cut -d' ' -f1)
grep -F -q "kct/lib/LIB_BATCH_3_ctype.txt sha256 $h - logged before any copy" hypervision_log_body.txt
chk "record unchanged above its PREDICT log line (sha256 of its first 49 lines is in the log)" "$?" 0
gcc -std=c99 -pedantic -Wall -Wextra -Werror -O2 -ffreestanding -fno-stack-protector -fno-pie -nostdlib -static -o "$T/fnvchain" tools/fnvchain.c
"$T/fnvchain" < hypervision_log_body.txt | cmp -s - hypervision_log.txt
chk "log chain verifies (fnvchain, cmp exit)" "$?" 0
ok=0; for f in $L; do cmp -s kct/lib/$f.c kct/lib/$f.c.txt && ok=$((ok+1)); done
chk "the four blocks and their twins identical" "$ok" 4

# T3 the copies against Gemini's originals (kept verbatim)
d=""; for f in $L; do d="$d$(diff $G/$f.c kct/lib/$f.c | grep -c '^<')$(diff $G/$f.c kct/lib/$f.c | grep -c '^>') "; done
chk "T3 lines removed+added per copy vs his original (isspace isdigit tolower toupper)" "$d" "01 01 12 12 "
chk "T3 the one changed line in tolower and toupper" "$(diff $G/kct_tolower.c kct/lib/kct_tolower.c | grep '^[<>]   ' | tr -s ' ' | tr '\n' '|')$(diff $G/kct_toupper.c kct/lib/kct_toupper.c | grep '^[<>]   ' | tr -s ' ' | tr '\n' '|')" "< return b;|> return c;|< return b;|> return c;|"

# T1 T5 each block alone
ok=0; c1=0; s1=0; mx=0; for f in $L; do { cat kct/lib/$f.c; printf '\nlong main() { return 0; }\n'; } > "$T/$f.g.c"; $M2 < "$T/$f.g.c" > "$T/$f.m0" && $M0 < "$T/$f.m0" > "$T/$f.hex2" && $HX < "$T/$f.hex2" > "$T/$f.bin" && ok=$((ok+1)); [ "$(grep -c '^call_rel32' "$T/$f.m0")" = 1 ] && c1=$((c1+1)); [ "$(awk '/^mov_eax_imm32/ {l=$2} /^syscall/ {printf "%s ", l}' "$T/$f.m0")" = "%60 %0 %1 %2 %3 %60 " ] && s1=$((s1+1)); v=$(grep '^sub_rsp_imm32' "$T/$f.m0" | sed 's/.*%0*//; s/^$/0/' | sort -n | tail -1); [ "$v" -gt "$mx" ] && mx=$v; done
chk "T1 each block passes the gate alone (m2 0, m0 0, hex2 0)" "$ok" 4
chk "T5 no calls / only the prelude's syscall sites / largest frame under 4096" "$c1/$s1/$([ "$mx" -lt 4096 ] && echo yes)" "4/4/yes"
ok=0; for f in $L; do [ "$(./kct/kct_bytes < kct/lib/$f.c | awk '$1=="COUNT" && $3!=0' | wc -l)" = 0 ] && [ "$(grep -c '^[[:space:]]*#' kct/lib/$f.c)" = 0 ] && ok=$((ok+1)); done
chk "T5 kct_bytes finds nothing and no # line, all four" "$ok" 4

# T2 three builds, the C library as the judge
cat kct/lib/kct_isspace.c kct/lib/kct_isdigit.c kct/lib/kct_tolower.c kct/lib/kct_toupper.c kct/lib/tests/ctype_driver.c > "$T/joined.c"
$M2 < "$T/joined.c" > "$T/j.m0" && $M0 < "$T/j.m0" > "$T/j.hex2" && $HX < "$T/j.hex2" > "$T/drv_m2"; a=$?; chmod +x "$T/drv_m2"
$GCC -o "$T/drv_gcc" layer6_m2/tests/shim.c kct/lib/kct_isspace.c kct/lib/kct_isdigit.c kct/lib/kct_tolower.c kct/lib/kct_toupper.c kct/lib/tests/ctype_driver.c 2> "$T/e1"; b=$?
gcc -std=c99 -Wall -Wextra -Werror -O0 -o "$T/ref" kct/lib/tests/ctype_reference.c 2> "$T/e2"; c=$?
chk "builds: m2 chain / gcc ours / C-library reference (exits) and warning bytes" "$a/$b/$c/$(cat "$T/e1" "$T/e2" | wc -c)" "0/0/0/0"
chk "the m2 driver build is the one the run recorded (sha256)" "$(sha256sum "$T/drv_m2" | cut -d' ' -f1)" "75ec37f3b6df93a222b7715e690c0518eb2480869374b4225e6eb2f64b685e38"
"$T/drv_m2" > "$T/m2.txt"; x1=$?; "$T/drv_gcc" > "$T/gcc.txt"; x2=$?; "$T/ref" > "$T/ref.txt"; x3=$?
chk "T2 runs: exits m2/gcc/C library and lines" "$x1/$x2/$x3/$(wc -l < "$T/m2.txt")" "0/0/0/257"
cmp -s "$T/m2.txt" "$T/gcc.txt"; a=$?; cmp -s "$T/m2.txt" "$T/ref.txt"; b=$?
chk "T2 m2 output == gcc output == GNU C library output (cmp exits)" "$a/$b" "0/0"
chk "T2 EOF comes back as EOF (the c = -1 line)" "$(grep '^C -1 ' "$T/m2.txt")" "C -1 0 0 -1 -1"

# T4 the negative control: his originals of tolower and toupper
cat kct/lib/kct_isspace.c kct/lib/kct_isdigit.c $G/kct_tolower.c $G/kct_toupper.c kct/lib/tests/ctype_driver.c | $M2 | $M0 | $HX > "$T/neg"; chmod +x "$T/neg"; "$T/neg" > "$T/neg.txt"
chk "T4 his originals differ from the C library in exactly the EOF line" "$(diff "$T/neg.txt" "$T/ref.txt" | grep -c '^<')/$(diff "$T/neg.txt" "$T/ref.txt" | grep '^<')" "1/< C -1 0 0 255 255"

# T6 the whole table, however long it grows, judged by the compiler
grep -v '^#' kct/lib/KCT_TABLE.txt > "$T/table"; t=$(wc -l < "$T/table")
chk "T6 table: distinct their names / our name = kct_ + their name / file = kct/lib/<our>.c - each equal to the line count" "$(awk '{print $1}' "$T/table" | sort -u | wc -l)/$(awk '$2=="kct_"$1' "$T/table" | wc -l)/$(awk '$3=="kct/lib/"$2".c"' "$T/table" | wc -l)" "$t/$t/$t"
chk "T6 table holds batch 3's four names" "$(grep -c -E '^(isspace|isdigit|tolower|toupper) ' "$T/table")" 4
ok=0; while read -r their our file; do { cat "$file"; printf '\nlong main() { %s(0, 0, 0); return 0; }\n' "$our"; } | $M2 > "$T/t.m0" && $M0 < "$T/t.m0" > "$T/t.hex2" && $HX < "$T/t.hex2" > "$T/t.bin" && ok=$((ok+1)); done < "$T/table"
chk "T6 every table line's file defines its name (file + one call builds 0/0/0)" "$ok" "$t"
{ cat kct/lib/kct_isspace.c; printf '\nlong main() { kct_notdefined(0, 0, 0); return 0; }\n'; } | $M2 > "$T/n.m0"; a=$?; $M0 < "$T/n.m0" > "$T/n.hex2"; b=$?; $HX < "$T/n.hex2" > "$T/n.bin" 2> /dev/null; c=$?
chk "T6 negative control: a name the file lacks stops at hex2 (m2/m0/hex2 exits)" "$a/$b/$c" "0/0/7"
echo "VERDICT checks=$n failed=$bad"
