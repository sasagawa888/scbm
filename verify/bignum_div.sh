#!/bin/sh
# Check long-to-big conversion and quotient digit correction.
set -eu
root=$(cd "$(dirname "$0")/.." && pwd)
tmp=$(mktemp -d)
trap 'rm -rf "$tmp"' EXIT
cd "$tmp"
export HOME="$tmp" SCBM_HOME="$tmp"
timeout 15 "$root/scbm" -r >actual.log <<'PL'
X is 100000000000000000000 // 3000000000000000000,write([X]),nl,fail.
X is 100000000000000000000 mod 3000000000000000000,write([X]),nl,fail.
X is 10000000000000000000000000002 // 10000000000000000002,write([X]),nl,fail.
X is 100000000000000000000 // 1000000000000000000,write([X]),nl,fail.
X is 100000000000000000000 // 999999999999999999,write([X]),nl,fail.
X is 100000000000000000000 // 9223372036854775807,write([X]),nl,fail.
X is 1000000000000000001000000000000000000 // 1000000000000000000,write([X]),nl,fail.
X is 1000000000000000000000000000000000000 // 1000000000000000000,write([X]),nl,fail.
X is 206165176577494753234410931548093775802479577176723638849357 // (-261096820621723377),write([X]),nl,fail.
halt.
PL
sed -n 's/^?- //; /^\[/p' actual.log >actual
diff -u - actual <<'EXPECTED'
[33]
[1000000000000000000]
[999999999]
[100]
[100]
[10]
[1000000000000000001]
[1000000000000000000]
[-789611976455992565181555034015828924851741]
EXPECTED
echo 'Bignum division regression test passed'
