/* boyer_moore.c — BOYER-MOORE alt-dizi aramasi (bad-character sezgiseli).
 * Her hizalamada deseni SAGDAN sola karsilastir. Bir uyusmazlikta, deseni,
 * suclu metin karakterini desendeki SON gorunumuyle hizalayacak sekilde kaydir
 * (ya da yoksa tamamen otesine). Buyuk bir alfabe uzerinde uzun desenlerle bu,
 * adim basi cok sayida karakter atlar - pratikte ALT-LINEER (n'den az
 * karsilastirma). grep ve benzerleri bunun bir varyantini kullanir. */
#include <stdio.h>
#include <string.h>

#define ALPHABET 256

/* Ilk eslesme index'i, ya da (size_t)-1. Karakter karsilastirmalarini sayar. */
static size_t bm_search(const char *text, const char *pat, unsigned long *cmps) {
    size_t n = strlen(text), m = strlen(pat);
    if (m == 0) return 0;
    if (m > n) return (size_t)-1;

    int last[ALPHABET];                          /* last[c] = c'nin pat'taki son index'i */
    for (size_t c = 0; c < ALPHABET; c++) last[c] = -1;
    for (size_t j = 0; j < m; j++) last[(unsigned char)pat[j]] = (int)j;

    size_t i = 0;                                /* desen basi text[i]'de hizali */
    while (i + m <= n) {
        size_t j = m;
        while (j > 0) {                          /* sagdan sola karsilastir */
            (*cmps)++;
            if (text[i + j - 1] != pat[j - 1]) break;
            j--;
        }
        if (j == 0) return i;                    /* tum desen eslesti */
        int badpos = last[(unsigned char)text[i + j - 1]];
        long shift = (long)(j - 1) - (long)badpos;  /* badchar'i hizala; -1 => otesine kaydir */
        if (shift < 1) shift = 1;
        i += (size_t)shift;
    }
    return (size_t)-1;
}

int main(void) {
    unsigned long c1 = 0;
    size_t p = bm_search("here is a simple example", "example", &c1);
    printf("BM 'example': %s (cmps=%lu)", p == (size_t)-1 ? "absent" : "found", c1);
    if (p != (size_t)-1) printf(" at %zu", p);
    putchar('\n');

    /* iyi durum: desen karakterleri metinde nadir -> buyuk atlamalar, alt-lineer karsilastirma */
    const char *t = "xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxKEY";   /* 30 'x' sonra KEY */
    unsigned long c2 = 0;
    size_t q = bm_search(t, "KEY", &c2);
    printf("BM 'KEY' in %zu-char text: found at %zu, cmps=%lu (< text length via skips)\n",
           strlen(t), q, c2);
    return 0;
}
