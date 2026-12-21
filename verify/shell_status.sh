#!/bin/sh
# A failed compiler must run only once and leave the generated C for inspection.
set -eu
root=$(cd "$(dirname "$0")/.." && pwd)
tmp=$(mktemp -d)
trap 'rm -rf "$tmp"' EXIT
cd "$tmp"
mkdir library bin
cp "$root/library/compiler.pl" library/
export HOME="$tmp" SCBM_HOME="$tmp" PATH="$tmp/bin:$PATH"
cat >bin/gcc <<'SH'
#!/bin/sh
echo called >>gcc.log
exit 42
SH
chmod +x bin/gcc
echo 'sample(a).' >sample.pl
timeout 15 "$root/scbm" -r >result.log 2>&1 <<'PL'
shell('true').
shell('false').
shell('exit 42').
use_module(compiler).
compile_file('./sample.pl').
halt.
PL
sed -n 's/.*\(yes\|no\)$/\1/p' result.log >answers
diff -u - answers <<'EXPECTED'
yes
no
no
yes
no
EXPECTED
test "$(wc -l <gcc.log)" -eq 1
test -s sample.c
test ! -e sample.o
echo 'Shell exit status regression test passed'
