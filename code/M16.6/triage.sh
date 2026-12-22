#!/usr/bin/env bash
# triage.sh — M16.6 Bolum 11 MINI-PROJE: savunma amacli statik binary triyaj raporu.
#
# ETIK CERCEVE (Bolum 12): YALNIZCA savunma/analiz. Bu script hedef binary'yi ASLA
# CALISTIRMAZ; yalnizca statik araclarla (file/readelf/nm/strings/objdump) inceleyip
# bir analistin ilk 60 saniyede bakacagi ozeti cikarir. Supheli/zararli ornek bile
# guvenle triyaj edilir cunku hicbir kod yurutulmez.
#
# Kullanim: ./triage.sh <binary>
set -u

if [ $# -lt 1 ]; then
    echo "kullanim: $0 <binary>" >&2
    exit 2
fi
BIN="$1"
if [ ! -f "$BIN" ]; then
    echo "hata: dosya yok: $BIN" >&2
    exit 1
fi

echo "======================================================"
echo " STATIK TRIYAJ RAPORU: $BIN"
echo " (hicbir kod calistirilmadi)"
echo "======================================================"

FILE_OUT="$(file -- "$BIN")"

echo "--- 1) Dosya turu (file) ---"
FILE_DESC="${FILE_OUT#"$BIN":}"
FILE_DESC="${FILE_DESC#"${FILE_DESC%%[![:space:]]*}"}"
printf '  %s\n' "$FILE_DESC"

echo "--- 2) ELF basligi (readelf -h) ---"
readelf -h -- "$BIN" 2>/dev/null | grep -E "Class|Data|Type|Machine|Entry" | sed 's/^/  /'

echo "--- 3) Kutuphane bagimliliklari (NEEDED) ---"
readelf -d -- "$BIN" 2>/dev/null | grep NEEDED | sed 's/^/  /' || echo "  (dinamik bolum yok / statik binary)"

echo "--- 4) Import edilen semboller (nm -D) — davranis ipucu ---"
nm -D -- "$BIN" 2>/dev/null | awk '$1=="U"{print "  "$2}' | head -15
echo "  (network/exec/crypto sembolleri burada dikkat cekicidir: socket, execve, system, open)"

echo "--- 5) Supheli acik-metin string'ler ---"
SUS=$(strings -- "$BIN" 2>/dev/null | grep -Ei "http|/bin/|passwd|key|socket|exec|\.onion|[0-9]{1,3}(\.[0-9]{1,3}){3}" | head -10)
if [ -n "$SUS" ]; then
    echo "$SUS" | sed 's/^/  /'
else
    echo "  (belirgin supheli string yok — obfuscation/packing olabilir; dinamik analiz gerekir)"
fi

echo "--- 6) Strip durumu ---"
if printf '%s\n' "$FILE_DESC" | grep -q "not stripped"; then
    echo "  not stripped (sembol adlari var -> analiz kolay)"
else
    echo "  stripped (sembol adlari silinmis -> analiz zorlastirilmis, T1027 esiginde)"
fi

echo "======================================================"
echo " Sonraki adim: supheliyse IZOLE ortamda (VM/sandbox) dinamik analiz (gdb/strace)."
echo "======================================================"
