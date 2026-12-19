#!/bin/sh
# Run after make scbm. All generated Prolog, C and object files stay in tmp.
set -eu
root=$(cd "$(dirname "$0")/.." && pwd)
tmp=$(mktemp -d)
trap 'rm -rf "$tmp"' EXIT
cd "$tmp"
mkdir library
for name in compiler list stdlib; do
    cp "$root/library/$name.pl" library/
done
export SCBM_HOME="$tmp"
ln -s "$root" scbm
export HOME="$tmp"

cat > library/outer.pl <<'PL'
:- module(outer,[combined/2]).
:- use_module(list).
hidden(X,Y) :- reverse(X,Y).
combined(X,Y) :- hidden(X,Y).
PL
cat > nested.pl <<'PL'
:- use_module(outer).
:- use_module(stdlib).
:- use_module(list).
probe(X,Y) :- combined(X,Y),member(b,Y).
PL
cat > conflict.pl <<'PL'
:- use_module(list).
reverse(a,b).
PL
cp "$root/tests/herbrand.pl" herbrand.pl
sed 's/use_module(list)/use_module(tmp)/;s/use_module(stdlib)/use_module(list)/;s/use_module(tmp)/use_module(stdlib)/' herbrand.pl > swapped.pl
printf '%s\n' 'simple([]).' 'simple([_|Xs]) :- simple(Xs).' > simple.pl
echo ':- use_module(list).' > single.pl
echo 'single(X,Y) :- reverse(X,Y).' >> single.pl

"$root/scbm" -r > compile.log <<'PL'
use_module(compiler).
compile_file('./herbrand.pl').
compile_file('./swapped.pl').
compile_file('./nested.pl').
compile_file('./single.pl').
compile_file('./simple.pl').
halt.
PL
for file in herbrand swapped nested single simple; do
    test -s "$file.o" || { cat compile.log; exit 1; }
done
test "$(grep -c 'compiling reverse/2 ' compile.log)" -eq 4
test "$(grep -c 'compiling member/2 ' compile.log)" -eq 3
grep -q 'compiling outer_hidden/2 ' compile.log

check_goal() {
    echo "Checking $1"
    printf "reconsult('./%s').\n(%s),write(test_passed),nl.\n\nhalt.\n" "$1" "$2" |
        "$root/scbm" -r > result.log
    grep -q test_passed result.log || { cat result.log; exit 1; }
}
for file in herbrand swapped; do
    check_goal "$file.o" 'ctr_set(2,102),skolem(forall(x,exist(y,p(y))),forall(x,p(f(x)))),member(b,[a,b])'
done
check_goal nested.o 'probe([a,b],[b,a])'
check_goal single.o 'single([a,b],[b,a])'
check_goal simple.o 'simple([a])'
check_goal herbrand.pl 'reverse([a,b],[b,a]),member(b,[a,b])'
printf "use_module(compiler).\ncompile_file('./conflict.pl',c).\nhalt.\n" |
    "$root/scbm" -r > conflict.log
grep -q 'Duplicate predicate.*reverse/2' conflict.log
echo 'Multi-module regression tests passed'
