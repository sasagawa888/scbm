#!/bin/sh
set -eu
root=$(cd "$(dirname "$0")/.." && pwd)
tmp=$(mktemp -d)
trap 'rm -rf "$tmp"' EXIT
cd "$tmp"
ln -s "$root" scbm
export HOME="$tmp" SCBM_HOME="$root"
cp "$root/verify/dyn.pl" .
cat > nested.pl <<'PL'
item(a).
item(b).
direct(A,B) :- findall(X,item(X),A), item(B).
gather(A) :- findall(X,item(X),A).
wrapped(A,B) :- gather(A), item(B).
retry(A,B) :- item(A), findall(X,item(X),L), L == [a,b], item(B).
PL
"$root/scbm" -r <<'PL'
use_module(compiler).
compile_file('./nested.pl').
compile_file('./dyn.pl').
halt.
PL
test -s nested.o
test -s dyn.o
# Force backtracking without using an outer findall (shared bag storage).
for ext in pl o; do
    "$root/scbm" -r > "$ext.log" <<PL
reconsult('./nested.$ext').
direct(A,B),write(solution(A,B)),nl,fail.
wrapped(A,B),write(solution(A,B)),nl,fail.
direct(_,impossible),write(unexpected_success),nl,fail.
retry(A,B),write(solution(A,B)),nl,fail.
halt.
PL
    if grep -q unexpected_success "$ext.log"; then cat "$ext.log"; exit 1; fi
    sed -n 's/.*solution(/solution(/p' "$ext.log" > "$ext.out"
done
cat > expected <<'OUT'
solution([a,b],a)
solution([a,b],b)
solution([a,b],a)
solution([a,b],b)
solution(a,a)
solution(a,b)
solution(b,a)
solution(b,b)
OUT
diff -u expected pl.out
diff -u expected o.out

"$root/scbm" -r > dyn.log <<'PL'
reconsult('./dyn.o').
test_all(A,B,C,D,E,F,G,H,I,J),write(results(A,B,C,D,E,F,G,H,I,J)),nl,fail.
halt.
PL
grep -Fq 'results([a,b],[a,b],[b],0,1,2,[p,q],[b,c],[b,c,d],[10,20])' dyn.log || { cat dyn.log; exit 1; }
echo 'Nested proof regression passed'
