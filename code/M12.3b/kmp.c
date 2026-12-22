/* kmp.c — KNUTH-MORRIS-PRATT alt-dizi aramasi, O(n+m).
 * Failure function'i onceden hesapla (LPS[i] = pat[0..i]'nin, ayni zamanda onun
 * bir son-eki (suffix) de olan en uzun oz-on-ekinin (proper prefix) uzunlugu).
 * Bir uyusmazlikta deseni yeniden taramak yerine LPS ile kaydiririz - METIN
 * index'i asla geri gitmez. Bu geri-izleme-yok ozelligi, tam da KMP / otomatlarin
 * felaket regex geri-izlemesine / ReDoS'a lineer-zaman cevabi olmasinin
 * sebebidir (M12.2 Bolum 8, M12.3a Bolum 8). */
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

static void build_lps(const char *pat, size_t m, size_t *lps) {
    lps[0] = 0;
    size_t len = 0, i = 1;
    while (i < m) {
        if (pat[i] == pat[len]) {
            lps[i++] = ++len;
        } else if (len > 0) {
            len = lps[len - 1];          /* geri dus, i'yi ilerletme */
        } else {
            lps[i++] = 0;
        }
    }
}

/* Ilk eslesme index'i, ya da (size_t)-1. Karakter karsilastirmalarini sayar. */
static size_t kmp_search(const char *text, const char *pat, unsigned long *cmps) {
    size_t n = strlen(text), m = strlen(pat);
    if (m == 0) return 0;
    size_t *lps = malloc(m * sizeof *lps);
    if (!lps) return (size_t)-1;
    build_lps(pat, m, lps);

    size_t i = 0, j = 0, result = (size_t)-1;
    while (i < n) {
        (*cmps)++;
        if (text[i] == pat[j]) {
            i++; j++;
            if (j == m) { result = i - m; break; }
        } else if (j > 0) {
            j = lps[j - 1];              /* deseni kaydir; metin index'i i kalir */
        } else {
            i++;
        }
    }
    free(lps);
    return result;
}

int main(void) {
    const char *pat = "ababaca";
    size_t m = strlen(pat);
    size_t lps[8];
    build_lps(pat, m, lps);
    printf("LPS('%s') =", pat);
    for (size_t k = 0; k < m; k++) printf(" %zu", lps[k]);
    putchar('\n');

    unsigned long c = 0;
    size_t p = kmp_search("abababacaba", pat, &c);
    printf("find '%s': %s (cmps=%lu)", pat, p == (size_t)-1 ? "absent" : "found", c);
    if (p != (size_t)-1) printf(" at index %zu", p);
    putchar('\n');

    /* naive_match'i patlatan ayni saldirgan girdi - KMP lineer kalir */
    char text[41];
    memset(text, 'a', 40);
    text[40] = '\0';
    char ap[12];
    memset(ap, 'a', 10);
    ap[10] = 'b';
    ap[11] = '\0';
    unsigned long c2 = 0;
    size_t p2 = kmp_search(text, ap, &c2);
    printf("adversarial (a^40 / a^10 b): %s, cmps=%lu (vs naive ~n*m)\n",
           p2 == (size_t)-1 ? "no match" : "match", c2);
    return 0;
}
