#!/usr/bin/env bash
# jobs_demo.sh — Sv4: msh'in is kontrolunu batch modda (tty yok) ucdan-uca sur.
# Arka plan bir isi Running olarak listeler, sonra Done olarak toplanmis gosterir.
# Kullanim: ./jobs_demo.sh /path/to/msh   (varsayilan ../../code/M19.3/msh)
set -u

MSH="${1:-../../code/M19.3/msh}"

echo "=== msh job-control demo (batch mode) ==="

# Tek oturum: bir bg is baslat, onu listele (Running), bg isin bitmesine yetecek
# kadar bir on-plan sleep ile shell'i canli tut, sonra tekrar listele (Done).
out="$(
  "$MSH" 2>&1 <<'EOF'
sleep 0.2 &
jobs
sleep 0.5
jobs
EOF
)"

echo "--- session output ---"
echo "$out"
echo "----------------------"

if echo "$out" | grep -q "Running"; then
    echo "background job shown Running: OK"
else
    echo "background job shown Running: FAIL"; exit 1
fi

if echo "$out" | grep -q "Done"; then
    echo "background job reaped Done: OK"
else
    echo "background job reaped Done: FAIL"; exit 1
fi

echo "=== demo OK ==="
