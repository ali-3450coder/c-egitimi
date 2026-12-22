/* coin_greedy_naive.c — NAIF / ZITLIK: acgozlu (greedy) minimum-bozukluk.
 * Greedy kural: "her zaman hala sigan en buyuk parayi al". KANONIK para
 * sistemleri icin (mesela {1,5,10,25}) bu tesadufen optimaldir. KEYFI sistemler
 * icin YANLISTIR: {1,3,4} ile 6 yapmak, greedy 4+1+1 = 3 para kapar, ama optimum
 * 3+3 = 2 paradir (coin_dp.c). Asil tehlike: greedy yanlis cevabi SESSIZCE doner
 * - crash yok, sadece daha kotu sonuc. Greedy dogrulugu her problem icin
 * KANITLANMALI, asla varsayilmamalidir. Paralar azalan sirali gerektirir. */
#include <stdio.h>

static int greedy_coins(const int *coins_desc, size_t nc, int amount) {
    int count = 0;
    for (size_t i = 0; i < nc; i++)
        while (amount >= coins_desc[i]) {
            amount -= coins_desc[i];
            count++;
        }
    return (amount == 0) ? count : -1;
}

int main(void) {
    int arbitrary[] = {4, 3, 1};          /* azalan */
    printf("coins {1,3,4} amount 6: greedy = %d coins (4+1+1) -- but optimum is 2!\n",
           greedy_coins(arbitrary, 3, 6));
    int us[] = {25, 10, 5, 1};
    printf("coins {1,5,10,25} amount 63: greedy = %d coins (canonical -> optimal here)\n",
           greedy_coins(us, 4, 63));
    return 0;
}
