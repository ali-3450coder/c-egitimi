/* inline_vs_macro.c - 'static inline' vs fonksiyon-benzeri makro. Makro kor
 * metindir (tip kontrolu yok, coklu-degerlendirme riski); inline fonksiyon ise
 * tip-kontrollu ve tek-degerlendirmelidir - yine de -O2'de derleyici onu
 * makroyla AYNI makine koduna inline eder (gercek asm icin bkz. Dogrulama
 * Kaydi). Yani inline, makronun hizini onun tehlikeleri OLMADAN verir:
 * inline tercih et. M10 Bolum 5/Bolum 9. */
#include <stdio.h>

#define MAX_MACRO(a, b) ((a) > (b) ? (a) : (b))

static inline int max_inline(int a, int b)
{
    return a > b ? a : b;
}

int main(void)
{
    int x = 10, y = 20;
    printf("MAX_MACRO(x,y)  = %d\n", MAX_MACRO(x, y));
    printf("max_inline(x,y) = %d\n", max_inline(x, y));
    return 0;
}
