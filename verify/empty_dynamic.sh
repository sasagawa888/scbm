#!/bin/sh
set -eu
root=$(cd "$(dirname "$0")/.." && pwd)
tmp=$(mktemp -d)
trap 'rm -rf "$tmp"' EXIT
cd "$tmp"
ln -s "$root" scbm
export HOME="$tmp" SCBM_HOME="$root"
# Interpreted declarations survive another consult and removal of the last fact.
echo 'other_fact(ok).' > other.pl
"$root/scbm" -r > interpreted.log 2>&1 <<'PL'
['./scbm/verify/dyn.pl'].
not(dyn1(zzz)),write(empty_before),nl.
['./other.pl'].
other_fact(ok),test_fail_then_assert(no,yes),write(assert_ok),nl.
retractall(dyn1(_)),not(dyn1(zzz)),write(empty_after),nl.
not(dyn1(a,b)),write(shared_name),nl.
missing_dyn(zzz).
halt.
PL
cat interpreted.log
for marker in empty_before assert_ok empty_after shared_name 'Existence error missing_dyn(zzz)'; do
    grep -Fq "$marker" interpreted.log
done

cat > empty.pl <<'PL'
:- dynamic(dyn1/1).
get_dyn1(X) :- dyn1(X).
read_ten(a,b,c,d,e,F,g,h,i,j) :- dyn1(F).
PL
"$root/scbm" -r <<'PL'
use_module(compiler).
compile_file('./empty.pl').
halt.
PL
test -s empty.o
"$root/scbm" -r > result.log <<'PL'
reconsult('./empty.o').
findall(X,get_dyn1(X),[]),write(initial_empty),nl.
assertz(dyn1(a)),assertz(dyn1(b)),findall(X,get_dyn1(X),[a,b]),write(both_found),nl.
read_ten(a,b,c,d,e,b,g,h,i,j),write(sixth_found),nl.
retract(dyn1(a)),findall(X,get_dyn1(X),[b]),write(one_left),nl.
retractall(dyn1(_)),findall(X,get_dyn1(X),[]),write(empty_again),nl.
halt.
PL
cat result.log
for marker in initial_empty both_found sixth_found one_left empty_again; do
    grep -q "$marker" result.log
done

# An undeclared goal must still be rejected.
echo 'check(X) :- missing(X).' > missing.pl
"$root/scbm" -r > missing.log 2>&1 <<'PL'
use_module(compiler).
compile_file('./missing.pl').
halt.
PL
grep -q 'undefined predicate missing(' missing.log
test ! -e missing.o
