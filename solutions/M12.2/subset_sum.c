/* subset_sum.c — M12.2 Bolum 6 Sv4: budamali geri-izleme ile ALT-KUME TOPLAMI.
 *
 * Soru: `set`in, tam olarak `target`e toplanan bir alt-kumesi var mi? Arama bir
 * ikili secim agacidir (her elemani dahil et / haric tut => 2^n yaprak), ama iki
 * yolla BUDARIZ: (1) yuruyen toplam zaten astiysa dur, (2) KALAN elemanlarin
 * toplami artik hedefe ulasamiyorsa dur. Budamanin 2^n kaba kuvvete karsi
 * etkisini gostermek icin dugumleri sayariz ve bir tanik alt-kume yazdiririz.
 *
 * Not: alt-kume toplami NP-tamdir; backtracking+budama yalnizca kucuk n icin
 * pratiktir. `target` kucukken bir sozde-polinom DP (O(n*target), coin_dp.c ile
 * ayni bicim) vardir - ama o O(target), target'in BIT uzunlugunda usteldir; bu
 * yuzden minik bir girdi dizesi bile patlayabilir (Bolum 8 koprusu).
 *
 * Build: gcc -std=c17 -Wall -Wextra -Werror -Wpedantic -Wshadow -Wconversion
 *            subset_sum.c -o subset_sum
 */
#include <stdio.h>
#include <stdbool.h>

static int           set_[] = {3, 34, 4, 12, 5, 2};
static size_t        NS;
static int           chosen[16];
static size_t        nchosen;
static unsigned long nodes;
static int           suffix_sum[17];   /* suffix_sum[i] = set_[i..)'nin toplami */

static bool solve(size_t i, int remaining) {
    nodes++;
    if (remaining == 0) return true;            /* tam alt-kume bulundu */
    if (i >= NS) return false;
    if (remaining < 0) return false;            /* buda: asti */
    if (suffix_sum[i] < remaining) return false;/* buda: hedefe ulasilamaz */

    chosen[nchosen++] = set_[i];                /* dal 1: set_[i]'yi dahil et */
    if (solve(i + 1, remaining - set_[i])) return true;
    nchosen--;

    return solve(i + 1, remaining);             /* dal 2: set_[i]'yi haric tut */
}

int main(void) {
    NS = sizeof set_ / sizeof set_[0];
    suffix_sum[NS] = 0;
    for (size_t i = NS; i-- > 0; ) suffix_sum[i] = suffix_sum[i + 1] + set_[i];

    int target = 9;
    nodes = 0; nchosen = 0;
    bool found = solve(0, target);

    printf("subset of {3,34,4,12,5,2} summing to %d: %s\n", target, found ? "YES" : "NO");
    if (found) {
        printf("  witness:");
        for (size_t i = 0; i < nchosen; i++) printf(" %d", chosen[i]);
        putchar('\n');
    }
    printf("  nodes explored = %lu  (brute force 2^n = %lu)\n", nodes, 1UL << NS);
    return 0;
}
