#!/bin/sh
# Exercise math without importing stdlib.
set -eu
cd "$(dirname "$0")/.."
export SCBM_HOME="$PWD"
result=$(./scbm -r <<'PL'
use_module(math).
injection([a:1,b:2,c:3],[1,2,3],_),write(injection_ok),nl.
findall(ok,injection([a:1,a:2,c:3],[1,2,3],_),[]),write(duplicate_rejected),nl.
topology([[],[a]],[a]),write(topology_ok),nl.
findall(ok,topology([[],[a],[b],[a,b,c]],[a,b,c]),[]),write(missing_union_rejected),nl.
powerset([a,b],[[],[b],[a],[a,b]]),!,write(powerset_ok),nl.
findall(P,permutation([a,b],P),[[a,b],[b,a]]),write(permutation_ok),nl.
union([a,b],[b,c],[a,b,c]),intersection([a,b],[b,c],[b]),difference([a,b],[b,c],[a]),write(sets_ok),nl.
halt.
PL
)
for marker in injection_ok duplicate_rejected topology_ok missing_union_rejected powerset_ok permutation_ok sets_ok; do
    printf '%s\n' "$result" | grep -q "$marker" || {
        printf '%s\n' "$result"
        exit 1
    }
done
echo 'Standalone math regression test passed'
