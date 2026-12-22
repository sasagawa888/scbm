#!/bin/sh
# Replacing a goal at either end of the proof sequence must leave NIL intact.
set -eu
root=$(cd "$(dirname "$0")/.." && pwd)
tmp=$(mktemp -d)
trap 'rm -rf "$tmp"' EXIT
cd "$tmp"
ln -s "$root" scbm
export HOME="$tmp" SCBM_HOME="$root"
cat > short.pl <<'PL'
:- use_module(extlib).
choice(a).
choice(b).
pick(X) :- once(choice(X)).
direct :- call(choice(a)).
alone :- once(true).
PL
"$root/scbm" -r > build.log <<'PL'
use_module(compiler).
compile_file('./short.pl').
halt.
PL
test -s short.o || { cat build.log; exit 1; }

# Start each sequence in a fresh process, keeping all its queries together.
check_sequence() {
    echo "Checking $ext $1"
    shift
    printf 'step(%s)\n' "$@" > expected
    if timeout 10 "$root/scbm" -r > result.log; then
        sed -n 's/^.*step(/step(/p' result.log > actual
        diff -u expected actual || status=1
    else
        echo "SCBM exited with status $?"
        cat result.log
        status=1
    fi
}
status=0
for ext in pl o; do
    check_sequence pick ready picked done <<PL
reconsult('./short.$ext').
alone,write(step(ready)),nl.
pick(a),write(step(picked)),nl.
alone,write(step(done)),nl.
halt.
PL
    check_sequence direct ready done <<PL
reconsult('./short.$ext').
direct,write(step(ready)),nl.
alone,write(step(done)),nl.
halt.
PL
    check_sequence solutions a done <<PL
reconsult('./short.$ext').
pick(X),write(step(X)),nl,fail.
pick(c),write(step(unexpected)),nl.
alone,write(step(done)),nl.
halt.
PL
done
exit "$status"
