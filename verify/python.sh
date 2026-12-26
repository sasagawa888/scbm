#!/bin/sh
set -eu
cd "$(dirname "$0")/.."
make library/python.o
export SCBM_HOME="$PWD"
tmp=$(mktemp -d)
trap 'rm -rf "$tmp"' EXIT
cd "$tmp"
echo 'print(3, end="")' > sum.py
: > empty.py
printf 'print(3)\nraise SystemExit(1)\n' > error.py
"$SCBM_HOME/scbm" -r > result.log 2> error.log <<'PL'
use_module(stdlib).
use_module(python).
send_python('sum.py',"3"),not(send_python('sum.py',"4")),not((send_python('sum.py',X),X="4")),write(output_checked),nl.
send_python('sum.py',X),X="3",send_python('empty.py',Y),Y="",not(send_python('error.py',_)),not(send_python('missing.py',_)),write(python_passed),nl.
halt.
PL
grep -q output_checked result.log || { cat result.log error.log; exit 1; }
grep -q python_passed result.log || { cat result.log error.log; exit 1; }
echo 'Python regression test passed'
