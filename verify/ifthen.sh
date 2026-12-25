#!/bin/sh
# Run after make scbm.
set -eu
root=$(cd "$(dirname "$0")/.." && pwd)
tmp=$(mktemp -d)
trap 'rm -rf "$tmp"' EXIT
cd "$tmp"
export HOME="$tmp" SCBM_HOME="$root"
ln -s "$root" scbm

# Before import, the predicate must be undefined rather than a builtin.
"$root/scbm" -r > before.log 2>&1 <<'PL'
ifthenelse(true,true,fail).
halt.
PL
grep -q 'Existence error ifthenelse' before.log || { cat before.log; exit 1; }

"$root/scbm" -r > result.log <<'PL'
use_module(stdlib).
ifthen(true,true).
ifthen(fail,true).
ifthen(true,fail).
findall(X,ifthen(member(X,[a,b]),true),[a]).
findall(X,ifthen(true,member(X,[a,b])),[a,b]).
ifthen(member(X,[a,b]),X=b).
ifthenelse(true,true,fail).
ifthenelse(fail,fail,true).
ifthenelse(true,fail,true).
ifthenelse(fail,true,fail).
findall(X,ifthenelse(member(X,[a,b]),true,X=c),[a]).
findall(X,ifthenelse(true,member(X,[a,b]),X=c),[a,b]).
findall(X,ifthenelse(fail,X=c,member(X,[a,b])),[a,b]).
findall(X,ifthenelse((X=a,fail),true,X=b),[b]).
findall(X,(member(X,[a,b]),ifthenelse(true,true,fail)),[a,b]).
halt.
PL
# Include the import result, then check each query in order.
printf '%s\n' yes yes no no yes yes no yes yes no no yes yes yes yes yes > expected
grep -Eo '(yes|no)$' result.log > actual || { cat result.log; exit 1; }
diff -u expected actual || { cat result.log; exit 1; }
echo 'Conditional predicate regression test passed'
