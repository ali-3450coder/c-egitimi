/* patch_safe.c — M16.1 Bolum 11 MINI-PROJE: overflow_anatomy.c icin YAMA.
 *
 * ETIK CERCEVE (Bolum 12): savunmaci odul - "bug'i bul, yamayi yaz".
 *
 * Ayni kimlik-dogrulama rutini, her katmanda bellek-guvenli yapilmis (defense in
 * depth - tek bir mitigation'a guvenilmez):
 *   1. SINIRLI girdi: acik boyutlu fgets/snprintf; ASLA strcpy/gets. Bug kaynakta
 *      kaldirilir, yalnizca tespit edilmez.
 *   2. Kesip sessizce kirpmak yerine asiri-uzun girdiyi reddet.
 *   3. Derleme-zamani/runtime sertlestirme (build satirina bak): stack-protector,
 *      FORTIFY, PIE, full RELRO - boylece bilinmeyen bir overflow bile RCE degil
 *      guvenli bir crash olur.
 *   4. Constant-time-imsi karsilastirma notu: gercek bir parola kontrolu
 *      uzunluk-guvenli, ideal olarak constant-time bir karsilastirma kullanir
 *      (M16.5 koprusu); burada strncmp onu sinirlar.
 *
 * Build (sertlestirilmis): gcc -std=c17 -Wall -Wextra -Werror -Wpedantic -Wshadow -Wconversion
 *            -fstack-protector-strong -D_FORTIFY_SOURCE=2 -O2 -fpie -pie
 *            -Wl,-z,relro,-z,now patch_safe.c -o patch_safe
 */
#include <stdio.h>
#include <string.h>

#define PASS_CAP 32
static const char *const SECRET = "correct horse";

/* Dogrulanmissa 1, degilse 0 doner. Tasamaz: sinirli kopya. */
static int check_password(const char *input) {
    char pass[PASS_CAP];

    /* Sinirli kopya: en fazla PASS_CAP-1 bayt, her zaman NUL-sonlandirmali. */
    if (strlen(input) >= PASS_CAP) {
        fprintf(stderr, "input too long (max %d) -> rejected\n", PASS_CAP - 1);
        return 0;                       /* reddet, kirp-sonra-karsilastir yapma */
    }
    snprintf(pass, sizeof pass, "%s", input);

    /* Uzunluk-sinirli karsilastirma (iki tamponun otesine okuma yok). */
    return strncmp(pass, SECRET, PASS_CAP) == 0;
}

int main(int argc, char **argv) {
    if (argc < 2) { printf("usage: %s <password>\n", argv[0]); return 2; }
    int ok = check_password(argv[1]);
    printf("authenticated = %d -> %s\n", ok, ok ? "ACCESS GRANTED" : "denied");
    printf("(no buffer can overflow; over-length input is rejected, not copied)\n");
    return ok ? 0 : 1;
}
