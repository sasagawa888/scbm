#!/bin/sh
# Run after make scbm. Each negative case starts with a clean predicate table.
set -eu
root=$(cd "$(dirname "$0")/.." && pwd)
tmp=$(mktemp -d)
trap 'rm -rf "$tmp"' EXIT
cd "$tmp"
mkdir library
cp "$root/library/compiler.pl" "$root/library/list.pl" library/
ln -s "$root" scbm
export HOME="$tmp" SCBM_HOME="$tmp"

expect_conflict() {
    printf '%s\n' "$2" "$3" > "$1.pl"
    printf "use_module(compiler).\ncompile_file('./%s.pl',c).\nhalt.\n" "$1" |
        "$root/scbm" -r > result.log
    grep -q "Duplicate predicate.*$4" result.log || { cat result.log; exit 1; }
    test ! -e "$1.c"
}
import=':- use_module(list).'
expect_conflict after "$import" 'reverse(a,b).' reverse/2
expect_conflict before 'reverse(X,X) :- true.' "$import" reverse/2
expect_conflict grammar "$import" 'reverse --> [x].' reverse/2

cat > allowed.pl <<'PL'
:- use_module(list).
reverse(one).
reverse(two).
PL
echo 'reverse(a,b).' > local.pl
cat > library/sample.pl <<'PL'
:- module(sample,[ready/0]).
ready.
PL
"$root/scbm" -r > compile.log <<'PL'
use_module(compiler).
compile_file('./allowed.pl').
compile_file('./local.pl',c).
compile_file('./library/sample.pl').
halt.
PL
test -s allowed.o && test -s local.c && test -s library/sample.o || { cat compile.log; exit 1; }
"$root/scbm" -r > result.log <<'PL'
reconsult('./allowed.o').
reverse(one),reverse(two),reverse([a,b],[b,a]),write(test_passed),nl.
halt.
PL
grep -q test_passed result.log || { cat result.log; exit 1; }
expect_conflict object ':- use_module(sample).' 'ready.' ready/0
echo 'Import conflict regression tests passed'
