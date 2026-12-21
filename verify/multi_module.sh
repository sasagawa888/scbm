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
hidden([X|_],X).
combined(X,Y) :- hidden(X,Y).
PL
cat > caller.pl <<'PL'
:- use_module(outer).
:- use_module(stdlib).
:- use_module(list).
probe(X,Y) :- reverse(X,Y),combined(Y,b),member(b,Y).
PL
cat > conflict.pl <<'PL'
:- use_module(list).
reverse(a,b).
PL
# Keep the goal identical and vary only the module order.
write_order_case() {
    cat > "$1_first.pl" <<PL
:- use_module($1).
:- use_module($2).
order_probe(X,Y) :- reverse(X,Y),member(b,Y).
PL
}
write_order_case list stdlib
write_order_case stdlib list
printf '%s\n' 'simple([]).' 'simple([_|Xs]) :- simple(Xs).' > simple.pl
echo ':- use_module(list).' > single.pl
echo 'single(X,Y) :- reverse(X,Y).' >> single.pl

"$root/scbm" -r > compile.log <<'PL'
use_module(compiler).
compile_file('./list_first.pl').
compile_file('./stdlib_first.pl').
compile_file('./caller.pl').
compile_file('./single.pl').
compile_file('./simple.pl').
halt.
PL
for file in list_first stdlib_first caller single simple; do
    test -s "$file.o" || { cat compile.log; exit 1; }
done
test "$(grep -c 'compiling reverse/2 ' compile.log)" -eq 4
test "$(grep -c 'compiling member/2 ' compile.log)" -eq 3

check_goal() {
    echo "Checking $1"
    printf "reconsult('./%s').\n(%s),write(test_passed),nl.\n\nhalt.\n" "$1" "$2" |
        "$root/scbm" -r > result.log
    grep -q test_passed result.log || { cat result.log; exit 1; }
}
for file in list_first stdlib_first; do
    check_goal "$file.o" 'order_probe([a,b],[b,a])'
    check_goal "$file.pl" 'order_probe([a,b],[b,a])'
done

# Keep the Herbrand integration check independent of the import-order cases.
cp "$root/tests/herbrand.pl" herbrand.pl
"$root/scbm" -r > herbrand.log <<'PL'
use_module(compiler).
compile_file('./herbrand.pl').
halt.
PL
test -s herbrand.o || { cat herbrand.log; exit 1; }
check_goal herbrand.o 'ctr_set(2,102),skolem(forall(x,exist(y,p(y))),forall(x,p(f(x)))),member(b,[a,b])'
check_goal herbrand.pl 'reverse([a,b],[b,a]),member(b,[a,b])'
grep -q 'compiling outer_hidden/2 ' compile.log || { grep 'hidden/2 ' compile.log; exit 1; }
check_goal caller.o 'probe([a,b],[b,a])'
check_goal caller.pl 'probe([a,b],[b,a])'
check_goal single.o 'single([a,b],[b,a])'
check_goal simple.o 'simple([a])'
printf "use_module(compiler).\ncompile_file('./conflict.pl',c).\nhalt.\n" |
    "$root/scbm" -r > conflict.log
grep -q 'Duplicate predicate.*reverse/2' conflict.log
echo 'Multi-module regression tests passed'
