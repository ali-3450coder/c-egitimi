/* ckdint_guard.c — [C23] <stdckdint.h> checked integer + TASINABILIR geri-dusum.
 *
 * Derleme: -std=c2x (gcc13 OK, clang18 OK) — __has_include ile HER IKISINDE derlenir.
 *
 * Bu, modulun pratik cekirdegi: C23 ozelligini KOSULLU kullanmak.
 *   clang18 -> <stdckdint.h> VAR  -> ckd_mul() ile tasma tespiti (donanim bayragi).
 *   gcc13   -> <stdckdint.h> YOK  -> elle bolme-tabanli guard (M16.2 patern).
 * Ayni API (guvenli_mul), iki uygulama; cagiran kod degismez.
 *
 * Neden var: unsigned carpma tasmasi TANIMLIDIR (sarar) -> UBSan yakalamaz.
 * calloc(n, size) tarzi hesaplar sessizce kucuk buffer uretir (M07.1 calloc
 * tasma korumasi, M16.2 int-overflow -> heap-overflow zinciri).
 */
#include <stdio.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

#if defined(__has_include)
#  if __has_include(<stdckdint.h>)
#    include <stdckdint.h>
#    define CKDINT_VAR 1
#  endif
#endif

/* size_t carpimini guvenli yapar: tasma varsa false doner, *out'a dokunmaz. */
static bool guvenli_mul(size_t a, size_t b, size_t *out) {
#ifdef CKDINT_VAR
    /* [C23] ckd_mul: tasarsa true, sonucu yine *out'a (sarilmis) yazar
     * ama biz true'da hata sayip *out'u kullanmayiz. */
    size_t tmp;
    if (ckd_mul(&tmp, a, b)) {
        return false;   /* tasma */
    }
    *out = tmp;
    return true;
#else
    /* Tasinabilir el-guard (C17-uyumlu): a != 0 ise a*b > SIZE_MAX <=> b > MAX/a */
    if (a != 0 && b > SIZE_MAX / a) {
        return false;   /* tasma */
    }
    *out = a * b;
    return true;
#endif
}

int main(void) {
#ifdef CKDINT_VAR
    printf("[yol] <stdckdint.h> VAR  -> ckd_mul kullaniliyor\n");
#else
    printf("[yol] <stdckdint.h> YOK  -> elle bolme-guard kullaniliyor\n");
#endif

    size_t r;
    if (guvenli_mul(1000, 8, &r)) {
        printf("1000 * 8 = %zu (guvenli)\n", r);
    }

    /* Buyuk carpim: SIZE_MAX'i asar -> tasma yakalanmali. */
    size_t buyuk = SIZE_MAX / 2 + 1;
    if (!guvenli_mul(buyuk, 4, &r)) {
        printf("(SIZE_MAX/2+1) * 4 = TASMA tespit edildi (buffer hesabi reddedildi)\n");
    } else {
        printf("HATA: tasma kacirildi -> r=%zu\n", r);
    }
    return 0;
}
