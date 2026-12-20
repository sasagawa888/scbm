#!/bin/sh
# Run after make scbm.
set -eu
root=$(cd "$(dirname "$0")/.." && pwd)
tmp=$(mktemp -d)
trap 'rm -rf "$tmp"' EXIT
cd "$tmp"
mkdir library
cp "$root/library/stdlib.pl" library/
export SCBM_HOME="$tmp" HOME="$tmp"
ln -s "$root" scbm
cat > probe.pl <<'PL'
:- initialization(write(before_import)).
:- use_module(stdlib).
:- initialization(write(after_import)).
PL
"$root/scbm" -r > result.log <<'PL'
consult('./probe.pl').
assert(arrive(-1,-1,-1)),not(arrive(0,0,left)),assertz(arrive(0,0,left)),not(not(arrive(0,0,left))),write(test_passed),nl.
halt.
PL
grep -q before_importafter_import result.log && grep -q test_passed result.log || {
    cat result.log
    exit 1
}
echo 'Consult module regression test passed'
