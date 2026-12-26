#!/bin/sh
# Exhaust both generators to catch retries beyond the end of the range.
set -eu
root=$(cd "$(dirname "$0")/.." && pwd)
tmp=$(mktemp -d)
trap 'rm -rf "$tmp"' EXIT
cd "$tmp"
ln -s "$root" scbm
mkdir library
cp "$root/library/compiler.pl" "$root/library/list.pl" library/
export HOME="$tmp" SCBM_HOME="$tmp"

"$root/scbm" -r > compile.log <<'PL'
use_module(compiler).
compile_file('./library/list.pl').
halt.
PL
test -s library/list.o || { cat compile.log; exit 1; }
for ext in pl o; do
    "$root/scbm" -r > result.log <<PL
['./library/list.$ext'].
findall(L,iota(1,5,L),R),write(range(R)),nl,fail.
findall(L,iota(2,2,L),R),write(single(R)),nl,fail.
findall(L,iota(-2,1,L),R),write(cross(R)),nl,fail.
findall(L,iota(3,1,L),R),write(descending(R)),nl,fail.
findall(E,iota(1,E,[1,2,3]),R),write(endpoint(R)),nl,fail.
findall(ok,iota(1,2,[1,2,3]),R),write(too_long(R)),nl,fail.
findall(L,make_list(3,x,L),R),write(copies(R)),nl,fail.
findall(L,make_list(0,x,L),R),write(zero(R)),nl,fail.
findall(L,make_list(-1,x,L),R),write(negative(R)),nl,fail.
findall(ok,make_list(2,x,[x,y]),R),write(mismatch(R)),nl,fail.
halt.
PL
    sed -n 's/^?- //p' result.log | grep '^[a-z]' > actual
    diff -u - actual <<'EXPECTED'
range([[1,2,3,4,5]])
single([[2]])
cross([[-2,-1,0,1]])
descending([])
endpoint([3])
too_long([])
copies([[x,x,x]])
zero([[]])
negative([])
mismatch([])
EXPECTED
done
