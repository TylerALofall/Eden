# test equipment (A-41): read clang's -ast-dump text, print every top-level function DEFINITION
# (a FunctionDecl with a CompoundStmt child) as: <name> <first line> <last line>
# clang prints each location relative to the last one printed: "col:N" keeps the line.
function upd(tok,   a, n) {
    if (tok ~ /^col:/) return cur
    n = split(tok, a, ":")
    cur = a[n - 1] + 0
    return cur
}
function flush() {
    if (infn && hasbody && fname != "") print fname, fbeg, fend, (gen ? "GENERATED" : "TEXT")
    infn = 0; hasbody = 0; fname = ""
}
{
    line = $0
    top = (line ~ /^[|`]-/)
    if (top) flush()
    if (!top && infn && line ~ /^[| ] [|`]-CompoundStmt /) hasbody = 1
    isfd = (line ~ /^[|`]-FunctionDecl /)
    rng = ""
    if (isfd) {
        lt = index(line, "<"); gt = index(line, ">")
        if (lt > 0 && gt > lt) rng = substr(line, lt, gt - lt + 1)
    }
    rest = line; k = 0
    while (match(rest, /[^ <>,=]+\.[ch]:[0-9]+:[0-9]+|line:[0-9]+:[0-9]+|col:[0-9]+/)) {
        tok = substr(rest, RSTART, RLENGTH)
        k++; L[k] = upd(tok)
        rest = substr(rest, RSTART + RLENGTH)
    }
    if (isfd && rng != "" && rng !~ /invalid sloc/) {
        nr = gsub(/[^ <>,=]+\.[ch]:[0-9]+:[0-9]+|line:[0-9]+:[0-9]+|col:[0-9]+/, "&", rng)
        fbeg = L[1]; fend = L[1]
        if (nr >= 2) fend = L[2]
        after = substr(line, gt + 1)
        nw = split(after, w, " ")
        fname = ""
        for (i = 2; i <= nw; i++) {
            if (w[i] == "used" || w[i] == "referenced" || w[i] == "invalid" || w[i] == "implicit" || w[i] == "hidden") continue
            if (substr(w[i], 1, 1) == "'") break
            fname = w[i]; break
        }
        infn = 1; hasbody = 0; gen = (after ~ /^ <scratch space>/)
    }
}
END { flush() }
