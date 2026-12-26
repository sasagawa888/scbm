#!/bin/sh
# Repeated arguments must keep their shared binding across typed head matches.
set -eu
root=$(cd "$(dirname "$0")/.." && pwd)
tmp=$(mktemp -d)
trap 'rm -rf "$tmp"' EXIT
cd "$tmp"
ln -s "$root" scbm
mkdir library
cp "$root/library/compiler.pl" library/
export HOME="$tmp" SCBM_HOME="$tmp"

cp "$root/tests/bench.pl" aliases.pl
cat >> aliases.pl <<'PL'

bindpair(X,[H|T]) :- X=[], H=a, T=[].
bindatom(X,a) :- X=b.
bindstr(X,"x") :- X="y".
samepair(X,[H|T]) :- X=[a], H=a, T=[].
sameatom(X,a) :- X=a.
samestr(X,"x") :- X="x".
PL
"$root/scbm" -r > compile.log <<'PL'
use_module(compiler).
compile_file('./aliases.pl').
halt.
PL
test -s aliases.o
for ext in pl o; do
    "$root/scbm" -r > result.log <<PL
['./aliases.$ext'].
findall(A,partition([1],1,A,A),L),write(parts(L)),nl,fail.
findall(X,bindpair(X,X),L),write(badpair(L)),nl,fail.
findall(X,bindatom(X,X),L),write(badatom(L)),nl,fail.
findall(X,bindstr(X,X),L),write(badstr(L)),nl,fail.
findall(X,samepair(X,X),L),write(pair(L)),nl,fail.
findall(X,sameatom(X,X),L),write(atom(L)),nl,fail.
findall(X,samestr(X,X),L),write(str(L)),nl,fail.
findall(X,(samepair(X,X),fail;X=b),L),write(restorepair(L)),nl,fail.
findall(X,(sameatom(X,X),fail;X=b),L),write(restoreatom(L)),nl,fail.
findall(X,(samestr(X,X),fail;X=b),L),write(restorestr(L)),nl,fail.
halt.
PL
    sed -n 's/^?- //p' result.log | grep '^[a-z]' > actual
    diff -u - actual <<'EXPECTED'
parts([])
badpair([])
badatom([])
badstr([])
pair([[a]])
atom([a])
str([x])
restorepair([b])
restoreatom([b])
restorestr([b])
EXPECTED
done
