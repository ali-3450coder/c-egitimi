/* asm_probe.c — incelenir, CALISTIRILMAZ. Su komutla derle:
 *     gcc -O2 -S -masm=intel asm_probe.c -o asm_probe.s
 * boylece optimize edicinin kucuk veri-bagimli secimleri nasil DALSIZ
 * (branchless) koda (kosullu tasimalar, cmov) cevirdigini gor; bu, rastgele
 * veride dal-yanlis-tahmin (branch-misprediction) duraklamalarindan kacinir -
 * Bolum 9 performans noktasi. main() yok: bu bir nesne/asm sergisidir. */
#include <stddef.h>

/* merge()'in (mergesort.c) kalbindeki "kucuk olani al" adimi. */
int select_min(int a, int b) {
    return a < b ? a : b;
}

/* Tasma-guvenli uc-yollu karsilastirici (stdlib_qsort.c). */
int cmp3(int a, int b) {
    return (a > b) - (a < b);
}

/* Tasma-guvenli bir ikili-arama orta-nokta adimi (binsearch.c). */
size_t mid_step(size_t lo, size_t hi) {
    return lo + (hi - lo) / 2;
}
