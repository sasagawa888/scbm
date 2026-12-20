#!/bin/sh
# A failed clause must undo the binding of a query variable to [].
set -eu
root=$(cd "$(dirname "$0")/.." && pwd)
tmp=$(mktemp -d)
trap 'rm -rf "$tmp"' EXIT
cd "$tmp"
mkdir library
cp "$root/library/compiler.pl" library/
ln -s "$root" scbm
export HOME="$tmp" SCBM_HOME="$tmp"

cat > shape.pl <<'PL'
shape([],empty).
shape([a,b,c|T],nonempty) :- shape(T,empty).
PL
"$root/scbm" -r > compile.log <<'PL'
use_module(compiler).
compile_file('./shape.pl').
halt.
PL
test -s shape.o
"$root/scbm" -r > result.log <<'PL'
['./shape.o'].
shape(X,nonempty),write(retried(X)),nl,fail.
(shape(X,missing);var(X),write(nil_restored),nl),fail.
halt.
PL
grep -Fq 'retried([a,b,c])' result.log
grep -Fq 'nil_restored' result.log
