/* naive_match.c - NAIF: kaba-kuvvet alt-dizi aramasi, O(n*m).
 * n-m+1 hizalamanin her birinde m'ye kadar karakter karsilastirir. Dusman
 * girdide, ornegin metin "aaaa...a" ile desen "aaa...ab", neredeyse her hizalama
 * son karakterde basarisiz olmadan once tum deseni tarar - ~n*m
 * karsilastirma. KMP, Rabin-Karp ve Boyer-Moore'un her birinin duzelttigi
 * patlamayi ortaya koymak icin karsilastirmalari sayiyoruz. */
#include <stdio.h>
#include <string.h>

/* Ilk eslesme indeksi, yoksa (size_t)-1. Karakter karsilastirmalarini sayar. */
static size_t naive_search(const char *text, const char *pat, unsigned long *cmps) {
    size_t n = strlen(text), m = strlen(pat);
    if (m == 0) return 0;
    for (size_t i = 0; i + m <= n; i++) {
        size_t j = 0;
        while (j < m) {
            (*cmps)++;
            if (text[i + j] != pat[j]) break;
            j++;
        }
        if (j == m) return i;
    }
    return (size_t)-1;
}

int main(void) {
    unsigned long c1 = 0;
    size_t p = naive_search("the quick brown fox", "brown", &c1);
    printf("find 'brown': %s at %zu (cmps=%lu)\n",
           p == (size_t)-1 ? "absent" : "found", p, c1);

    /* dusman: metin = a^40, desen = a^10 b (asla eslesmez, en kotu durum) */
    char text[41];
    memset(text, 'a', 40);
    text[40] = '\0';
    char pat[12];
    memset(pat, 'a', 10);
    pat[10] = 'b';
    pat[11] = '\0';
    unsigned long c2 = 0;
    size_t p2 = naive_search(text, pat, &c2);
    printf("adversarial (text a^40, pat a^10 b): %s, cmps=%lu (~n*m)\n",
           p2 == (size_t)-1 ? "no match" : "match", c2);
    return 0;
}
