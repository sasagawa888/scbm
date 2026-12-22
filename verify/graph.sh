#!/bin/sh
set -eu
cd "$(dirname "$0")/.."
export SCBM_HOME="$PWD"
check() {
    result=$(printf 'use_module(graph).\n%s.\nhalt.\n' "$1" | ./scbm -r | sed 's/\x1b\[[0-9;]*m//g')
    if [ "$(printf '%s\n' "$result" | sed -n '3p')" != "?- $2" ]; then
        printf 'FAIL %s expected %s\n%s\n' "$1" "$2" "$result"
        exit 1
    fi
}
both() {
    check "connected($1)" "$2"
    check "strongly_connected($1)" "$3"
}
both 'graph([1,2,3],[e(1,2)])' no no
both 'graph([3,1,2],[e(1,2)])' no no
both 'graph([1,2,3,4],[e(1,2),e(3,4)])' no no
both 'graph([1,2,3],[e(1,2),e(2,3)])' yes yes
both 'graph([1,2],[ed(1,2)])' yes no
both 'graph([1,2],[ed(2,1)])' yes no
both 'graph([1,2,3],[ed(1,2),ed(2,3),ed(3,1)])' yes yes
both 'graph([1,2],[ew(2,1,5)])' yes yes
both 'graph([1,2],[edw(1,2,5)])' yes no
both 'graph([1],[])' yes yes
both 'graph([],[])' yes yes
