#!/usr/bin/env bash
# msh_demo.sh — Sv4: msh'i batch modda tek bir oturumda her M19.3a ozelligi
# boyunca suren ucdan-uca bir yuruyus ve gozlenebilir sonucu kontrol eder.
# Kullanim: ./msh_demo.sh /path/to/msh    (varsayilan ../../code/M19.3/msh)
set -u

MSH="${1:-../../code/M19.3/msh}"
TMP="$(mktemp -d)"
trap 'rm -rf "$TMP"' EXIT

echo "=== msh end-to-end demo (batch mode) ==="

# Sunlari calistiran tek bir msh oturumu: pipeline, yonlendirme, append, builtin
# cd/pwd. Tasarim geregi tirnaksiz (M19.3a'da quoting yok): seq 3-asamali bir
# pipe'i besler ve 'tr a-z A-Z' duz (tirnaksiz) aralik sozcukleri kullanir.
out="$(
  "$MSH" <<EOF
seq 4 | cat | wc -l
echo first > $TMP/log
echo second >> $TMP/log
cat < $TMP/log | tr a-z A-Z
cd $TMP
pwd
EOF
)"

echo "--- session output ---"
echo "$out"
echo "----------------------"

# Anahtar satiri dogrula: 4 sozcuk -> "4" (baska cikti ile cevrili).
if echo "$out" | grep -qx ' *4' || echo "$out" | grep -qw 4; then
    echo "word-count pipeline: OK (4 words)"
else
    echo "word-count pipeline: FAIL"; exit 1
fi

# Append'in iki satir urettigini, pipe uzerinden buyuk-harflendigini dogrula.
if echo "$out" | grep -q "FIRST" && echo "$out" | grep -q "SECOND"; then
    echo "append + redirect + pipe: OK"
else
    echo "append + redirect + pipe: FAIL"; exit 1
fi

# cd/pwd'nin temp dizinine dustugunu dogrula.
if echo "$out" | grep -qF "$TMP"; then
    echo "cd + pwd builtin: OK"
else
    echo "cd + pwd builtin: FAIL"; exit 1
fi

echo "=== demo OK ==="
