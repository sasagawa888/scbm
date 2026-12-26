#!/bin/sh
# Check exact inference counts independently of CPU time and display rounding.
set -eu
root=$(cd "$(dirname "$0")/.." && pwd)
tmp=$(mktemp -d)
trap 'rm -rf "$tmp"' EXIT
cd "$tmp"
ln -s "$root" scbm
export HOME="$tmp" SCBM_HOME="$root"
cat > count.pl <<'PL'
stepper([]).
stepper([H|T]) :- integer(H), H > 0, X is H+1, X =:= 2, stepper(T).
outer(X) :- stepper(X), stepper([]).
outer(other).
PL
"$root/scbm" -r > build.log <<'PL'
use_module(compiler).
compile_file('./count.pl',c).
halt.
PL
grep -q 'compiling stepper/1 tail' build.log
grep -q 'compiling outer/1 nondet' build.log

# Observe the runtime counter on every return from the measured predicate.
sed -i '/^static int c_.*{$/a\    int scope __attribute__((cleanup(report))) = th;' count.c
sed -i '1a static void report(int *th) { fprintf(stderr, "count %d\\n", Jruntime_proof[*th]); }' count.c
gcc -w -O3 -shared -fPIC -I"$root" -o count.o count.c
"$root/scbm" -r > result.log 2> counts <<'PL'
['./count.o'].
measure(stepper([])).
measure(stepper([1,1])).
measure(stepper([1,0])).
measure(stepper([2])).
measure(outer([1,1])).
halt.
PL
# Entry + five calls per successful step. Failed tests skip later goals.
# The last query reports the nested returns and the outer return.
diff -u - counts <<'OUT'
count 1
count 11
count 8
count 5
count 12
count 13
count 13
OUT
