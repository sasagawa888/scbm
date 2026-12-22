#!/bin/sh
# A final cut commits the callee but leaves the caller's alternatives intact.
set -eu
root=$(cd "$(dirname "$0")/.." && pwd)
tmp=$(mktemp -d)
trap 'rm -rf "$tmp"' EXIT
cd "$tmp"
ln -s "$root" scbm
export HOME="$tmp" SCBM_HOME="$root"
cat > scope.pl <<'PL'
:- use_module(extlib).
choice(a).
choice(b).
inner(Y) :- choice(Y), !.
outside(X,Y) :- choice(X), inner(Y).
follow(X,Y) :- choice(X), inner(Y), true.
pick(X,Y) :- choice(X), once(choice(Y)).
branch(Y) :- (choice(Y), ! ; Y = c).
branched(X,Y) :- choice(X), branch(Y).
descend([],Y) :- choice(Y), !.
descend([_|Xs],Y) :- descend(Xs,Y).
recursive(X,Y) :- choice(X), descend([1,2],Y).
metacut :- call(!).
via_call(X) :- choice(X), metacut.
PL
"$root/scbm" -r > build.log <<'PL'
use_module(compiler).
compile_file('./scope.pl').
halt.
PL
test -s scope.o || { cat build.log; exit 1; }
cat > expected <<'OUT'
answer(outside,a,a)
answer(outside,b,a)
answer(follow,a,a)
answer(follow,b,a)
answer(pick,a,a)
answer(pick,b,a)
answer(branch,a,a)
answer(branch,b,a)
answer(recursive,a,a)
answer(recursive,b,a)
answer(meta,a)
answer(meta,b)
answer(done)
OUT
status=0
for ext in pl o; do
    timeout 10 "$root/scbm" -r > "$ext.log" <<PL
reconsult('./scope.$ext').
outside(X,Y),write(answer(outside,X,Y)),nl,fail.
follow(X,Y),write(answer(follow,X,Y)),nl,fail.
pick(X,Y),write(answer(pick,X,Y)),nl,fail.
branched(X,Y),write(answer(branch,X,Y)),nl,fail.
recursive(X,Y),write(answer(recursive,X,Y)),nl,fail.
via_call(X),write(answer(meta,X)),nl,fail.
write(answer(done)),nl.
halt.
PL
    sed -n 's/^.*answer(/answer(/p' "$ext.log" > "$ext.out"
    diff -u expected "$ext.out" || { cat "$ext.log"; status=1; }
done
exit "$status"
