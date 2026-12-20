#!/bin/sh
# Run after make scbm.
set -eu
root=$(cd "$(dirname "$0")/.." && pwd)
tmp=$(mktemp -d)
trap 'rm -rf "$tmp"' EXIT
cd "$tmp"
mkdir library
cp "$root/library/compiler.pl" "$root/library/stdlib.pl" library/
cp "$root/example/zebra.pl" .
ln -s "$root" scbm
export HOME="$tmp" SCBM_HOME="$tmp"

"$root/scbm" -r <<'PL'
use_module(compiler).
compile_file('./zebra.pl').
halt.
PL
test -s zebra.o

check_goal() {
    echo "Checking $file $1"
    printf "reconsult('./%s').\n%s,write(test_passed),nl.\n\nhalt.\n" "$file" "$1" |
        "$root/scbm" -r > result.log
    grep -q test_passed result.log || { cat result.log; exit 1; }
}

for file in zebra.pl zebra.o; do
    check_goal 'findall(H,length(H,0),L),L==[[]],var(H),H=abc'
    check_goal 'N=2,findall(H,length(H,N),L),N==2,var(H),L=[[A,B]],var(A),var(B),A=a,B=b'
    check_goal 'findall(H,(length(H,1),fail),L),L==[],var(H)'
    check_goal 'findall(H,houses(H),L),var(H),L=[A,B],length(A,5),length(B,5)'
    check_goal 'findall(X,zebra_owner(X),L),var(X),L==[japanese,japanese]'
    check_goal 'findall(X,water_drinker(X),L),var(X),L==[norwegian,norwegian]'
done
