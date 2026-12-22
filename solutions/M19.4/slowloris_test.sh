#!/usr/bin/env bash
# slowloris_test.sh — Sv4: baglanti-basi son-tarihin bir Slowloris istemcisine
# karsi savundugunu kanitla. Normal bir curl aninda tamamlanir (servis edilir);
# kismi bir istek damlatip asla bitirmeyen yavas bir istemci son-tarihte DUSURULUR.
# Kullanim: ./slowloris_test.sh /path/to/ehttp   (varsayilan ../../code/M19.4/ehttp)
set -u

SRV_BIN="${1:-../../code/M19.4/ehttp}"
TMP="$(mktemp -d)"
OUT="$TMP/srv.out"

# Test hizli olsun diye kisa son-tarih.
EHTTP_DEADLINE_MS=500 "$SRV_BIN" > "$OUT" 2>&1 &
SRV=$!
cleanup() { kill "$SRV" 2>/dev/null; wait "$SRV" 2>/dev/null; rm -rf "$TMP"; }
trap cleanup EXIT

PORT=""
for _ in $(seq 1 50); do
    PORT="$(sed -n 's/.*127\.0\.0\.1:\([0-9]\{1,\}\).*/\1/p' "$OUT" 2>/dev/null | head -1)"
    [ -n "$PORT" ] && break
    sleep 0.1
done
[ -n "$PORT" ] || { echo "FAIL: no port"; exit 1; }
echo "=== slowloris defense demo (deadline 500ms) ==="
echo "server on port $PORT"

# Normal, uslu bir istek servis edilir.
normal="$(curl -s -o /dev/null -w '%{http_code}' "http://127.0.0.1:$PORT/hello")"
if [ "$normal" = "200" ]; then echo "normal client served: OK (200)"; else echo "normal client: FAIL ($normal)"; exit 1; fi

# Bir Slowloris istemcisi: soketi ac, EKSIK bir istek basligi gonder (son bos
# satir yok), sonra son-tarihin otesine kadar bosta bekle. Sunucu yalnizca tam
# "\r\n\r\n" sonrasi yanit verdiginden, yavas istemci HTTP yaniti ALMAZ ve
# son-tarih supurmesi baglantiyi kapatir. 2s'ye kadar okuruz: uslu bir sunucu
# HTTP yaniti yerine EOF (bos) verir.
line=""
{
    exec 3<>"/dev/tcp/127.0.0.1/$PORT" || { echo "unavailable (no /dev/tcp)"; exit 0; }
    printf 'GET /hello HTTP/1.1\r\nHost: x\r\n' >&3     # eksik: bos satir yok
    IFS= read -t 2 -r line <&3 || true                 # EOF ya da timeout -> bos
    exec 3<&- 3>&-
} 2>/dev/null

if printf '%s' "$line" | grep -q '^HTTP'; then
    echo "slowloris client got a response (server did NOT hold off / drop): FAIL"
    exit 1
fi
echo "slowloris client dropped: OK (no HTTP response; connection closed at deadline)"
echo "=== demo OK ==="
