/* coin_dp.c — DINAMIK PROGRAMLAMA: minimum-bozukluk (asagidan-yukari).
 * dp[a] = a tutarini yapmak icin en az para = 1 + (c<=a olan paralar uzerinde
 * min dp[a-c]). Iki DP imzasi da burada: OPTIMAL ALT-YAPI (a icin en iyi, a-c
 * icin en iyiden kurulur) ve ORTUSSEN ALT-PROBLEMLER (dp[a-c] a boyunca yeniden
 * kullanilir). Greedy surumun (coin_greedy_naive.c) aksine bu, HER para kumesi
 * icin DAIMA optimaldir. O(tutar * #para) zaman, O(tutar) bellek. */
#include <stdio.h>
#include <stdlib.h>
#include <limits.h>

/* tutar icin min para, yapilamazsa -1, OOM'da -2 doner. */
static int min_coins(const int *coins, size_t nc, int amount) {
    if (amount < 0) return -1;
    int *dp = malloc((size_t)(amount + 1) * sizeof *dp);
    if (!dp) return -2;
    dp[0] = 0;
    for (int a = 1; a <= amount; a++) {
        int best = INT_MAX;
        for (size_t i = 0; i < nc; i++) {
            if (coins[i] <= a && dp[a - coins[i]] != INT_MAX && dp[a - coins[i]] + 1 < best)
                best = dp[a - coins[i]] + 1;
        }
        dp[a] = best;
    }
    int r = (dp[amount] == INT_MAX) ? -1 : dp[amount];
    free(dp);
    return r;
}

int main(void) {
    int arbitrary[] = {1, 3, 4};
    printf("coins {1,3,4} amount 6: DP optimal = %d coins (3+3)\n",
           min_coins(arbitrary, 3, 6));
    int us[] = {1, 5, 10, 25};
    printf("coins {1,5,10,25} amount 63: DP optimal = %d coins\n",
           min_coins(us, 4, 63));
    return 0;
}
