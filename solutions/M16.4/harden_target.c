/* harden_target.c — MINI-PROJE: TEK bir zayif hedefte defense-in-depth.
 *
 * Tek bir kaynak, artan sertlestirme seviyelerinde derlenir (harden_contract.sh'e
 * bak). Guvensiz yol, sabit bir stack tamponuna klasik sinirsiz bir strcpy'dir
 * (CWE-120) - M16.1/M16.3 ile ayni bicim. Ayni asiri-uzun girdi her build'de
 * FARKLI bir sonuc uretir; her katmanin isini gosterir:
 *
 *   VULN     : mitigation yok           -> bozulma erisilebilir
 *   +CANARY  : -fstack-protector-strong -> "stack smashing detected" (abort 134)
 *   +FORTIFY : -O2 -D_FORTIFY_SOURCE=3  -> "buffer overflow detected" (abort 134
 *              KOPYADA - __strcpy_chk donusten once, canary'den daha erken tetiklenir)
 *   +RELRO/PIE/CET : full RELRO, PIE, -fcf-protection=full (GOT salt-okunur, ASLR, endbr64)
 *   SAFE(-DSAFE)   : sinirli kopya + uzunluk kontrolu -> asil COZUM (exit 0)
 *
 * DURUST NOT: FORTIFY altinda __strcpy_chk abort'u canary'yi on-alir;
 * bu yuzden yalnizca-canary sonucu AYRI bir build'de gosterilir (fortify yok).
 * ETIK Bolum 12: benign, yerel, crash-safe. Silahlastirma yok. */

#define _GNU_SOURCE
#include <stdio.h>
#include <string.h>

__attribute__((noinline))
static void handle(const char *input)
{
    char buf[32];
#ifdef SAFE
    /* COZUM: asiri-uzunlugu reddet, sinirli kopya. */
    if (strlen(input) >= sizeof buf) {
        fprintf(stderr, "rejected: input too long (%zu >= %zu)\n",
                strlen(input), sizeof buf);
        return;
    }
    snprintf(buf, sizeof buf, "%s", input);
#else
    strcpy(buf, input);            /* NAIF: sinirsiz kopya (CWE-120) */
#endif
    printf("stored: %s\n", buf);
}

int main(int argc, char **argv)
{
    handle(argc > 1 ? argv[1] : "short");
    return 0;
}
