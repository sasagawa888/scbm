#!/bin/sh
# A numeric head constant must bind the endpoint of a shared variable.
set -eu
root=$(cd "$(dirname "$0")/.." && pwd)
tmp=$(mktemp -d)
trap 'rm -rf "$tmp"' EXIT
cd "$tmp"
ln -s "$root" scbm
mkdir library
cp "$root/library/compiler.pl" library/
export HOME="$tmp" SCBM_HOME="$tmp"

cat > numbers.pl <<'PL'
bindlong(X,1234567890123) :- X=3.
bindbig(X,1234567890123456789012345) :- X=3.
PL
"$root/scbm" -r <<'PL'
use_module(compiler).
compile_file('./numbers.pl').
halt.
PL
test -s numbers.o
for ext in pl o; do
    "$root/scbm" -r > result.log <<PL
['./numbers.$ext'].
findall(ok,bindlong(X,X),L),write(shared_long(L)),nl,fail.
findall(ok,bindbig(X,X),L),write(shared_big(L)),nl,fail.
findall(pair(X,Y),bindlong(X,Y),L),write(pair_long(L)),nl,fail.
findall(pair(X,Y),bindbig(X,Y),L),write(pair_big(L)),nl,fail.
findall(X,bindlong(X,1234567890123),L),write(match_long(L)),nl,fail.
findall(X,bindbig(X,1234567890123456789012345),L),write(match_big(L)),nl,fail.
findall(X,bindlong(X,1234567890124),L),write(miss_long(L)),nl,fail.
findall(X,bindbig(X,1234567890123456789012346),L),write(miss_big(L)),nl,fail.
findall(X,(bindlong(X,X);X=a),L),write(restore_long(L)),nl,fail.
findall(X,(bindbig(X,X);X=a),L),write(restore_big(L)),nl,fail.
halt.
PL
    sed -n 's/^?- //p' result.log | grep -E '^(shared|pair|match|miss|restore)_' > actual
    diff -u - actual <<'EXPECTED'
shared_long([])
shared_big([])
pair_long([pair(3,1234567890123)])
pair_big([pair(3,1234567890123456789012345)])
match_long([3])
match_big([3])
miss_long([])
miss_big([])
restore_long([a])
restore_big([a])
EXPECTED
done
