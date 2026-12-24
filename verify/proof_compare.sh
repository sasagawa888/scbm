#!/bin/sh
# Check ordered solutions after retrying and pruning proof continuations.
set -eu
root=$(cd "$(dirname "$0")/.." && pwd)
tmp=$(mktemp -d)
trap 'rm -rf "$tmp"' EXIT
cd "$tmp"
ln -s "$root" scbm
export HOME="$tmp" SCBM_HOME="$root"
cat > proof.pl <<'PL'
guarded([X|Xs],Y,R) :- X =< Y, !, guarded(Xs,Y,R).
guarded([_|_],_,fallback).
guarded([],_,done).
guarded_choice(Y,R) :- choice(Y), guarded([1,2],Y,R).
choice(1).
choice(2).
letter(a).
letter(b).
last_choice(p).
last_choice(q).
triple(X,Y,Z) :- choice(X), letter(Y), last_choice(Z).
pruned(X,Y) :- choice(X), !, letter(Y).
retry(X) :- (X = a, fail ; X = b).
either(X) :- (X = a ; X = b).
skip_first(X) :- (fail ; X = b).
neither(X) :- (X = a, fail ; X = b, fail).
scoped(X,Y) :- choice(X), (Y = a, fail ; Y = b), Y = b.
PL
"$root/scbm" -r > build.log <<'PL'
use_module(compiler).
compile_file('./proof.pl').
halt.
PL
test -s proof.o || { cat build.log; exit 1; }
cat > expected <<'OUT'
answer(1,a,p)
answer(1,a,q)
answer(1,b,p)
answer(1,b,q)
answer(2,a,p)
answer(2,a,q)
answer(2,b,p)
answer(2,b,q)
answer(1,a)
answer(1,b)
answer(b)
answer(either,a)
answer(either,b)
answer(skip,b)
answer(scoped,1,b)
answer(scoped,2,b)
answer(guard,1,fallback)
answer(guard,2,done)
answer(float,done)
answer(float,fallback)
answer(done)
OUT
status=0
for ext in pl o; do
    "$root/scbm" -r > "$ext.log" <<PL
reconsult('./proof.$ext').
triple(X,Y,Z),write(answer(X,Y,Z)),nl,fail.
pruned(X,Y),write(answer(X,Y)),nl,fail.
retry(X),write(answer(X)),nl,fail.
either(X),write(answer(either,X)),nl,fail.
skip_first(X),write(answer(skip,X)),nl,fail.
neither(X),write(answer(neither,X)),nl,fail.
scoped(X,Y),write(answer(scoped,X,Y)),nl,fail.
guarded_choice(Y,R),write(answer(guard,Y,R)),nl,fail.
guarded([1.5],2,R),write(answer(float,R)),nl,fail.
guarded([2.5],2,R),write(answer(float,R)),nl,fail.
guarded([1],2,fallback),write(answer(unexpected)),nl,fail.
write(answer(done)),nl.
halt.
PL
    sed -n 's/^.*answer(/answer(/p' "$ext.log" > "$ext.out"
    diff -u expected "$ext.out" || { cat "$ext.log"; status=1; }
done
exit "$status"
