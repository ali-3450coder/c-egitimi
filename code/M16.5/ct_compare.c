/* ct_compare.c — M16.5 Bolum 5 PRODUCTION: sabit-zamanli (constant-time) karsilastirma.
 *
 * ETIK CERCEVE (Bolum 12): savunma amacli; kendi kodumuzu yan-kanala direncli yapmak.
 *
 * FIKIR: naive_compare.c'nin erken-cikisini yok et. Farklari bir akumulatorde OR'la;
 * dongu HER ZAMAN sonuna kadar doner, girdi ne olursa olsun ayni sayida is yapar.
 * Sonuc yalnizca "tum byte'lar esit mi" bilgisini tasir, "kacinci byte farkli" bilgisini
 * DEGIL. Boylece calisma suresi gizli veriden bagimsiz olur.
 *
 *   diff = 0
 *   her i icin: diff |= a[i] ^ b[i]      (fark varsa bit set olur, bir daha temizlenmez)
 *   esit  <=>  diff == 0
 *
 * volatile: derleyicinin "diff != 0 oldu, kalani atla" seklinde erken-cikis EKLEMESINI
 * engellemek icin akumulatoru okuma/yazmayi gozlemlenebilir kilariz (compiler_breaks_ct.c
 * bunu asm ile kanitlar). Bu, "compiler'in constant-time kodu bozmasi" probleminin
 * pratik cozumudur.
 *
 * Build: gcc -std=c17 -Wall -Wextra -Werror -Wpedantic -Wshadow -Wconversion
 *            ct_compare.c -o ct_compare
 */
#include <stdio.h>
#include <stddef.h>

/* Donen: 1 == esit, 0 == farkli. Sure yalnizca n'e baglidir, icerige degil.
 * volatile derleyicinin erken-cikis dali eklemesini engeller.
 * Not: solutions/M16.5/ct_util.c icindeki ct_diff() 0 == esit, 1 == farkli doner. */
int ct_equal(const unsigned char *a, const unsigned char *b, size_t n) {
    volatile unsigned char diff = 0;
    for (size_t i = 0; i < n; i++) {
        diff = (unsigned char)(diff | (unsigned char)(a[i] ^ b[i]));
    }
    /* diff'i 0/1'e indirge: sifir-disi -> 1. Yine dalsiz. */
    unsigned char d = diff;
    return (d == 0) ? 1 : 0;
}

int main(void) {
    const unsigned char secret[8] = { 0xDE, 0xAD, 0xBE, 0xEF, 0x01, 0x02, 0x03, 0x04 };
    const unsigned char guess_early[8] = { 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 };
    const unsigned char guess_late[8]  = { 0xDE, 0xAD, 0xBE, 0xEF, 0x01, 0x02, 0x03, 0xFF };
    const unsigned char guess_ok[8]    = { 0xDE, 0xAD, 0xBE, 0xEF, 0x01, 0x02, 0x03, 0x04 };

    printf("ct_equal(early wrong) = %d\n", ct_equal(secret, guess_early, 8));
    printf("ct_equal(late wrong)  = %d\n", ct_equal(secret, guess_late, 8));
    printf("ct_equal(correct)     = %d\n", ct_equal(secret, guess_ok, 8));
    printf("GARANTI: her cagri 8 turu da doner; sure ortusme-uzunlugundan BAGIMSIZ.\n");
    return 0;
}
