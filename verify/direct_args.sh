#!/bin/sh
# Check direct head arguments, repeated variables and cut on reverse calls.
set -eu
root=$(cd "$(dirname "$0")/.." && pwd)
tmp=$(mktemp -d)
trap 'rm -rf "$tmp"' EXIT
cd "$tmp"
mkdir library
cp "$root/library/compiler.pl" "$root/library/stdlib.pl" library/
ln -s "$root" scbm
export HOME="$tmp" SCBM_HOME="$tmp"

echo ':- use_module(stdlib).' > sort.pl
cat "$root/bench/qsort.pl" >> sort.pl
cat >> sort.pl <<'PL'

same_head(X,[X],left) :- same_head(X,X,done).
same_head([X],X,right) :- same_head(X,X,done).
same_head(_,_,done).
pick_limit(2).
pick_limit(3).
outer(X) :- pick_limit(X), partition([1,2],X,[1,2],[]).
fallback(first) :- partition([1,2],3,[1,2],[]), fail.
fallback(second).
walk_cut([X|Xs],Y,R) :- X =< Y, !, walk_cut(Xs,Y,R).
walk_cut([],_,a).
walk_cut([],_,b).
walk_cut([_|_],_,other).
overlap([X|Xs],Y,R) :- X =< Y, !, overlap(Xs,Y,R).
overlap([X|Xs],Y,R) :- overlap(Xs,Y,R).
overlap([],_,end).
overlap([_|_],_,more).
PL
"$root/scbm" -r > compile.log <<'PL'
use_module(compiler).
compile_file('./sort.pl',c).
compile_file('./sort.pl',o).
halt.
PL
test -s sort.o
sed -n '/^partition_4_0:/,/^partition_4_1:/p' sort.c > first
grep -Fq 'varY = arg2;' first
grep -Fq 'varL2 = arg4;' first
grep -Fq 'varX = Jcar(i)' first
grep -Fq 'Smake_nondet(&&partition_4,0,th)' first
test "$(grep -c 'advanced = 1; continue;' first)" -eq 2
if grep -Eq 'Smake_det|Scut\(' first; then exit 1; fi
"$root/scbm" -r > result.log <<'PL'
['./sort.o'].
findall(R,qsort([3,1,3,2],R,[]),Rs),write(sorted(Rs)),nl,fail.
findall(L,partition(L,3,[1],[4]),Ls),write(reverse_cut(Ls)),nl,fail.
findall(L,partition(L,3,[],[1]),Ls),write(second(Ls)),nl,fail.
findall(X,same_head(X,[a],left),Xs),write(left(Xs)),nl,fail.
findall(X,same_head([b],X,right),Xs),write(right(Xs)),nl,fail.
(partition([1],3,A,B),fail;var(A),var(B),write(restored),nl),fail.
findall(T,partition([1|T],3,[1],[4]),Ts),write(open_tail(Ts)),nl,fail.
findall(X,partition([X,X],3,[1,1],[]),Xs),write(shared(Xs)),nl,fail.
findall(X,partition([X],3,[4],[1]),Xs),write(retry(Xs)),nl,fail.
findall(X,partition([X|bad],3,[1],[]),Xs),write(improper(Xs)),nl,fail.
findall(X,(L=[X],partition(L,3,[2],[])),Xs),write(bound(Xs)),nl,fail.
findall(X,outer(X),Xs),write(outer(Xs)),nl,fail.
findall(X,fallback(X),Xs),write(fallback(Xs)),nl,fail.
findall(X,walk_cut([1,2],3,X),Xs),write(inner(Xs)),nl,fail.
findall(X,walk_cut([1,4],3,X),Xs),write(mixed(Xs)),nl,fail.
findall(X,overlap([1,4],3,X),Xs),write(overlap(Xs)),nl,fail.
findall(X,partition([1,2],3,[1],X),Xs),write(retry_head(Xs)),nl,fail.
findall(T,partition([4,1|T],3,[1,2],[4,5]),Ts),write(prefix_tail(Ts)),nl,fail.
findall([A,B],partition([4,1,2.5,-1],2,A,B),Xs),write(prefix_float(Xs)),nl,fail.
findall([A,B],partition([1,4,2,5,3],3,A,B),Xs),write(both(Xs)),nl,fail.
halt.
PL
grep -Fq 'sorted([[1,2,3,3]])' result.log
grep -Fq 'reverse_cut([[1,4]])' result.log
grep -Fq 'second([[1]])' result.log
grep -Fq 'left([a])' result.log
grep -Fq 'right([b])' result.log
grep -Fq 'restored' result.log
grep -Fq 'open_tail([[4]])' result.log
grep -Fq 'shared([1])' result.log
grep -Fq 'retry([])' result.log
grep -Fq 'improper([])' result.log
grep -Fq 'bound([2])' result.log
grep -Fq 'outer([2,3])' result.log
grep -Fq 'fallback([second])' result.log
grep -Fq 'inner([a,b])' result.log
grep -Fq 'mixed([other])' result.log
grep -Fq 'overlap([end,more])' result.log
grep -Fq 'retry_head([[2]])' result.log
grep -Fq 'prefix_tail([[2,5]])' result.log
grep -Fq 'prefix_float([[[1,-1],[4,2.5]]])' result.log
grep -Fq 'both([[[1,2,3],[4,5]]])' result.log
