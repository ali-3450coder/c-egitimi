#!/usr/bin/env bash
# harden_contract.sh — MINI-PROJE surucusu: harden_target.c'yi artan sertlestirme
# seviyelerinde derle ve AYNI asiri-uzun girdiyi her birine karsi calistirip
# sonucu + checksec durusunu yazdir. Defense-in-depth'i gosterir: bir bug, cok
# sayida bagimsiz katman, her biri farkli bir basarisizlik moduyla.
#
# ETIK Bolum 12: benign, yerel, crash-safe. /tmp'e derlenir; hicbir sey silahlastirilmaz.
set -u

SRC="$(dirname "$0")/harden_target.c"
CHK="$(dirname "$0")/../../code/exploit-lab/M16.4/checksec.sh"
OUT="$(mktemp -d)"
PAYLOAD="$(printf 'A%.0s' {1..80})"   # 80 'A' >> 32-baytlik tampon

echo "payload: 80 bytes into a 32-byte buffer"
echo

run() {
    local name="$1" bin="$2"
    echo "----- $name -----"
    if [ -n "${CHK:-}" ] && [ -f "$CHK" ]; then bash "$CHK" "$bin" | sed 's/^/  /'; fi
    # bu betigi abort etmeden sinyal/cikisi calistir ve yakala
    "$bin" "$PAYLOAD" >/dev/null 2>"$OUT/err" ; rc=$?
    if [ $rc -ge 128 ]; then
        echo "  OUTCOME : killed (signal $((rc-128))) — $(head -1 "$OUT/err")"
    else
        echo "  OUTCOME : exit $rc"
    fi
    echo
}

# VULN — her sey kapali
gcc -O0 -fno-stack-protector -no-pie -z norelro -z execstack \
    -U_FORTIFY_SOURCE -fcf-protection=none -w "$SRC" -o "$OUT/vuln"
# +CANARY yalnizca (fortify yok, boylece tetiklenen canary olur)
gcc -O0 -fstack-protector-strong -no-pie -U_FORTIFY_SOURCE \
    -fcf-protection=none -w "$SRC" -o "$OUT/canary"
# +FORTIFY (-O2 gerektirir) — __strcpy_chk kopyada, canary'den once tetiklenir
gcc -O2 -fstack-protector-strong -D_FORTIFY_SOURCE=3 \
    -fcf-protection=none -w "$SRC" -o "$OUT/fortify"
# +RELRO/PIE/CET — tam modern durus
gcc -O2 -fstack-protector-strong -D_FORTIFY_SOURCE=3 -fPIE -pie \
    -Wl,-z,relro,-z,now -fcf-protection=full -w "$SRC" -o "$OUT/hardened"
# SAFE — asil cozum
gcc -O2 -fstack-protector-strong -D_FORTIFY_SOURCE=3 -fPIE -pie \
    -Wl,-z,relro,-z,now -fcf-protection=full -DSAFE "$SRC" -o "$OUT/safe"

run "VULN (all off)"           "$OUT/vuln"
run "+CANARY (no fortify)"     "$OUT/canary"
run "+FORTIFY (=3)"            "$OUT/fortify"
run "+RELRO/PIE/CET"           "$OUT/hardened"
run "SAFE (-DSAFE, the fix)"   "$OUT/safe"

rm -rf "$OUT"
