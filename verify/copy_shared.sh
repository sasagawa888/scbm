#!/bin/sh
set -eu
cd "$(dirname "$0")/.."
export SCBM_HOME="$PWD"
tmp=$(mktemp -d)
trap 'rm -rf "$tmp"' EXIT
status=0
for goal in copy_shared copy_variables copy_nested; do
    echo "Checking $goal"
    if printf "['verify/copy_shared.pl'].\n%s,write(copy_passed),nl.\n\nhalt.\n" "$goal" |
        ./scbm -r > "$tmp/log" && grep -q 'copy_passed' "$tmp/log"; then
        echo "PASS $goal"
    else
        cat "$tmp/log"
        echo "FAIL $goal"
        status=1
    fi
done
exit "$status"
