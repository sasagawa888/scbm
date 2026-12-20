#!/bin/sh
set -eu
root=$(cd "$(dirname "$0")/.." && pwd)
tmp=$(mktemp -d)
trap 'rm -rf "$tmp"' EXIT
cd "$tmp"
ln -s "$root" scbm
export HOME="$tmp" SCBM_HOME="$root"
cp "$root/tests/bench.pl" "$root/tests/queens.pl" .

# Run retractall inside a rule so its variables are shared across clause attempts.
"$root/scbm" -r > clear.log <<'PL'
assertz(item(a)).
assertz(item(b)).
assertz(item(c)).
assertz((clear_items :- retractall(item(X)),var(X))).
clear_items,assertz(item(kept)),findall(Y,item(Y),[kept]),write(cleared),nl.
halt.
PL
grep -q cleared clear.log || { cat clear.log; exit 1; }

"$root/scbm" -r <<'PL'
use_module(compiler).
compile_file('./queens.pl',c).
halt.
PL
mv queens.c single.c
"$root/scbm" -r <<'PL'
use_module(compiler).
compile_file('./bench.pl').
compile_file('./queens.pl',c).
compile_file('./queens.pl',o).
halt.
PL
test -s bench.o
test -s queens.o
cmp single.c queens.c
"$root/scbm" -r > result.log <<'PL'
reconsult('./queens.o').
queen([1,2,3,4],X),!,write(X),nl.
halt.
PL
grep -Fq '[2,4,1,3]' result.log || { cat result.log; exit 1; }
echo 'Sequential compiler regression test passed'
