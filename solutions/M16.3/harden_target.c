/* harden_target.c — M16.3 mini-proje hedefi: AYNI zayif program, ret2win/ROP
 * payload'unu yenen mitigation'lari gostermek icin iki sekilde derlenmis
 * (exploit -> patch).
 *
 * ETIK CERCEVE (Bolum 12): savunmaci muhendislik. harden_rop.sh bunu VULN vs
 * HARDENED derler ve ikisine de ayni overflow'u ates eder.
 *
 * Bug (sabit bir tampona sinirsiz okuma) mitigation'larin yakalayacak bir seyi
 * olsun diye KASITLI tutuldu. Burada defense in depth'in iki bagimsiz katmani var:
 *   1. Derleyici/linker mitigation'lari (harden_rop.sh'daki bayraklar):
 *        -fstack-protector-strong : buf ile kaydedilmis RIP arasinda bir canary ->
 *                                   overflow __stack_chk_fail'i tetikler ve ret'ten
 *                                   ONCE abort eder (M16.1).
 *        -pie -fPIE               : yukleme adresi rastgelelestirilir -> win()/gadget
 *                                   adresleri bir leak olmadan bilinmez (M16.3 Bolum 8).
 *        -Wl,-z,relro,-z,now      : full RELRO -> GOT salt-okunur (ret2plt/GOT zorlasir).
 *        -fcf-protection          : Intel CET IBT endbr inis pistleri (ileri-kenar CFI).
 *   2. GERCEK cozum (asagidaki safe_read, -DSAFE ile etkin): girdiyi sinirla.
 *      Tasamayan bir bug'in hicbir mitigation'a ihtiyaci yoktur.
 *
 * Build (vuln)    : gcc -fno-stack-protector -no-pie -O0 harden_target.c gadget-siz
 * Build (hardened): gcc -fstack-protector-strong -pie -fPIE -O1 -D_FORTIFY_SOURCE=2 \
 *                       -Wl,-z,relro,-z,now -fcf-protection harden_target.c
 * Build (fixed)   : -DSAFE ekle  (sinirli girdi; overflow mumkun degil)
 */
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>

__attribute__((used))
static void win(void) {
    puts("win(): HIJACKED — mitigation was absent");
    fflush(stdout);
}

static void vuln(void) {
    char buf[64];
#ifdef SAFE
    /* GERCEK COZUM: sinirli okuma. En fazla sizeof(buf)-1 bayt, her zaman
     * NUL-sonlandirmali. Overflow mumkun degil, bu yuzden hicbir mitigation bile
     * calistirilmaz. */
    ssize_t n = read(0, buf, sizeof(buf) - 1);
    if (n < 0) { perror("read"); return; }
    buf[n] = '\0';
    printf("safe: read %zd bounded bytes\n", n);
#else
    /* NAIF: sinirsiz - yakalanmak icin derleyici mitigation'larina guvenir. */
    ssize_t n = read(0, buf, 256);
    (void)n;
#endif
}

int main(void) {
    puts("send payload on stdin:");
    fflush(stdout);
    vuln();
    puts("returned normally");
    exit(0);
}
