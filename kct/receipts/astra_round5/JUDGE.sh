#!/bin/bash
# Host judge. Usage: bash JUDGE.sh /absolute/path/to/hypervision NEW_WORK_DIR
set -eu
set -o pipefail
export LC_ALL=C
unset POSIXLY_CORRECT
here=$(cd "$(dirname "$0")" && pwd)
root=$(cd "$1" && pwd)
mkdir "$2"
work=$(cd "$2" && pwd)
gnu=${GNU_BIN:-/usr/bin}
cd "$root"
for name in true cat wc; do
    "$gnu/$name" --version | head -1
    parts=("$here/tools/head.c")
    if [[ $name != true ]]; then
        parts+=(kct/slice2/part_a/kct_read.c kct/slice2/part_a/kct_write.c)
    fi
    if [[ $name == wc ]]; then
        parts+=(kct/lib/kct_isspace.c "$here/atoms/kct_decimal_field.c")
    fi
    cat "${parts[@]}" "$here/tools/kct_$name.c" > "$work/$name.c"
    for build in stage1 stage12; do
        compiler=./kct/cc/kct_cc
        if [[ $build == stage12 ]]; then compiler=./kct/cc/stage1_2/kct_cc; fi
        set +e
        "$compiler" "$work/$name.c" 3>&- </dev/null | ./layer5_m0/m0 | ./layer3_hex2_gen2/hex2_gen2 > "$work/$build-$name"
        codes="${PIPESTATUS[*]}"
        set -e
        echo "build $build $name $codes"
        [[ "$codes" == '0 0 0' ]] || exit 2
        chmod +x "$work/$build-$name"
    done
    gcc -std=c99 -pedantic -Wall -Wextra -Werror -funsigned-char -ffreestanding -fno-stack-protector -fno-pie -nostdlib -static -O0 layer6_m2/tests/shim.c "$work/$name.c" -o "$work/gcc-$name"
    echo "build gcc $name 0"
done
gcc -std=c99 -o "$work/gen" "$here/corpus/generate.c"
"$work/gen" > "$work/mib.bin"
(cd "$work" && echo 'a5286555db71912e921f0a3865b78bbe7824c2ab8ddd175f0006596fb23c8dbc  mib.bin' | sha256sum -c -)
# No shared pipe: each program gets a fresh copy of the same input.
run_case() {
    local prog=$1 mode=$2 file=$3 capture=$4
    : > "$capture.out"
    case $mode in
        regular) "$prog" < "$file" > "$capture.out" ;;
        pipe)
            /usr/bin/cat "$file" 2> "$capture.feeder.err" | "$prog" > "$capture.out"
            local -a exits=("${PIPESTATUS[@]}")
            if [[ $name != true && ${exits[0]} != 0 ]]; then exit 2; fi
            return "${exits[1]}" ;;
        full) "$prog" < "$file" > /dev/full ;;
        shutout) "$prog" < "$file" >&- ;;
        shutin) "$prog" <&- > "$capture.out" ;;
    esac
}
bad=0
total=0
for name in true cat wc; do
    for file in "$here"/corpus/*.bin "$work/mib.bin"; do
        for mode in regular pipe full shutout shutin; do
            set +e
            run_case "$gnu/$name" "$mode" "$file" "$work/g" 2> "$work/g.err"
            gs=$?
            for build in stage1 stage12 gcc; do
                run_case "$work/$build-$name" "$mode" "$file" "$work/k" 2> "$work/k.err"
                ks=$?
                if [[ $build == stage1 ]]; then
                    cp "$work/k.out" "$work/baseline" || exit 2
                    baseline_status=$ks
                else
                    cmp -s "$work/baseline" "$work/k.out" && [[ $baseline_status == "$ks" ]] || exit 2
                fi
                cmp -s "$work/g.out" "$work/k.out"
                cmpcode=$?
                total=$((total+1))
                if [[ $gs != "$ks" || $cmpcode != 0 ]]; then bad=$((bad+1)); fi
                printf '%s %s %s %s gnu=%d tool=%d cmp=%d' "$name" "${file##*/}" "$mode" "$build" "$gs" "$ks" "$cmpcode"
                if [[ -s $work/g.err ]]; then printf ' gnu_stderr=%q' "$(<"$work/g.err")"; fi
                if [[ -s $work/k.err ]]; then printf ' tool_stderr=%q' "$(<"$work/k.err")"; fi
                printf '\n'
            done
            set -e
        done
    done
done
echo "comparisons=$total differences=$bad"
[[ $bad == 0 ]]
