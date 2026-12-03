#!/bin/sh
# cases.sh <scratch> <a|b> <rundir> : runs every 07A case with the KCT programs of build <a|b>.
# The shell only launches programs and records each command and exit (log.txt); kct_inv_fixture writes every
# planted fixture; kct_same_g judges every comparison. Expected bytes come from the committed PREDICT.txt.
S=$1; V=$2; R=$3
P=/home/user/eden/team_inbox/DUET_WAVE2_07A/PREDICT.txt
IN=$S/in; REN=$S/../dict/DICTIONARY_2.cml.xml
mkdir "$R" || exit 9
cd "$R" || exit 9
mkdir exp
I=$S/out/kct_school_inventory_$V/a.elf; F=$S/out/kct_inv_fixture_$V/a.elf; G=$S/out/kct_same_g_$V/a.elf
r() { tag=$1; shift; "$@" > "$tag.out" 2> "$tag.err"; e=$?; echo "$tag EXIT $e | $*" | sed "s#$S/##g" >> log.txt; return $e; }
ARGS="$IN/CLASS_LIST_1.txt $IN/HER_WORDS_1.cml.xml $IN/VAULT_INDEX.txt"
# expected bytes, copied from PREDICT.txt (host sed and printf: extraction of committed text)
sed -n '/^BEGIN$/,/^END$/p' "$P" | sed '1d;$d' > exp/report
sed 's#^\(LESSON 0 .*\)first_fail none$#\1first_fail items/0.1.1.xml (fingerprint differs from the index)#; s#^FAULTS 0$#FAULTS 1#' exp/report > exp/r2
sed 's#^\(LESSON 2 .*\)links_bad 0\(.*\)first_fail none$#\1links_bad 1\2first_fail sight/2.3.2.word (forward pointer)#; s#recipe_links 231697$#recipe_links 231698#; s#^FAULTS 0$#FAULTS 1#' exp/report > exp/r3
printf 'records 3364 | lessons defined 6 | links_ok 231795 | links_bad 0 | faults 0\n' > exp/p1.out
printf 'records 3364 | lessons defined 6 | links_ok 231795 | links_bad 0 | faults 1\n' > exp/r2.out
printf 'records 3364 | lessons defined 6 | links_ok 231795 | links_bad 1 | faults 1\n' > exp/r3.out
printf 'kct_school_inventory: refused: the out report exists; nothing is written over\n' > exp/r1.err
printf 'kct_school_inventory: refused: cannot open the dictionary render\n' > exp/r4.err
printf '' > exp/empty
# B2 planted unequal pair and F1 no overwrite
r B2 $F text $R/pa "aaa"; r B2 $F text $R/pb "bbb"; r B2cmp $G pa pb
printf 'aaa\n' > exp/pa
r F1 $F text $R/pa "zzz"; r F1cmp $G pa exp/pa
# P1 positive
r P1 $I $IN/lib_p $ARGS $REN $R/report
r P1cmp $G report exp/report; r P1out $G P1.out exp/p1.out; r P1err $G P1.err exp/empty
# R1 out exists
r R1 $I $IN/lib_p $ARGS $REN $R/report
r R1err $G R1.err exp/r1.err; r R1out $G R1.out exp/empty; r R1keep $G report exp/report
# R2 one corrupted byte in a copy of the library
cp -r $IN/lib_p $R/lib_r2; rm $R/lib_r2/items/0.1.1.xml
r R2fix $F flip $IN/lib_p/items/0.1.1.xml $R/lib_r2/items/0.1.1.xml 1
r R2fixcmp $G $R/lib_r2/items/0.1.1.xml $IN/lib_p/items/0.1.1.xml
r R2 $I $R/lib_r2 $ARGS $REN $R/report_r2
r R2cmp $G report_r2 exp/r2; r R2out $G R2.out exp/r2.out
# R3 a forward pointer added to a copy of a recipe
cp -r $IN/lib_p $R/lib_r3
r R3fix $F add $R/lib_r3/sight/2.3.2.word "char @2.3.5"
r R3 $I $R/lib_r3 $ARGS $REN $R/report_r3
r R3cmp $G report_r3 exp/r3; r R3out $G R3.out exp/r3.out
# R4 the render is missing: refused, nothing made
r R4 $I $IN/lib_p $ARGS $R/no_such_render $R/report_r4
r R4err $G R4.err exp/r4.err; r R4none $F add $R/report_r4 "x"
rm -r $R/lib_r2 $R/lib_r3
