#!/bin/sh
set -eu
root=$(cd "$(dirname "$0")/.." && pwd)
tmp=$(mktemp -d)
trap 'rm -rf "$tmp"' EXIT
cd "$tmp"
ln -s "$root" scbm
export HOME="$tmp" SCBM_HOME="$root"
cp "$root/tests/dcgtest.pl" .
"$root/scbm" -r <<'PL'
use_module(compiler).
compile_file('./dcgtest.pl').
halt.
PL
test -s dcgtest.o

# A fresh process must resolve both phrase arities from the object alone.
"$root/scbm" -r > result.log <<'PL'
reconsult('./dcgtest.o').
t1,t2,t3,t4,t5,t6,t7,t8,t9,t10,t11,write(dcg_passed),nl.
not(phrase(([a],!,[b];[a],[c]),[a,c])),write(cut_passed),nl.
not(phrase(same_pair,[a,b])),not(phrase(branch,[a,b,d])),write(rejection_passed),nl.
halt.
PL
for marker in dcg_passed cut_passed rejection_passed; do
    grep -q "$marker" result.log || { cat result.log; exit 1; }
done

# A grouped action must run all comparisons and preserve the remaining input.
cp "$root/example/dcg.pl" .
"$root/scbm" -r <<'PL'
use_module(compiler).
compile_file('./dcg.pl').
halt.
PL
test -s dcg.o
for ext in pl o; do
    "$root/scbm" -r > result.log <<PL
['./dcg.$ext'].
phrase(digit(3),[51]),phrase(digit(0),[48,97],[97]),write(digit_ok),nl.
findall(D,phrase(digit(D),[57]),L),write(upper(L)),nl,fail.
findall(D,phrase(digit(D),[47]),L),write(below(L)),nl,fail.
findall(D,phrase(digit(D),[58]),L),write(above(L)),nl,fail.
halt.
PL
    for marker in digit_ok 'upper([9])' 'below([])' 'above([])'; do
        grep -Fq "$marker" result.log || { cat result.log; exit 1; }
    done
done
echo 'Compiled DCG regression test passed'
