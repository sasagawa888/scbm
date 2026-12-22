#!/bin/sh
# Run every suite, even after failures. Run make scbm first.
set -eu
cd "$(dirname "$0")/.."
test -x ./scbm || { echo 'Run make scbm first' >&2; exit 1; }
passed=0
failed=0
failures=''
for suite in verify/*.sh; do
    case "$suite" in verify/regression.sh) continue;; esac
    echo "=== $suite ==="
    if timeout "${SCBM_TEST_TIMEOUT:-300}" sh "$suite"; then
        passed=$((passed+1))
    else
        echo "FAIL $suite (exit $?)"
        failed=$((failed+1))
        failures="$failures $suite"
    fi
done
echo "Suites: $passed passed, $failed failed"
if [ "$failed" -ne 0 ]; then
    echo "Failed:$failures"
    exit 1
fi
