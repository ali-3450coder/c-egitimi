/* macro_safe.c - duzeltmeler. (1) Her argumani VE tum govdeyi parantezle:
 * ((x)*(x)) SQUARE(1+1)'i dogru yapar. (2) Ama parantezler coklu
 * degerlendirmeyi DUZELTEMEZ - SQUARE(next_val()) hala onu iki kez cagirir;
 * tek gercek care bir fonksiyondur (static inline). (3) Cok-ifadeli makrolar
 * if/else altinda TEK ifade gibi davranmak icin do{}while(0) kullanmalidir.
 * M10 Bolum 5/Bolum 7. */
#include <stdio.h>

#define SQUARE(x) ((x) * (x))                    /* parantez precedence'i duzeltir */

/* tip-guvenli, tek-degerlendirmeli alternatif - makro yerine bunu tercih et */
static inline int square_fn(int x) { return x * x; }

/* cok-ifadeli makro dogru sekilde: tek ifade, dangling-; tuzagi yok */
#define SWAP(a, b) do { int tmp_ = (a); (a) = (b); (b) = tmp_; } while (0)

static int calls = 0;
static int next_val(void) { calls++; return 5; }

int main(void)
{
    printf("SQUARE(1+1) = %d  (parens -> correct)\n", SQUARE(1 + 1));

    /* Once bir degiskene degerlendir: SQUARE(next_val()) ve 'calls'i kardes
     * printf argumanlari olarak gecmek, 'calls'i makroya gore belirsiz sirada
     * okurdu (M02 sequence point'leri) ve coklu-degerlendirmeyi gizlerdi. */
    calls = 0;
    int m = SQUARE(next_val());
    printf("SQUARE(next_val()) = %d, calls=%d  (parens do NOT fix double-eval)\n",
           m, calls);

    calls = 0;
    int s = square_fn(next_val());
    printf("square_fn(next_val()) = %d, calls=%d  (inline -> single eval)\n",
           s, calls);

    int x = 1, y = 2;
    if (x < y) {
        SWAP(x, y);                              /* do-while if/else-guvenlidir */
    }
    printf("after SWAP: x=%d y=%d\n", x, y);
    return 0;
}
