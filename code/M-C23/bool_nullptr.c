/* bool_nullptr.c — [C23] bool/true/false keyword'leri + nullptr tip guvenligi.
 *
 * Derleme: -std=c2x (gcc13 OK, clang18 OK).
 *
 * C17'de: bool/true/false icin <stdbool.h> lazimdi (bunlar makroydu: true->1).
 * C23'te: bool, true, false GERCEK keyword; header'siz calisir.
 *         NULL yerine nullptr -> tip: nullptr_t, tam sayiya sessizce cozulmez.
 *
 * Neden nullptr: NULL cogu implementasyonda (void*)0 veya duz 0'dir. Variadic
 * fonksiyona NULL gecmek int/pointer boyut uyusmazligina yol acar (M04 variadic).
 * nullptr_t ayri bir tiptir -> _Generic ile int'ten ayirt edilebilir.
 */
#include <stdio.h>

/* nullptr_t'yi int 0'dan ayirt eden compile-time secim.
 * _Generic [C11]: derleme zamaninda ARGUMANIN TIPINE gore dal secer. */
#define TIP_ADI(x) _Generic((x),          \
    int:            "int",                 \
    void *:         "void*",               \
    typeof(nullptr): "nullptr_t",          \
    default:        "diger")

int main(void) {
    /* [C23] bool artik keyword — <stdbool.h> YOK. */
    bool hazir = true;
    bool bitti = false;
    printf("hazir=%d bitti=%d\n", hazir, bitti);

    /* [C23] nullptr — tipli null sabiti. */
    int *p = nullptr;
    printf("p == nullptr ? %s\n", (p == nullptr) ? "evet" : "hayir");

    /* Ayni "sifir gorunumu", FARKLI tipler: */
    printf("0       -> %s\n", TIP_ADI(0));         /* int      */
    printf("nullptr -> %s\n", TIP_ADI(nullptr));   /* nullptr_t */

    /* nullptr bool baglamda false gibi davranir (tanimli): */
    if (!p) {
        printf("nullptr, kosulda false olarak degerlendirildi\n");
    }
    return 0;
}
