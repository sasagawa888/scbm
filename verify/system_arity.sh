#!/bin/sh
# Check the complete set of arities reported for each built-in.
set -eu
cd "$(dirname "$0")/.."
tmp=$(mktemp -d)
trap 'rm -rf "$tmp"' EXIT
./scbm -r > "$tmp/log" <<'PL'
findall(N,system(compare/N),L),write(compare(L)),nl,fail.
findall(N,system(date_day/N),L),write(date_day(L)),nl,fail.
findall(N,system(gc/N),L),write(gc(L)),nl,fail.
findall(N,system(int_text/N),L),write(int_text(L)),nl,fail.
findall(N,system(recordh/N),L),write(recordh(L)),nl,fail.
halt.
PL
sed -n 's/^?- //p' "$tmp/log" | grep '^[a-z]' > "$tmp/actual"
diff -u - "$tmp/actual" <<'EXPECTED'
compare([3])
date_day([2])
gc([1])
int_text([2])
recordh([3])
EXPECTED
