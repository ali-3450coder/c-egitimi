#!/usr/bin/env bash
# test_server.sh — GERCEK calisan ehttp'ye karsi GERCEK curl ile ucdan-uca testler.
# Sunucuyu gecici bir portta baslatir, surer, dogrular, SIGTERM ile temizce
# kapatir. Herhangi bir basarisiz kontrolde (exit 1) basarisiz olur. M19.4 Bolum 6.
set -u

SRV_BIN="${1:-./ehttp}"
TMP="$(mktemp -d)"
OUT="$TMP/srv.out"
pass=0; fail=0

check() {  # name expected actual
    if [ "$2" = "$3" ]; then
        pass=$((pass + 1)); printf 'ok   %s\n' "$1"
    else
        fail=$((fail + 1)); printf 'FAIL %s: expected [%s] got [%s]\n' "$1" "$2" "$3"
    fi
}

# Sunucuyu baslat; portunu yazar, sonra SIGTERM'e kadar hizmet verir.
"$SRV_BIN" > "$OUT" 2>&1 &
SRV=$!
cleanup() { kill "$SRV" 2>/dev/null; wait "$SRV" 2>/dev/null; rm -rf "$TMP"; }
trap cleanup EXIT

# "listening on" satirini bekle ve portu cikar.
PORT=""
for _ in $(seq 1 50); do
    PORT="$(sed -n 's/.*127\.0\.0\.1:\([0-9]\{1,\}\).*/\1/p' "$OUT" 2>/dev/null | head -1)"
    [ -n "$PORT" ] && break
    sleep 0.1
done
if [ -z "$PORT" ]; then
    echo "FAIL: server did not report a port"; cat "$OUT"; exit 1
fi
echo "server on port $PORT"
BASE="http://127.0.0.1:$PORT"

# 1) GET /hello -> Hello govdeli 200
check "get-200-code" "200" "$(curl -s -o /dev/null -w '%{http_code}' "$BASE/hello")"
check "get-200-body" "yes" "$(curl -s "$BASE/hello" | grep -q 'Hello from ehttp' && echo yes)"

# 2) bilinmeyen yol -> 404
check "notfound-404" "404" "$(curl -s -o /dev/null -w '%{http_code}' "$BASE/nope")"

# 3) GET/HEAD disi -> 405
check "method-405" "405" "$(curl -s -o /dev/null -w '%{http_code}' -X DELETE "$BASE/hello")"

# 4) HEAD -> 200, govde yok
head_body="$(curl -s -I "$BASE/hello" | tr -d '\r' | grep -c 'Hello from ehttp')"
check "head-no-body" "0" "$head_body"

# 5) keep-alive: TEK yeniden-kullanilan baglanti uzerinde iki istek (curl varsayilan yeniden kullanir)
ka="$(curl -s "$BASE/hello" "$BASE/hello" | grep -c 'Hello from ehttp')"
check "keepalive-2reqs" "2" "$ka"

# 6) eszamanlilik: 5 paralel istemci hepsi basarili
codes="$(for i in 1 2 3 4 5; do curl -s -o /dev/null -w '%{http_code}\n' "$BASE/hello" & done; wait)"
ok200="$(echo "$codes" | grep -c '200')"
check "concurrent-5" "5" "$ok200"

# 7) SIGTERM'de temiz kapanis + exit kodu + sanitizer temizligi
kill -TERM "$SRV"
for _ in $(seq 1 30); do grep -q 'shutting down' "$OUT" && break; sleep 0.1; done
wait "$SRV"
srv_rc=$?
check "graceful-shutdown" "yes" "$(grep -q 'shutting down' "$OUT" && echo yes)"
check "server-exit-zero" "0" "$srv_rc"
san_errs="$(grep -cE 'AddressSanitizer|LeakSanitizer|UndefinedBehaviorSanitizer|runtime error:' "$OUT" || true)"
if [ "$san_errs" -ne 0 ]; then
    cat "$OUT"
fi
check "sanitizer-clean" "0" "$san_errs"
trap 'rm -rf "$TMP"' EXIT   # sunucu zaten duruyor

echo
echo "$pass passed, $fail failed"
[ "$fail" -eq 0 ]
