#!/bin/sh
# Exercise REPL continuations with interpreted and compiled alternatives.
set -eu
root=$(cd "$(dirname "$0")/.." && pwd)
tmp=$(mktemp -d)
trap 'rm -rf "$tmp"' EXIT
cd "$tmp"
ln -s "$root" scbm
export HOME="$tmp" SCBM_HOME="$root"
cat > choices.pl <<'PL'
choice(a).
choice(b).
PL
cat > local.pl <<'PL'
match(b).
forward(G) :- call(G).
PL
"$root/scbm" -r > build.log <<'PL'
use_module(compiler).
compile_file('./choices.pl').
halt.
PL
test -s choices.o || { cat build.log; exit 1; }
cat > expected <<'OUT'
hit(conj)
hit(disj)
hit(neg)
hit(pair,a,a)
hit(pair,a,b)
hit(pair,b,a)
hit(pair,b,b)
hit(branch,a)
hit(branch,b)
hit(branch,c)
hit(group,b)
hit(mix,b)
hit(first,a)
hit(cut,a,a)
hit(cut,b,a)
hit(done)
OUT
for ext in pl o; do
    timeout 10 "$root/scbm" -r > result.log <<PL
use_module(stdlib).
use_module(extlib).
reconsult('./choices.$ext').
reconsult('./local.pl').
call((true,true)),write(hit(conj)),nl.
call((fail;true)),write(hit(disj)),nl.
not((true,fail)),write(hit(neg)),nl.
not((fail;true)),write(hit(unexpected)),nl.
call((choice(X),choice(Y))),write(hit(pair,X,Y)),nl,fail.
call((choice(X);X=c)),write(hit(branch,X)),nl,fail.
call(((choice(X),true),X=b)),write(hit(group,X)),nl,fail.
forward((choice(X),match(X))),write(hit(mix,X)),nl,fail.
once((choice(X),true)),write(hit(first,X)),nl,fail.
choice(X),call((choice(Y),!)),write(hit(cut,X,Y)),nl,fail.
write(hit(done)),nl.
halt.
PL
    sed -n 's/^.*hit(/hit(/p' result.log > actual
    diff -u expected actual || { cat result.log; exit 1; }
done
printf 'call((true,42)).\nhalt.\n' | "$root/scbm" -r > invalid.log
grep -q 'Not callable' invalid.log
