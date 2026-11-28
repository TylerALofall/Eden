#!/bin/bash
# bash run.sh /absolute/path/to/static-driver NEW_OUTPUT_DIRECTORY
set -euo pipefail
export LC_ALL=C
bin=$1
dir=$2
mkdir "$dir"
here=$(cd "$(dirname "$0")" && pwd)
for key in R E P N C O H B S Z L; do
    printf %s "$key" > "$dir/key"
    run() { "$bin" 3< "$dir/key" > "$dir/$key.bin"; }
    case "$key" in
        R|L) run < "$here/fixtures/regular" ;;
        E) run < "$here/fixtures/empty" ;;
        P) printf X | run ;;
        N) run < /dev/null ;;
        O) (dd bs=1 count=99 of=/dev/null status=none; run) < "$here/fixtures/positioned" ;;
        *) run <&- ;;
    esac
    cmp "$here/expected/$key.bin" "$dir/$key.bin"
    echo "PASS $key"
done
