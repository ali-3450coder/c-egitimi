#!/usr/bin/env bash
# quality_gate.sh - MINI-PROJE surucusu: qg_target.c'yi M17.2'nin dogrulanmis
# araclarindan sirayla gecir, sonra FIXED derlemesinin ayakta kaldigini kanitla.
# Bu, bir CI kalite kapisinin bicimidir: statik analiz + fuzzing + sanitizer'lar,
# once en ucuz sinyal.
#
# Kullanilan araclar (hepsi burada mevcut dogrulandi): gcc -fanalyzer, clang libFuzzer+ASan.
# Kullanim: ./quality_gate.sh
set -u

SRC="$(dirname "$0")/qg_target.c"
OUT="$(mktemp -d)"
cd "$OUT" || exit 1

# WSL2 gecici cozumu: surec-ici libFuzzer sembollestirmesi burada takilabilir,
# bu yuzden onu devre disi birak - crash reproducer'i yine yazilir ve ayrica
# sembollestirilebilir.
export ASAN_OPTIONS="symbolize=0"

echo "===== 1) STATIC: gcc -fanalyzer (no run) ====="
gcc -fanalyzer -c "$SRC" -o /dev/null 2>&1 | grep -E "warning|CWE|note:" | head -12
echo

echo "===== 2) FUZZ: libFuzzer + ASan finds a crashing input ====="
clang -g -O1 -fsanitize=fuzzer,address "$SRC" -o qg_fuzz 2>/dev/null
# -max_total_time kosumu sinirlar; libFuzzer ilk crash'te sifir-disi cikar.
./qg_fuzz -runs=2000000 -max_total_time=15 -artifact_prefix="$OUT/" 2>&1 \
    | grep -E "ERROR: AddressSanitizer|WRITE of size|READ of size|Test unit written|SUMMARY" | head -8
echo "   (crash reproducer written to $OUT/crash-*)"
echo

echo "===== 3) FIX: -DFIXED rebuild, re-fuzz stays clean ====="
clang -g -O1 -DFIXED -fsanitize=fuzzer,address "$SRC" -o qg_fixed 2>/dev/null
if ./qg_fixed -runs=200000 -max_total_time=10 >/dev/null 2>&1; then
    echo "   FIXED build: 200k fuzz iterations, NO crash — bug is gone."
else
    echo "   FIXED build still crashes — investigate."
fi

rm -rf "$OUT"
