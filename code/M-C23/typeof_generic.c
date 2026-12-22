/* typeof_generic.c — [C23] typeof/typeof_unqual + [C11] _Generic.
 *
 * Derleme: -std=c2x -Wpedantic (gcc13 OK, clang18 OK) — STANDART C, eklenti yok.
 *
 * C17'de typeof GNU eklentisiydi (__typeof__). C23 onu STANDARTLASTIRDI.
 * Deger: bir degiskeni "baska bir seyle ayni tipte" tanimlayabilmek; makro
 * icinde gecici degiskeni dogru tiple olusturmak (M10 makro tip-guvenligi).
 *
 * NOT: tasinabilir tip-guvenli MAX icin GNU statement-expression ({...})
 * gerekir, o da -Wpedantic'i bozar. Bu yuzden burada typeof'u STANDART
 * kullanimlarla (degisken tanimi + do/while swap) gosteriyoruz.
 */
#include <stdio.h>

/* typeof ile tip-guvenli SWAP: gecici _t, a ile ayni tipte olur.
 * do/while(0) [M10 idiom] -> standart, -Wpedantic temiz.
 * (Klasik makro uyarisi gecerli: a,b yan-etkisiz lvalue olmali.) */
#define SWAP(a, b)                   \
    do {                             \
        typeof(a) _t = (a);          \
        (a) = (b);                   \
        (b) = _t;                    \
    } while (0)

/* typeof_unqual [C23]: const/volatile niteleyicilerini SOYAR.
 * Kopya-degisken uretirken const'i tasimak istemezsin. */
static void nitelik_soyma_ornegi(void) {
    const int sabit = 42;
    typeof_unqual(sabit) kopya = sabit;  /* kopya: 'int' (const degil) */
    kopya += 1;                          /* const olsaydi derleme hatasi */
    printf("const soyuldu, kopya = %d\n", kopya);
}

/* _Generic [C11]: derleme zamaninda argumanin TIPINE gore dal secer.
 * typeof ile birlikte tip-yonlendirmeli davranis kurar. */
#define TIP_ETIKETI(x) _Generic((x), \
    int:    "int",                   \
    long:   "long",                  \
    double: "double",                \
    default: "diger")

int main(void) {
    int x = 3, y = 7;
    printf("swap oncesi: x=%d y=%d\n", x, y);
    SWAP(x, y);
    printf("swap sonrasi: x=%d y=%d\n", x, y);

    /* typeof ile 'x ile ayni tipte' degisken; tip degisirse otomatik uyar. */
    typeof(x) z = x + y;
    printf("z (typeof x) = %d, tip = %s\n", z, TIP_ETIKETI(z));
    printf("3.14 tipi = %s\n", TIP_ETIKETI(3.14));

    nitelik_soyma_ornegi();
    return 0;
}
