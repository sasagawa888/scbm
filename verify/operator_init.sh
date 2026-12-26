#!/bin/sh
# glibc poisons fresh malloc storage with the complement of MALLOC_PERTURB_.
set -eu
cd "$(dirname "$0")/.."
tmp=$(mktemp -d)
trap 'rm -rf "$tmp"' EXIT
for fill in 1 85 254; do
    MALLOC_PERTURB_=$fill ./scbm -r > "$tmp/result" <<'PL'
true,true,write(conjunction_ok),nl,fail.
X is 2+3*4,write(value(X)),nl,fail.
op(500,xfy,zzfresh).
current_op(500,xfy,zzfresh),write(operator_ok),nl,fail.
halt.
PL
    sed -n 's/^?- //p' "$tmp/result" | grep '^[a-z]' > "$tmp/actual" || :
    diff -u - "$tmp/actual" <<'EXPECTED'
conjunction_ok
value(14)
operator_ok
EXPECTED
done
