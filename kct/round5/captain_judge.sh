# the captain's own judge for Astra's round 5 (host bash, test equipment, A-41 eyes only)
# usage: bash captain_judge.sh BIN_DIR CORPUS_FILE... ; prints one row per (tool, file, mode, build) and a tally
export LC_ALL=C
B=$1
shift
T=$(mktemp -d) || exit 1
rows=0
diffs=0
one() {
    # $1 program, $2 mode, $3 file, $4 capture
    : > $4
    case $2 in
        regular) "$1" < "$3" > $4 ;;
        pipe) /usr/bin/cat "$3" | "$1" > $4 ;;
        full) "$1" < "$3" > /dev/full ;;
        shutout) "$1" < "$3" >&- ;;
        shutin) "$1" <&- > $4 ;;
    esac
}
for name in true cat wc; do
    r0=$rows
    d0=$diffs
    for f in "$@"; do
        for mode in regular pipe full shutout shutin; do
            one /usr/bin/$name $mode "$f" $T/g 2> /dev/null
            gs=$?
            for build in s1 s12 gcc; do
                one $B/$build-$name $mode "$f" $T/k 2> /dev/null
                ks=$?
                cmp -s $T/g $T/k
                c=$?
                rows=$((rows + 1))
                v=SAME
                if [ $gs -ne $ks ] || [ $c -ne 0 ]; then v=DIFF; diffs=$((diffs + 1)); fi
                echo "$v $name ${f##*/} $mode $build gnu=$gs tool=$ks cmp=$c"
            done
        done
    done
    echo "TOOL $name rows=$((rows - r0)) same=$((rows - r0 - diffs + d0)) diffs=$((diffs - d0))"
done
rm -rf $T
echo "TALLY rows=$rows diffs=$diffs"
