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
echo 'Compiled DCG regression test passed'
