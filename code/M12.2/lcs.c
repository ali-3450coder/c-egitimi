/* lcs.c — DINAMIK PROGRAMLAMA: en uzun ortak alt-dizi (longest common subsequence).
 * s[0..i) ve t[0..j) on-ekleri uzerinde:
 *   s[i-1]==t[j-1] ise:  LCS(i,j) = 1 + LCS(i-1,j-1)
 *   degilse:             LCS(i,j) = max(LCS(i-1,j), LCS(i,j-1))
 * 2B bir tablo, O(|s|*|t|) zaman ve bellek. Asagidan-yukari doldururuz, sonra
 * gercek bir LCS dizesini geri-izleriz. Bu, `diff`in ve DNA dizi hizalamasinin
 * (Bolum 10) arkasindaki motordur. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* LCS uzunlugunu doner; sigiyorsa bir LCS'yi out'a yazar (NUL-sonlandirmali). */
static size_t lcs(const char *s, const char *t, char *out, size_t outcap) {
    size_t m = strlen(s), n = strlen(t);
    size_t *dp = calloc((m + 1) * (n + 1), sizeof *dp);
    if (!dp) return 0;
#define DP(i, j) dp[(i) * (n + 1) + (j)]
    for (size_t i = 1; i <= m; i++)
        for (size_t j = 1; j <= n; j++)
            DP(i, j) = (s[i - 1] == t[j - 1])
                         ? DP(i - 1, j - 1) + 1
                         : (DP(i - 1, j) >= DP(i, j - 1) ? DP(i - 1, j) : DP(i, j - 1));

    size_t len = DP(m, n);
    if (len < outcap) {                      /* bir LCS'yi sagdan sola geri-izle */
        size_t i = m, j = n, k = len;
        out[len] = '\0';
        while (i > 0 && j > 0) {
            if (s[i - 1] == t[j - 1]) { out[--k] = s[i - 1]; i--; j--; }
            else if (DP(i - 1, j) >= DP(i, j - 1)) i--;
            else j--;
        }
    }
#undef DP
    free(dp);
    return len;
}

int main(void) {
    char buf[64];
    size_t l1 = lcs("AGCAT", "GAC", buf, sizeof buf);
    printf("LCS(AGCAT, GAC)      len=%zu  one-LCS=\"%s\"\n", l1, buf);
    size_t l2 = lcs("ABCBDAB", "BDCAB", buf, sizeof buf);
    printf("LCS(ABCBDAB, BDCAB)  len=%zu  one-LCS=\"%s\"\n", l2, buf);
    return 0;
}
