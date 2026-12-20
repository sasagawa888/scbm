#!/bin/sh
set -eu
root=$(cd "$(dirname "$0")/.." && pwd)
tmp=$(mktemp -d)
trap 'rm -rf "$tmp"' EXIT
cd "$tmp"
ln -s "$root" scbm
mkdir library
cp "$root"/library/compiler.pl "$root"/library/stdlib.pl library/
cp "$root"/tests/queens.pl "$root"/tests/bench.pl .
export HOME="$tmp" SCBM_HOME="$tmp"
printf '%s\n' 'kept([]).' 'kept([_|Xs]) :- kept(Xs).' > kept.pl
"$root/scbm" -r > compile.log <<'PL'
use_module(compiler).
compile_file('./queens.pl').
compile_file('./bench.pl').
compile_file('./kept.pl').
halt.
PL
for file in queens bench kept; do
    test -s "$file.o" || { cat compile.log; exit 1; }
done
mv kept.o library/
"$root/scbm" -r > result.log <<'PL'
['./queens.o'].
use_module(kept).
queen([1,2,3,4],[2,4,1,3]),kept([ok]),write(first_ok),nl.
gc(full).
consult('./bench.o').
predicate_property(queen(_,_),static),write(stale_queen).
nreverse([1,2],[2,1]),kept([ok]),write(second_ok),nl.
reconsult('./queens.o').
predicate_property(nreverse(_,_),static),write(stale_reverse).
queen([1,2,3,4],[2,4,1,3]),kept([ok]),write(third_ok),nl.
halt.
PL
for marker in first_ok second_ok third_ok; do
    grep -q "$marker" result.log || { cat result.log; exit 1; }
done
if grep -q stale_ result.log; then cat result.log; exit 1; fi
echo 'Object switching regression test passed'
