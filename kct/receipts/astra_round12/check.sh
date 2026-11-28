# Host test equipment. Run with bash, from any directory.
# Arguments: reference mode (gnu94 or replay), reference executable,
#            candidate executable, then corpus paths.
set -eu
export LC_ALL=C
unset POSIXLY_CORRECT
mode=$1
ref=$2
candidate=$3
shift 3
case "$mode" in
  gnu94) version=$("$ref" --version); [[ ${version%%$'\n'*} == 'wc (GNU coreutils) 9.4' ]] || exit 2 ;;
  replay) ;; # Reference must be the original round-5 wc.
  *) exit 2 ;;
esac
t=$(mktemp -d)
trap 'rm -rf "$t"' EXIT
run() {
    case $2 in
        regular) "$1" < "$3" ;;
        pipe) cat "$3" | "$1" ;;
        full) "$1" < "$3" > /dev/full ;;
        shutout) "$1" < "$3" >&- ;;
        shutin) "$1" <&- ;;
    esac
}
rows=0
bad=0
for f in "$@"; do
    [[ -f $f ]] || exit 2
    for setup in regular pipe full shutout shutin; do
        rs=0
        cs=0
        run "$ref" "$setup" "$f" > "$t/reference" 2>/dev/null || rs=$?
        if [[ $mode == replay && $setup == pipe ]]; then
            read -r lines words bytes < "$t/reference"
            printf '%7d %7d %7d\n' "$lines" "$words" "$bytes" > "$t/reference"
        fi
        run "$candidate" "$setup" "$f" > "$t/candidate" 2>/dev/null || cs=$?
        verdict=PASS
        if [[ $rs != "$cs" ]] || ! cmp -s "$t/reference" "$t/candidate"; then
            verdict=FAIL
            bad=$((bad+1))
        fi
        printf '%s %s %s %s expected=%d actual=%d\n' "$verdict" "${candidate##*/}" "${f##*/}" "$setup" "$rs" "$cs"
        rows=$((rows+1))
    done
done
echo "mode=$mode rows=$rows failures=$bad"
[[ $rows -gt 0 && $bad == 0 ]]
