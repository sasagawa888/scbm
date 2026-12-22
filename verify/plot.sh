#!/bin/sh
# Exercise the real Plot module without requiring a display or gnuplot.
set -eu
cd "$(dirname "$0")/.."
root=$PWD
tmp=$(mktemp -d)
trap 'rm -rf "$tmp"' EXIT
mkdir "$tmp/library"
cp makefile jump.h "$tmp/"
cp library/plot.pl library/compiler.pl "$tmp/library/"
ln -s "$root/scbm" "$tmp/scbm"
cd "$tmp"
mkdir home
ln -s "$root" home/scbm
export HOME="$tmp/home" SCBM_HOME="$tmp" PATH="$tmp:$PATH"
cat > gnuplot <<'SH'
#!/bin/sh
test "$1" = -persist && cat > commands
SH
chmod +x gnuplot
make -o scbm library/plot.o
./scbm -r <<'PL'
['./library/plot.o'].
open_plot,send_plot('set terminal svg'),send_plot('plot sin(x)'),close_plot.
halt.
PL
printf 'set terminal svg\nplot sin(x)\n' | cmp - commands

# A compiler error must propagate to make even with a previous object present.
echo 'cdeclare($#error expected_build_failure$).' >> library/plot.pl
if make -o scbm -W library/plot.pl library/plot.o > failure.log 2>&1; then
    echo 'make accepted a failed compilation'
    exit 1
fi
grep -q expected_build_failure failure.log
echo 'Plot regression passed'
