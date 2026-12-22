#!/usr/bin/env bash
# coverage_gate.sh — build with --coverage, run the tests, parse gcov line
# coverage, and FAIL (exit 1) if it is below a threshold. This is how a CI job
# enforces "new code must be tested" (M17.2 gcov -> a merge gate).
#
# Usage: ./coverage_gate.sh [threshold_percent]   (default 80)
# Verified with gcov (gcc). lcov/gcovr (HTML report) are the richer, uninstalled
# alternatives — this uses raw gcov so it runs anywhere gcc does.
set -u

THRESHOLD="${1:-80}"
SRCDIR="$(dirname "$0")/../../code/M18"
OUT="$(mktemp -d)"

cp "$SRCDIR"/strutil.c "$SRCDIR"/strutil.h "$SRCDIR"/ctest.h "$SRCDIR"/test_strutil.c "$OUT/"
cd "$OUT" || exit 1

# Separate -c compilation so gcov can find strutil.gcno (a single-command
# compile+link names the notes file differently and gcov fails to open it).
gcc -std=c17 -O0 -g --coverage -c strutil.c -o strutil.o
gcc -std=c17 -O0 -g --coverage -c test_strutil.c -o test_strutil.o
gcc --coverage strutil.o test_strutil.o -o test_cov
./test_cov >/dev/null

# gcov prints e.g. "Lines executed:100.00% of 29" for strutil.c
pct=$(gcov strutil.c 2>/dev/null \
    | grep -oE 'Lines executed:[0-9.]+%' \
    | grep -oE '[0-9.]+' | head -1)

echo "strutil.c line coverage: ${pct}%  (threshold ${THRESHOLD}%)"

# integer compare (bash has no float); multiply by 100 and drop the fraction
pct_int=$(printf '%.0f' "$(echo "$pct" | awk '{print $1*100}')")
thr_int=$(( THRESHOLD * 100 ))

rm -rf "$OUT"

if [ "$pct_int" -ge "$thr_int" ]; then
    echo "COVERAGE GATE: PASS"
    exit 0
else
    echo "COVERAGE GATE: FAIL (below ${THRESHOLD}%)"
    exit 1
fi
