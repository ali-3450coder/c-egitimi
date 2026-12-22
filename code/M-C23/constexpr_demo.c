/* constexpr_demo.c — [C23] constexpr nesne sabitleri.
 *
 * >>> MATRIS-IRAKSAMA DOSYASI <<<
 *   gcc13  -std=c2x : DERLENIR   (constexpr destekli)
 *   clang18 -std=c2x: DERLENMEZ  (constexpr YOK -> 'use of undeclared identifier')
 * Bu bir HATA DEGIL; modulun tezinin CANLI kanitidir: hicbir derleyici
 * digerinin ust-kumesi degildir (bkz bitint_demo.c = tam tersi ayrisma).
 *
 * C17'de derleme-zamani sabiti icin secenekler: #define (tipsiz, M10),
 * enum (yalniz int), veya 'const' (gercek sabit ifadesi DEGIL; dizi boyutu
 * olamaz). constexpr bunlarin hepsini cozer: tipli, gercek sabit ifade.
 */
#include <stdio.h>

/* [C23] constexpr: derleme-zamani sabiti; dizi boyutunda kullanilabilir,
 * #define'in aksine TIPLIDIR ve kapsam kurallarina uyar. */
constexpr int TAMPON_BOYUTU = 16;
constexpr double PI = 3.141592653589793;

/* constexpr sabit ifadedir -> dizi boyutu olarak gecerli (VLA degil, M06). */
static char tampon[TAMPON_BOYUTU];

int main(void) {
    /* static_assert [C23 tek-argumanli] ile derleme-zamani dogrulama. */
    static_assert(TAMPON_BOYUTU == 16);
    static_assert(sizeof(tampon) == 16);

    printf("TAMPON_BOYUTU = %d, sizeof(tampon) = %zu\n",
           TAMPON_BOYUTU, sizeof(tampon));
    printf("PI = %.5f\n", PI);
    return 0;
}
