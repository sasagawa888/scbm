#!/bin/sh
# GCC must retain the computed-goto targets under the default -O3 -flto.
set -eu
root=$(cd "$(dirname "$0")/.." && pwd)
tmp=$(mktemp -d)
trap 'rm -rf "$tmp"' EXIT
cd "$tmp"
ln -s "$root" scbm
mkdir library
cp "$root/library/compiler.pl" library/
cp "$root/example/length.pl" "$root/example/monkey.pl" .
export HOME="$tmp" SCBM_HOME="$tmp"

cat > probe.pl <<'PL'
:- dynamic(dyn1/1).
probe(X) :- Goal = dyn1(X), call(Goal).
PL
for name in length monkey probe; do
    "$root/scbm" -r <<PL
use_module(compiler).
compile_file('./$name.pl').
halt.
PL
    test -s "$name.o"
done

"$root/scbm" -r > length.log <<'PL'
['./length.o'].
findall(N,len([],N),L),write(empty(L)),nl,fail.
findall(N,len([a,b,c],N),L),write(lengths(L)),nl,fail.
halt.
PL
grep -Fq 'empty([0])' length.log
grep -Fq 'lengths([3])' length.log

"$root/scbm" -r > monkey.log <<'PL'
['./monkey.o'].
canget(state(atdoor,onfloor,atwindow,hasnot)),!,write(solved),nl.
halt.
PL
grep -Fq 'graspsolved' monkey.log

"$root/scbm" -r > probe.log <<'PL'
['./probe.o'].
assertz(dyn1(a)).
assertz(dyn1(b)).
findall(X,probe(X),L),write(found(L)),nl,fail.
halt.
PL
grep -Fq 'found([a,b])' probe.log
