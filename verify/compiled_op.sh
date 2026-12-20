#!/bin/sh
# Run after make scbm. All generated Prolog, C and object files stay in tmp.
set -eu
root=$(cd "$(dirname "$0")/.." && pwd)
tmp=$(mktemp -d)
trap 'rm -rf "$tmp"' EXIT
cd "$tmp"
mkdir library
for name in compiler list; do
    cp "$root/library/$name.pl" library/
done
export SCBM_HOME="$tmp"
ln -s "$root" scbm
export HOME="$tmp"

cat > single.pl <<'PL'
:- op(500,xfy,zzprobe).
:- use_module(list).
:- op(510,yfx,[zzleft,zzother,#\=]).
:- initialization(write(init_done)).
PL
echo 'probe(X,Y) :- reverse(X,Y).' >> single.pl
"$root/scbm" -r > compile.log <<'PL'
use_module(compiler).
compile_file('./single.pl').
halt.
PL
test -s single.o || { cat compile.log; exit 1; }

# Parse the next query only after loading the object in a fresh process.
"$root/scbm" -r > result.log <<'PL'
reconsult('./single.o').
probe([a,b],[b,a]),current_op(500,xfy,zzprobe),current_op(510,yfx,zzleft),current_op(510,yfx,zzother),write(a zzprobe b),write(a zzleft b),write(a #\= b),write(test_passed),nl.

halt.
PL
grep -q init_done result.log && grep -q test_passed result.log || { cat result.log; exit 1; }
echo 'Compiled operator regression test passed'
