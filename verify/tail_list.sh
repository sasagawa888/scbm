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

# Shared variables in recursive heads and cut-only base clauses.
cp "$root/tests/bench.pl" .
"$root/scbm" -r > compile.log <<'PL'
use_module(compiler).
compile_file('./bench.pl',c).
compile_file('./bench.pl',o).
halt.
PL
# Both recursive branches must count the call skipped by the jump.
awk '
    /^goto loop4;$/ {
        if (prev != "Jinc_proof(th); Sinc_proof(th);") exit 1
        jumps++
    }
    { prev = $0 }
    END { if (jumps != 2) exit 1 }
' bench.c
grep -Fq 'compiling partition/4 tail' compile.log
grep -Fq 'compiling concatenate/3 tail' compile.log
"$root/scbm" -r > result.log <<'PL'
['./bench.o'].
partition([3,1,2,4,0],2,A,B),write(parts(A,B)),nl,fail.
partition([],2,[],[]),write(empty_ok),nl,fail.
partition([1,3],2,[1],[4]),write(unexpected),nl,fail.
concatenate([X,b,X],[c],[a,b,a,c]),write(shared(X)),nl,fail.
(concatenate([X,b],[],[a,c]);X=z),write(restored(X)),nl,fail.
qsort([3,1,2,1],R,[]),write(sorted(R)),nl,fail.
nreverse([a,b,c],R),write(reversed(R)),nl,fail.
halt.
PL
grep -Fq 'parts([1,0],[3,2,4])' result.log
grep -Fq empty_ok result.log
! grep -q unexpected result.log || exit 1
grep -Fq 'shared(a)' result.log
grep -Fq 'restored(z)' result.log
grep -Fq 'sorted([1,1,2,3])' result.log
grep -Fq 'reversed([c,b,a])' result.log

# A shared head without a cut must retain later alternatives.
cp "$root/library/stdlib.pl" library/
cat > probe.pl <<'PL'
:- use_module(stdlib).
probe(X) :- between(1,4,X).
PL
"$root/scbm" -r > compile.log <<'PL'
use_module(compiler).
compile_file('./probe.pl').
halt.
PL
grep -Fq 'compiling between/3 nondet' compile.log
"$root/scbm" -r > result.log <<'PL'
['./probe.o'].
findall(X,probe(X),L),write(answers(L)),nl,fail.
probe(X),X=3,write(found(X)),nl,fail.
halt.
PL
grep -Fq 'answers([1,2,3,4])' result.log
grep -Fq 'found(3)' result.log

# A cut in the base case cannot commit a parent's overlapping branches.
cat > choose.pl <<'PL'
choose([],A,A) :- !.
choose([H|T],A,R) :- H > 0, choose(T,[H|A],R).
choose([H|T],A,R) :- H < 10, choose(T,A,R).
PL
"$root/scbm" -r > compile.log <<'PL'
use_module(compiler).
compile_file('./choose.pl').
halt.
PL
grep -Fq 'compiling choose/3 nondet' compile.log
"$root/scbm" -r > result.log <<'PL'
['./choose.o'].
findall(X,choose([1,2],[],X),L),write(choices(L)),nl,fail.
choose([1],[],[]),write(retried),nl,fail.
halt.
PL
grep -Fq 'choices([[2,1],[1],[2],[]])' result.log
grep -Fq retried result.log

# An uncommitted base case must allow retry after its continuation fails.
cat > steps.pl <<'PL'
steps(N,R) :- N>=0, R is N.
steps(N,R) :- N>0, M is N-1, steps(M,R).
stops(N,R) :- N>=0, !, R is N.
stops(N,R) :- N>0, M is N-1, stops(M,R).
paths([],_).
paths(X,N) :- N>0, M is N-1, paths(X,M).
listdepth([],_).
listdepth([a|T],N) :- N>0, M is N-1, listdepth(T,M).
PL
"$root/scbm" -r > compile.log <<'PL'
use_module(compiler).
compile_file('./steps.pl').
halt.
PL
grep -Fq 'compiling steps/2 nondet' compile.log
grep -Fq 'compiling stops/2 tail' compile.log
grep -Fq 'compiling paths/2 nondet' compile.log
grep -Fq 'compiling listdepth/2 tail' compile.log
for ext in pl o; do
    "$root/scbm" -r > result.log <<PL
['./steps.$ext'].
findall(X,steps(2,X),L),write(steps(L)),nl,fail.
steps(2,X),X=1,write(retried(X)),nl,fail.
findall(X,stops(2,X),L),write(stops(L)),nl,fail.
findall(ok,paths([],2),L),write(paths(L)),nl,fail.
findall(X,listdepth(X,2),L),write(depth(L)),nl,fail.
findall(X,(listdepth(X,2),!),L),write(first(L)),nl,fail.
halt.
PL
    grep -Fq 'steps([2,1,0])' result.log
    grep -Fq 'retried(1)' result.log
    grep -Fq 'stops([2])' result.log
    grep -Fq 'paths([ok,ok,ok])' result.log
    grep -Fq 'depth([[],[a],[a,a]])' result.log
    grep -Fq 'first([[]])' result.log
done
