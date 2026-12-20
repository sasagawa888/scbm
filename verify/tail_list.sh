#!/bin/sh
# Check aliasing and rollback across compiled tail calls.
set -eu
root=$(cd "$(dirname "$0")/.." && pwd)
tmp=$(mktemp -d)
trap 'rm -rf "$tmp"' EXIT
cd "$tmp"
mkdir library
cp "$root/library/compiler.pl" library/
ln -s "$root" scbm
export HOME="$tmp" SCBM_HOME="$tmp"

cat > walk.pl <<'PL'
walk([],A,A).
walk([H|T],A,R) :- 1 =:= 1, walk(T,[H|A],R).
PL
"$root/scbm" -r > compile.log <<'PL'
use_module(compiler).
compile_file('./walk.pl').
halt.
PL
grep -q 'compiling walk/3 tail' compile.log
"$root/scbm" -r > result.log <<'PL'
['./walk.o'].
walk([X,b,X],[],[a,b,a]),write(shared(X)),nl,fail.
walk([X,b,X],[],[a,b,c]),write(unexpected),nl,fail.
walk([1,2],[Y|T],R),Y=z,T=[w],write(R),nl,fail.
(walk([X],[],[a]),fail;X=b),write(restored(X)),nl,fail.
halt.
PL
grep -Fq 'shared(a)' result.log
! grep -q unexpected result.log || exit 1
grep -Fq '[2,1,z,w]' result.log
grep -Fq 'restored(b)' result.log
