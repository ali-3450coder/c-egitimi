#!/usr/bin/env bash
# pipeline.sh — M01 Bolum 11 solution: walk the 4 compilation stages for the
# mul.c/main_mul.c project and report what each stage produced.
set -euo pipefail
cd "$(dirname "$0")"

CC=${CC:-gcc}
STD="-std=c17"
STRICT="-Wall -Wextra -Werror -Wpedantic -Wshadow -Wconversion"
TMP=$(mktemp -d)

echo "== (1) PREPROCESS =="
$CC $STD -E main_mul.c -o "$TMP/main_mul.i"
echo ".i lines: $(wc -l < "$TMP/main_mul.i")  (preprocessor expansion)"

echo "== (2) COMPILE =="
$CC $STD $STRICT -S -masm=intel mul.c -o "$TMP/mul.s"
echo "mul() assembly:"; grep -A4 '^mul:' "$TMP/mul.s" || true

echo "== (3) ASSEMBLE (symbols) =="
$CC $STD $STRICT -c mul.c       -o "$TMP/mul.o"
$CC $STD $STRICT -c main_mul.c  -o "$TMP/main_mul.o"
echo "main_mul.o:"; nm "$TMP/main_mul.o" | grep -E ' U mul| T main'
echo "mul.o:";      nm "$TMP/mul.o"      | grep ' T mul'

echo "== (4) LINK + RUN + SIZE =="
$CC $STD "$TMP/mul.o" "$TMP/main_mul.o" -o "$TMP/app"
"$TMP/app"
size "$TMP/app"

rm -rf "$TMP"
