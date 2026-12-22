/* grep_lite.c — M12.3b Bolum 11 MINI-PROJE: KMP uzerine kurulu minik bir grep.
 *
 * Bir belgeyi satir satir tara ve deseni iceren her satiri, 1-tabanli satir
 * numarasi ve ilk eslesmenin sutunu ile raporla - grep(1)'in cekirdegi. Eslesme
 * KMP kullanir; boylece her satir geri-izleme olmadan O(satir uzunlugu)'nde
 * taranir (ReDoS'a dayanikli ozellik, Bolum 8). Deterministik bir demo icin
 * gomulu bir belge uzerinde kendi kendine yeter.
 *
 * Build: gcc -std=c17 -Wall -Wextra -Werror -Wpedantic -Wshadow -Wconversion
 *            grep_lite.c -o grep_lite
 */
#include <stdio.h>
#include <string.h>

static void build_lps(const char *pat, size_t m, size_t *lps) {
    lps[0] = 0;
    size_t len = 0, i = 1;
    while (i < m) {
        if (pat[i] == pat[len]) lps[i++] = ++len;
        else if (len > 0)       len = lps[len - 1];
        else                    lps[i++] = 0;
    }
}

/* 'text'teki ilk eslesme sutunu, ya da (size_t)-1. lps, pat icin onceden hesaplanmis. */
static size_t kmp_first(const char *text, const char *pat, const size_t *lps, size_t m) {
    size_t i = 0, j = 0;
    while (text[i]) {
        if (text[i] == pat[j]) {
            i++; j++;
            if (j == m) return i - m;
        } else if (j > 0) {
            j = lps[j - 1];
        } else {
            i++;
        }
    }
    return (size_t)-1;
}

int main(void) {
    static const char *doc[] = {
        "the quick brown fox",
        "jumps over the lazy dog",
        "the end is near",
        "pattern matching is fun",
    };
    size_t nlines = sizeof doc / sizeof doc[0];

    const char *pat = "the";
    size_t m = strlen(pat);
    size_t lps[8];
    build_lps(pat, m, lps);

    printf("grep '%s':\n", pat);
    for (size_t li = 0; li < nlines; li++) {
        size_t col = kmp_first(doc[li], pat, lps, m);
        if (col != (size_t)-1)
            printf("  line %zu col %zu: %s\n", li + 1, col + 1, doc[li]);
    }
    return 0;
}
