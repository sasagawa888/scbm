#!/bin/sh
set -eu
root=$(cd "$(dirname "$0")/.." && pwd)
tmp=$(mktemp -d)
trap 'rm -rf "$tmp"' EXIT
cd "$tmp"
mkdir library
cp "$root/library/compiler.pl" library/
cp "$root/example/paip.pl" .
ln -s "$root" scbm
export HOME="$tmp" SCBM_HOME="$tmp"

"$root/scbm" -r <<'PL'
use_module(compiler).
compile_file('./paip.pl').
halt.
PL
test -s paip.o

check_goal() {
    echo "Checking $file $1"
    printf "reconsult('./%s').\n%s,write(test_passed),nl.\n\nhalt.\n" "$file" "$1" |
        "$root/scbm" -r > result.log
    grep -q test_passed result.log || { cat result.log; exit 1; }
}

for file in paip.pl paip.o; do
    check_goal 'findall(X,likes(sandy,X),L),L==[lee,kim,robin,sandy,cats,sandy],likes(robin,robin),var(X)'
    check_goal '(likes(sandy,X),fail;true),likes(robin,robin),var(X)'
    check_goal '(likes(kim,X),fail;true),likes(robin,robin),var(X)'
    check_goal 'X=Y,(likes(sandy,X),fail;true),X==Y,var(X)'
done
