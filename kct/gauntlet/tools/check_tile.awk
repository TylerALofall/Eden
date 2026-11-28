# test equipment (A-41): checks one kct_split index against its source file, independently of kct_split.
# usage: LC_ALL=C awk -v size=<bytes> -f check_tile.awk <source> <index>
# prints one line: OK, or BAD with the first reason.
function lineof(o,   lo, hi, mid) {
    lo = 1; hi = nl
    while (lo < hi) {
        mid = int((lo + hi + 1) / 2)
        if (ls[mid] <= o) lo = mid; else hi = mid - 1
    }
    return lo
}
FNR == NR { ls[NR] = off; lt[NR] = $0; off += length($0) + 1; nl = NR; next }
bad != "" { next }
$1 == "TOTAL" {
    total = 1
    if ($4 != size) bad = "TOTAL bytes " $4 " != size " size
    next
}
{
    if ($3 != pos) { bad = "record " $1 " starts at " $3 ", expected " pos; next }
    if ($4 <= 0) { bad = "record " $1 " has length " $4; next }
    if (nl == 0) { bad = "index of an empty file has records"; next }
    lf = lineof($3); ll = lineof($3 + $4 - 1)
    if (lf != $5) { bad = "record " $1 " first line " $5 ", expected " lf; next }
    if (ll != $6) { bad = "record " $1 " last line " $6 ", expected " ll; next }
    if ($2 == "COND" || $2 == "INCLUDE" || $2 == "DIRECTIVE" || $2 == "MACRO") {
        ch = substr(lt[lf], $3 - ls[lf] + 1, 1)
        if (ch != "#") { bad = "record " $1 " " $2 " does not start with #"; next }
    }
    pos += $4
    recs++
}
END {
    if (bad == "" && total != 1) bad = "no TOTAL line"
    if (bad == "" && pos != size) bad = "records end at " pos ", size " size
    if (bad == "") print "OK " recs; else print "BAD " bad
}
