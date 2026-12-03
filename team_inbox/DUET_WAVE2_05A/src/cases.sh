#!/bin/sh
# cases.sh <scratch> <a|b> <rundir> : runs every 05A case with the KCT programs of build <a|b>.
# The shell only launches programs and records each command and exit; KCT programs write every
# fixture and log; kct_same_g judges every comparison. Expected bytes come from the committed PREDICT.txt.
S=$1; V=$2; R=$3
P=/home/user/eden/kct/shakti/loop/wave2_05a/PREDICT.txt
LIB=/home/user/eden/kct/school/library/LIBRARY_INDEX.txt
mkdir "$R" || exit 9
cd "$R" || exit 9
mkdir exp
F=$S/out/kct_fixture_g_$V/a.elf; C=$S/out/kct_counts_$V/a.elf; G=$S/out/kct_same_g_$V/a.elf
M=$S/out/kct_mathcheck_$V/a.elf; SP=$S/out/kct_selfplay_$V/a.elf
r() { tag=$1; shift; "$@" > "$tag.out" 2> "$tag.err"; e=$?; echo "$tag EXIT $e | $*" | sed "s#$S/out/##g" >> log.txt; return $e; }
sz() { echo "$1 SIZE $(wc -c < "$2") $2" >> log.txt; }
# expected bytes, copied from PREDICT.txt lines (host sed, eyes: extraction of committed text)
sed -n 22,29p "$P" > exp/N1; sed -n 31,41p "$P" > exp/N2; sed -n 43,44p "$P" > exp/N3
printf '' > exp/empty
# ---- PART 1 counts
r C1 $F logbytes L 0; sz C1 L
for s in "the cat sat" "the dog sat" "the cat ran" "cat the"; do r C2 $C add L "$s"; done
sz C2 L
r C3 $C next L the N1; r C3cmp $G N1 exp/N1
r C4 $C next L cat N2; r C4cmp $G N2 exp/N2
r C5 $C next L fox N3; r C5cmp $G N3 exp/N3
r C6 $C next L the N1b; r C6 $C next L cat N2b; r C6 $C next L fox N3b
r C6cmp $G N1 N1b; r C6cmp $G N2 N2b; r C6cmp $G N3 N3b
r C7 $F logbytes T 0; for s in "the cat sat" "the dog sat" "the cat ran" "cat the"; do r C7 $C add T "$s"; done
r C7cmp $G L T
r C8 $C add L "the	cat"; r C8cmp $G L T
r C9 $C next L the N1; r C9cmp $G N1 N1b
r C10 $F fill F1 97 1; r C10t $F fill F1t 97 1
r C10add $C add F1 a; r C10next $C next F1 a O10
if [ -e O10 ]; then echo "C10 O10 EXISTS" >> log.txt; else echo "C10 O10 absent" >> log.txt; fi
sz C10 F1; r C10cmp $G F1 F1t
r C11 $F logbytes L11 1048573; r C11 $C add L11 a; sz C11 L11
r C11t $F logbytes L11t 1048573; r C11t $C add L11t a; r C11cmp $G L11 L11t
r C12 $F logbytes L12 1048574; r C12add $C add L12 a; sz C12 L12
r C12t $F logbytes L12t 1048574; r C12cmp $G L12 L12t
# ---- PART 2 math
r M1 $M "17 + 18 = 34"; r M2 $M "17 + 18 = ?"; r M3 $M "1 - 3 = -2"; r M4 $M "7 / 2 = ?"; r M5 $M "5 / 0 = ?"
r M6q $M "999999999 * 999999999 = ?"; r M6a $M "999999999 * 999999999 = 999999998000000001"
r M7a $M "1000000000 + 1 = ?"; r M7b $M "1 + 1000000000 = ?"
# M8 bulk: every lesson 5 layer 2-5 caption from the library index (awk lists them: eyes)
awk -F' [|] ' '$1 ~ /^5\.[2-5]\./ {print $3}' "$LIB" > captions.txt
awk -F' = ' '$2 != "?" {print $2}' captions.txt > exp/M8_answers
: > M8_stdout_answers; : > M8_exits
while IFS= read -r cap; do
  "$M" "$cap" > m8.one 2>> M8.err; e=$?
  echo "$e" >> M8_exits
  case "$cap" in *"= ?") cat m8.one >> M8_stdout_questions ;; *) cat m8.one >> M8_stdout_answers ;; esac
done < captions.txt
echo "M8 captions $(wc -l < captions.txt) exit0 $(grep -c '^0$' M8_exits) exit3 $(grep -c '^3$' M8_exits) other $(grep -vc '^[03]$' M8_exits) errbytes $(wc -c < M8.err)" >> log.txt
r M8cmp $G M8_stdout_answers exp/M8_answers
# ---- PART 3 self-play
printf 'made 8\npassed 8\nappended 8\n' > exp/P1_stdout
printf 'made 8\npassed 7\nappended 7\n' > exp/P3_stdout
printf 'kct_selfplay: failed the check, not appended: 3 + 3 = 7\n' > exp/P3_stderr
r P1 $F logbytes A 0; r P1 $F logbytes B 0
r P1A $SP 42 8 A; r P1B $SP 42 8 B; sz P1 A
for s in "3 + 3 = 6" "11 * 20 = 220" "20 + 17 = 37" "126 / 14 = 9" "18 - 11 = 7" "7 + 8 = 15" "16 * 5 = 80" "5 - 2 = 3"; do r P1e $C add exp/A "$s"; done
r P1cmp $G A B; r P1cmp $G A exp/A; r P1cmp $G P1A.out P1B.out; r P1cmp $G P1A.out exp/P1_stdout
: > P2_stdout; : > exp/P2
while IFS= read -r line; do "$M" "$line" >> P2_stdout 2>>P2.err; echo "P2 EXIT $? | $line" >> log.txt; echo "${line##*= }" >> exp/P2; done < A
r P2cmp $G P2_stdout exp/P2
r P3 $F logbytes Cl 0; r P3 $SP 42 8 Cl plant
for s in "11 * 20 = 220" "20 + 17 = 37" "126 / 14 = 9" "18 - 11 = 7" "7 + 8 = 15" "16 * 5 = 80" "5 - 2 = 3"; do r P3e $C add exp/C "$s"; done
sz P3 Cl; r P3cmp $G Cl exp/C; r P3cmp $G P3.out exp/P3_stdout; r P3cmp $G P3.err exp/P3_stderr
if grep -q '3 + 3 = 7' Cl; then echo "P3 wrong line PRESENT" >> log.txt; else echo "P3 wrong line absent" >> log.txt; fi
r P4 $F logbytes L4 1048480; r P4 $SP 42 8 L4; sz P4 L4
r P5 $F logbytes L5 1048481; r P5 $SP 42 8 L5; sz P5 L5
r P5t $F logbytes L5t 1048481; r P5cmp $G L5 L5t
echo DONE >> log.txt
