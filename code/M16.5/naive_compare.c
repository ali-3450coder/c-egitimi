/* naive_compare.c — M16.5 Bolum 5 NAIF: erken-cikisli karsilastirma = timing sizintisi.
 *
 * ETIK CERCEVE: savunma amacli. Burada gosterilen HATA, saldirganin
 * nasil somurdugu degil; kendi kodumuzu neden boyle YAZMAMAMIZ gerektigi.
 *
 * SORUN: Asagidaki memcmp-tarzi karsilastirma, ilk FARKLI byte'ta erken doner. Yani
 * calisma suresi, girilen degerin gizli deger ile KAC byte ortustugune baglidir. Bir
 * saldirgan MAC/parola/token'i byte-byte tahmin ederken bu sure farkini olcerek dogru
 * byte'i bulabilir (secret-dependent branch = yan-kanal). Karsilastirma "dogru/yanlis"
 * bilgisini sizdirmiyor gibi gorunse de, NE KADAR SURE bilgisini sizdiriyor.
 *
 * KURAL: gizli-veriye bagli dallanma (branch) ya da erken-cikis, sabit-zamanli olmasi
 * gereken her yerde yasaktir. Bu dosya problemi somutlastirir; ct_compare.c cozer.
 *
 * Build: gcc -std=c17 -Wall -Wextra -Werror -Wpedantic -Wshadow -Wconversion
 *            naive_compare.c -o naive_compare
 */
#include <stdio.h>
#include <stddef.h>

/* NAIF: ilk uyumsuzlukta doner -> sure, ortusen prefix uzunluguna baglidir. */
static int naive_equal(const unsigned char *a, const unsigned char *b, size_t n) {
    for (size_t i = 0; i < n; i++) {
        if (a[i] != b[i]) {
            return 0;   /* ERKEN CIKIS: iste timing sizintisi tam burada */
        }
    }
    return 1;
}

int main(void) {
    const unsigned char secret[8] = { 0xDE, 0xAD, 0xBE, 0xEF, 0x01, 0x02, 0x03, 0x04 };

    /* Ilk byte bile yanlis: dongu 1 turda biter. */
    const unsigned char guess_early[8] = { 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 };
    /* Ilk 7 byte dogru: dongu 8 tura kadar gider -> DAHA UZUN surer. */
    const unsigned char guess_late[8]  = { 0xDE, 0xAD, 0xBE, 0xEF, 0x01, 0x02, 0x03, 0xFF };

    printf("naive_equal(early wrong) = %d\n", naive_equal(secret, guess_early, 8));
    printf("naive_equal(late wrong)  = %d\n", naive_equal(secret, guess_late, 8));
    printf("PROBLEM: 'late wrong' dallari 'early wrong'dan DAHA COK donguyu calistirir;\n");
    printf("         bu sure farki gizli byte'lari byte-byte kurtarmaya yeter (yan-kanal).\n");
    return 0;
}
