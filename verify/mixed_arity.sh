#!/bin/sh
# Run after make scbm. All generated Prolog, C and object files stay in tmp.
set -eu
root=$(cd "$(dirname "$0")/.." && pwd)
tmp=$(mktemp -d)
trap 'rm -rf "$tmp"' EXIT
cd "$tmp"
mkdir library
cp "$root/library/compiler.pl" library/
export SCBM_HOME="$tmp"
ln -s "$root" scbm
export HOME="$tmp"

# Both arities must contribute variables to the generated C declarations.
cat > mixed.pl <<'PL'
first(X) :- item(X).
first(X) :- item(X).
pair(Y,Z) :- item(Y),item(Z).
pair(Y,Z) :- item(Z),item(Y).
item(a).
item(b).
% Predicate entry labels must avoid C keywords and SCBM labels.
double(a).
double(b).
loop(c).
loop(d).
PL
"$root/scbm" -r <<'PL'
use_module(compiler).
compile_file('./mixed.pl').
halt.
PL
test -s mixed.o
check_goal() {
    echo "Checking $1"
    printf "reconsult('./%s').\n(%s),write(test_passed),nl.\n\nhalt.\n" "$1" "$2" |
        "$root/scbm" -r > result.log
    grep -q test_passed result.log || { cat result.log; exit 1; }
}
check_goal mixed.o 'first(a),pair(a,b)'
check_goal mixed.o 'findall(X,double(X),[a,b]),findall(Y,loop(Y),[c,d])'
echo 'Mixed arity compiler regression test passed'
