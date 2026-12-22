/* edit_distance.c — M12.2 Bolum 11 MINI-PROJE: Levenshtein duzenleme mesafesi (DP),
 * operasyon geri-izlemesiyle.
 *
 * dp[i][j] = s[0..i)'yi t[0..j)'ye cevirmek icin en az tek-karakter duzenleme
 * (ekle / sil / degistir). Gecisler:
 *   - eslesme (s[i-1]==t[j-1]):  dp[i-1][j-1]            (maliyet 0)
 *   - degistir:                  dp[i-1][j-1] + 1
 *   - s'den sil:                 dp[i-1][j]   + 1
 *   - s'ye ekle:                 dp[i][j-1]   + 1
 * O(mn) tabloyu doldurduktan sonra dp[m][n]'den geriye yururuz ve gercek
 * duzenleme betigini yeniden kurariz. `diff`, imla denetleyiciler (M11.4a) ve
 * DNA hizalamasi tam olarak boyle calisir.
 *
 * Build: gcc -std=c17 -Wall -Wextra -Werror -Wpedantic -Wshadow -Wconversion
 *            edit_distance.c -o edit_distance
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static size_t min3(size_t a, size_t b, size_t c) {
    size_t m = (a < b) ? a : b;
    return (m < c) ? m : c;
}

int main(void) {
    const char *s = "kitten", *t = "sitting";
    size_t m = strlen(s), n = strlen(t);

    size_t *dp = malloc((m + 1) * (n + 1) * sizeof *dp);
    if (!dp) return 1;
#define D(i, j) dp[(i) * (n + 1) + (j)]
    for (size_t i = 0; i <= m; i++) D(i, 0) = i;     /* s'nin tamamini sil */
    for (size_t j = 0; j <= n; j++) D(0, j) = j;     /* t'nin tamamini ekle */
    for (size_t i = 1; i <= m; i++)
        for (size_t j = 1; j <= n; j++) {
            size_t cost = (s[i - 1] == t[j - 1]) ? 0u : 1u;
            D(i, j) = min3(D(i - 1, j) + 1,          /* sil */
                           D(i, j - 1) + 1,          /* ekle */
                           D(i - 1, j - 1) + cost);  /* eslesme/degistir */
        }

    printf("edit_distance(\"%s\", \"%s\") = %zu\n", s, t, D(m, n));
    printf("operations (read end -> start):\n");
    size_t i = m, j = n;
    while (i > 0 || j > 0) {
        if (i > 0 && j > 0 && s[i - 1] == t[j - 1]) {
            printf("  match   %c\n", s[i - 1]); i--; j--;
        } else if (i > 0 && j > 0 && D(i, j) == D(i - 1, j - 1) + 1) {
            printf("  replace %c -> %c\n", s[i - 1], t[j - 1]); i--; j--;
        } else if (i > 0 && D(i, j) == D(i - 1, j) + 1) {
            printf("  delete  %c\n", s[i - 1]); i--;
        } else {
            printf("  insert  %c\n", t[j - 1]); j--;
        }
    }
#undef D
    free(dp);
    return 0;
}
