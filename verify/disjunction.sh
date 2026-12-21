#!/bin/sh
# Check branch selection, shared continuations and rollback.
set -eu
root=$(cd "$(dirname "$0")/.." && pwd)
tmp=$(mktemp -d)
trap 'rm -rf "$tmp"' EXIT
cd "$tmp"
mkdir library
cp "$root/library/compiler.pl" library/
ln -s "$root" scbm
export HOME="$tmp" SCBM_HOME="$tmp"
cat > middle.pl <<'PL'
prefix(1).
prefix(2).
leftside(a).
leftside(b).
rightside(c).
rightside(d).
suffix(x).
suffix(y).
mid(X,Y,Z) :- prefix(X),(leftside(Y);rightside(Y)),suffix(Z).
retry(X,Y) :- prefix(X),(leftside(Y);rightside(Y)),Y=c.
twice(X,Y) :- (leftside(X);rightside(X)),(leftside(Y);rightside(Y)),Y=d.
commit(X,Y) :- prefix(X),(leftside(Y);rightside(Y)),!,suffix(x).
firstchoice(Y,Z) :- (leftside(Y);rightside(Y)),suffix(Z).
walk([],[]).
walk([X|Xs],[Y|Ys]) :- (X=left,leftside(Y);X=right,rightside(Y)),walk(Xs,Ys).
last(Y) :- leftside(Y);rightside(Y).
PL
"$root/scbm" -r > compile.log <<'PL'
use_module(compiler).
compile_file('./middle.pl').
halt.
PL
test -s middle.o || { cat compile.log; exit 1; }

grep -q "compiling walk/2 nondet" compile.log || { cat compile.log; exit 1; }
for ext in pl o; do
    timeout 10 "$root/scbm" -r > "$ext.log" <<PL
reconsult('./middle.$ext').
mid(X,Y,Z),write([X,Y,Z]),nl,fail.
retry(X,Y),write([X,Y]),nl,fail.
twice(X,Y),write([X,Y]),nl,fail.
commit(X,Y),write([X,Y]),nl,fail.
firstchoice(Y,Z),write([Y,Z]),nl,fail.
walk([left,right],Ys),write(Ys),nl,fail.
last(Y),write([Y]),nl,fail.
halt.
PL
    sed -n 's/^?- //; /^\[/p' "$ext.log" > "$ext.answers"
done
test "$(wc -l < pl.answers)" -eq 39
diff -u pl.answers o.answers
echo 'Disjunction regression test passed'
