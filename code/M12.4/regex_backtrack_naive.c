/* regex_backtrack_naive.c — NAIF / GUVENLIK: geri-izlemeli (backtracking) bir
 * regex eslestirici (literal / '.' / 'X*'). Bir yildizda once "sifir esle" dener
 * ve asagida basarisiz olunca "bir tuket ve tekrarla" - ortusen bolunmeleri
 * yeniden kesfeder. "aaaa...a" (icinde 'b' yok) uzerinde "a*a*...a*b" gibi
 * dusmanca bir desende, ayni a dizisi yildizlar arasinda kombinatoryal olarak
 * cok sayida sekilde dagitilabilir, bu yuzden adim sayisi PATLAR - ReDoS'un
 * ardindaki motor budur (M12.2/M12.3b Bolum 8). Durum-kumesi NFA'si (regex_nfa.c)
 * ayni desenleri LINEER zamanda esler. */
#include <stdio.h>
#include <string.h>

/* pat tum metni eslerse 1 doner. *steps ozyinelemeli cagrilari sayar. */
static int bt(const char *p, const char *t, unsigned long *steps) {
    (*steps)++;
    if (p[0] == '\0') return t[0] == '\0';
    int star = (p[1] == '*');
    if (star) {
        if (bt(p + 2, t, steps)) return 1;                 /* sifir tekrar */
        if (t[0] != '\0' && (p[0] == '.' || p[0] == t[0]))
            return bt(p, t + 1, steps);                     /* bir tuket, tekrarla */
        return 0;
    }
    if (t[0] != '\0' && (p[0] == '.' || p[0] == t[0]))
        return bt(p + 1, t + 1, steps);
    return 0;
}

int main(void) {
    char text[17];
    memset(text, 'a', 16);
    text[16] = '\0';                       /* a^16, 'b' olmadigindan esleme basarisiz */

    printf("backtracking matcher on a^16 (no 'b' -> forced full backtrack):\n");
    for (int k = 1; k <= 6; k++) {
        char pat[32];
        int pi = 0;
        for (int s = 0; s < k; s++) { pat[pi++] = 'a'; pat[pi++] = '*'; }
        pat[pi++] = 'b';
        pat[pi] = '\0';                    /* k yildizli "a*a*...a*b" */

        unsigned long steps = 0;
        int r = bt(pat, text, &steps);
        printf("  %2d stars  /%s/  match=%d  steps=%lu\n", k, pat, r, steps);
    }
    printf("(steps grow fast with k -> catastrophic backtracking; NFA stays linear)\n");
    return 0;
}
