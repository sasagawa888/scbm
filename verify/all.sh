#!/bin/sh
# Run after make scbm. Check the complete case list, including missing results.
set -eu
cd "$(dirname "$0")/.."
export SCBM_HOME="$PWD"
tmp=$(mktemp -d)
trap 'rm -rf "$tmp"' EXIT
sed -n 's/^test(\([a-zA-Z0-9_]*\)) *:-.*/\1/p' verify/all.pl > "$tmp/names"
test -s "$tmp/names"
printf "['verify/all.pl'].\nhalt.\n" | ./scbm -r > "$tmp/log" || {
    cat "$tmp/log"
    exit 1
}
awk '
NR == FNR {
    if ($1 in expected) {print "Duplicate case:", $1; bad=1}
    expected[$1]=1
    next
}
/^PASS |^FAIL / {
    if (!($2 in expected) || seen[$2]++) {print "Unexpected result:", $0; bad=1}
    if ($1=="PASS") passed++
    else {print; failed++}
}
/^wrong / {print; bad=1}
/^All tests are done$/ {done=1}
END {
    for (name in expected) if (!seen[name]) {print "Missing:", name; bad=1}
    printf "all.pl: %d passed, %d failed\n", passed, failed
    if (!done) print "Incomplete run"
    exit (bad || failed || !done)
}' "$tmp/names" "$tmp/log"
