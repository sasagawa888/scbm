#!/bin/sh
set -eu
cd "$(dirname "$0")/.."
export SCBM_HOME="$PWD"
result=$(timeout 15 ./scbm -r <<'PL'
use_module(cube).
findall(N,order(f,N),[4]),findall(x,order(f,8),[]),order([f,u,r],30),order([f,r,fi,ri],6),order([g,f,r,fi,ri,gi],6),init_cube(C),apply([f,fi,u,ui,r,ri,g,gi,h,hi],C,C),apply(f^4,C,C),nl,try([f,u,r]),write(passed),nl,halt.
halt.
PL
)
expected='position5->1 orient[1,4,2,5,3,6]
position1->2 orient[1,4,2,5,3,6]
position4->3 orient[1,4,2,5,3,6]
position3->4 orient[5,1,3,4,6,2]
position6->5 orient[1,4,2,5,3,6]
position7->6 orient[3,2,6,1,5,4]
position2->7 orient[3,1,2,5,6,4]
passed'
actual=$(printf '%s\n' "$result" | sed -n '/^position/p; /^passed$/p')
test "$actual" = "$expected" || {
    printf '%s\n' "$result"
    exit 1
}
echo 'Cube regression test passed'
