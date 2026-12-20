#!/bin/sh
# Run after make scbm.
set -eu
cd "$(dirname "$0")/.."
export SCBM_HOME="$PWD" LC_ALL=C
tmp=$(mktemp -d)
trap 'rm -rf "$tmp"' EXIT

sort > "$tmp/expected" <<'PL'
mode(dummy,0,[]).
mode(partition,4,['+','+','-','-']).
mode(partition,4,['-','+','+','+']).
mode(foo,2,['-','+']).
mode(fact,2,['+','-']).
mode(bar,1,['+']).
mode(qsort,3,['+','-','+']).
PL

# Repeat in one session to check that infer/1 clears previous results.
./scbm -r > "$tmp/log" <<'PL'
use_module(mode).
infer('./tests/scbm_mode_sample.pl').
listing(mode).
infer('./tests/scbm_mode_sample.pl').
listing(mode).
halt.
PL

for pass in 1 2; do
    awk -v pass="$pass" '/inference1/ {run++}
        run == pass && /mode\(/ {sub(/^.*mode\(/, "mode("); print}' "$tmp/log" |
        sort > "$tmp/actual"
    diff -u "$tmp/expected" "$tmp/actual" || { cat "$tmp/log"; exit 1; }
done
echo "Mode inference passed"
