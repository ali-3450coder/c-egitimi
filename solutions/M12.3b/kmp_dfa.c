/* kmp_dfa.c — M12.3b Bolum 6 Sv4: KMP otomati ACIKCA yapilmis hali.
 *
 * Desenden tam bir DFA kurariz: dfa[state][c] = 'state'teyken c baytini okuduktan
 * sonraki durum. Eslesme o zaman metin uzerinde saf bir gecis dongusudur -
 * karakter basi BIR tablo aramasi, SIFIR geri-izleme, O(n). Bu, KMP'nin failure
 * function'inin ortuk olarak kodladigi deterministik sonlu otomattir (DFA) ve
 * M12.4'e (lexer'lar, protokol durum makineleri) dogrudan giristir. State m,
 * kabul durumudur; ORTUSSEN (overlapping) eslesmeler tek geciste bulunsun diye
 * onun cikan gecislerini de tutariz.
 *
 * Build: gcc -std=c17 -Wall -Wextra -Werror -Wpedantic -Wshadow -Wconversion
 *            kmp_dfa.c -o kmp_dfa
 */
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define A 256          /* bayt alfabesi */

int main(void) {
    const char *pat = "ababaca";
    size_t m = strlen(pat);

    int *dfa = calloc((m + 1) * A, sizeof *dfa);   /* dfa[state*A + c] */
    if (!dfa) return 1;

    /* Sedgewick DFA insasi. */
    dfa[0 * A + (unsigned char)pat[0]] = 1;
    size_t x = 0;
    for (size_t j = 1; j <= m; j++) {
        for (size_t c = 0; c < A; c++)
            dfa[j * A + c] = dfa[x * A + c];        /* uyusmazlik gecislerini kopyala */
        if (j < m) {
            dfa[j * A + (unsigned char)pat[j]] = (int)(j + 1);  /* eslesme gecisi */
            x = (size_t)dfa[x * A + (unsigned char)pat[j]];     /* yeniden baslatma durumu */
        }
    }

    const char *text = "abababacaba ababaca end";
    size_t state = 0, matches = 0;
    printf("DFA run over \"%s\":\n", text);
    for (size_t i = 0; text[i]; i++) {
        state = (size_t)dfa[state * A + (size_t)(unsigned char)text[i]];
        if (state == m) {
            printf("  match '%s' ending at index %zu\n", pat, i);
            matches++;
        }
    }
    printf("total matches = %zu (pure state transitions, no backtracking)\n", matches);

    free(dfa);
    return 0;
}
