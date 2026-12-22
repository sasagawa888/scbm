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
choice(1).
choice(2).
letter(a).
letter(b).
last_choice(p).
last_choice(q).
triple(X,Y,Z) :- choice(X), letter(Y), last_choice(Z).
pruned(X,Y) :- choice(X), !, letter(Y).
retry(X) :- (X = a, fail ; X = b).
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
OUT
status=0
for ext in pl o; do
    "$root/scbm" -r > "$ext.log" <<PL
reconsult('./proof.$ext').
triple(X,Y,Z),write(answer(X,Y,Z)),nl,fail.
pruned(X,Y),write(answer(X,Y)),nl,fail.
retry(X),write(answer(X)),nl,fail.
halt.
PL
    sed -n 's/^.*answer(/answer(/p' "$ext.log" > "$ext.out"
    diff -u expected "$ext.out" || { cat "$ext.log"; status=1; }
done
exit "$status"
