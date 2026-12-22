/* secure_zero.c — M16.5 Bolum 5/Bolum 7: gizli veriyi bellekten guvenli silme.
 *
 * ETIK CERCEVE (Bolum 12): savunma amacli; sirlarin bellekte kalmasini onlemek.
 *
 * PROBLEM: Bir parola/anahtar kullanildiktan sonra `memset(buf, 0, n)` ile silinir sanilir.
 * Ama buf fonksiyon donusunde bir daha OKUNMUYORSA, derleyici "olu magaza" (dead-store)
 * eliminasyonu ile memset'i SILER (M17.2 dead-store dersi). Sir bellekte/swapte/core
 * dump'ta kalir (M17.1 Bolum 8 core-dump sir sizintisi koprusu). Bu, "sifirlama optimize
 * edildi" sinifidir.
 *
 * COZUM (3 secenek, tasinabilirlik sirasiyla):
 *   1. explicit_bzero(buf, n)      -- BSD/glibc; optimize edilemez (bu makinede VAR).
 *   2. memset_explicit(buf, n)     -- [C23]; bu toolchain'de header'da YOK (M-C23 notu).
 *   3. volatile fonksiyon-pointer ile memset veya byte-byte volatile yazma -- tasinabilir.
 *
 * Build: gcc -std=c17 -D_DEFAULT_SOURCE -Wall -Wextra -Werror -Wpedantic -Wshadow -Wconversion
 *            secure_zero.c -o secure_zero
 */
#include <stdio.h>
#include <string.h>   /* memset, explicit_bzero (_DEFAULT_SOURCE ile) */
#include <stddef.h>

/* NAIF: memset son okuma degilse derleyici bunu ELEYEBILIR. Egitim amacli. */
static void wipe_naive(void *p, size_t n) {
    memset(p, 0, n);
}

/* Tasinabilir garanti: volatile byte yazma optimize edilemez (gozlemlenebilir yan etki).
 * explicit_bzero yoksa bu desen her yerde calisir. */
static void wipe_volatile(void *p, size_t n) {
    volatile unsigned char *vp = (volatile unsigned char *)p;
    while (n--) {
        *vp++ = 0;
    }
}

int main(void) {
    char secret[32];
    /* Gercek bir sir gibi doldur. */
    memcpy(secret, "SUPER-SECRET-KEY-material-000000", sizeof secret);
    printf("once  : ilk byte = 0x%02X ('%c')\n",
           (unsigned char)secret[0], secret[0]);

    /* Yol 1: ozellik makrosu varsa explicit_bzero, yoksa tasinabilir fallback. */
#if ((defined(__GLIBC__) && ((__GLIBC__ > 2) || (__GLIBC__ == 2 && __GLIBC_MINOR__ >= 25))) && \
     (defined(_DEFAULT_SOURCE) || defined(_BSD_SOURCE) || defined(_GNU_SOURCE))) || \
    defined(__FreeBSD__) || defined(__OpenBSD__) || defined(__NetBSD__)
    explicit_bzero(secret, sizeof secret);
    printf("explicit_bzero sonrasi ilk byte = 0x%02X\n", (unsigned char)secret[0]);
#else
    wipe_volatile(secret, sizeof secret);
    printf("wipe_volatile fallback sonrasi ilk byte = 0x%02X\n", (unsigned char)secret[0]);
#endif

    /* Yol 2 (tasinabilir): volatile ile yeniden doldurup sil. */
    memcpy(secret, "ANOTHER-SECRET-value-abcdefghij0", sizeof secret);
    wipe_volatile(secret, sizeof secret);
    printf("wipe_volatile  sonrasi ilk byte = 0x%02X\n", (unsigned char)secret[0]);

    /* wipe_naive'i sadece 'var ama guvenilmez' diye gosteriyoruz. */
    (void)wipe_naive;
    printf("DERS: son-okuma yoksa naive memset optimize edilebilir; explicit_bzero/volatile kullan.\n");
    return 0;
}
