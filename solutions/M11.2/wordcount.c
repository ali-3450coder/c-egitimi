/* wordcount.c — M11.2 Bolum 11 mini-proje: zincirleme hash tablosuyla kelime
 * frekanslarini say. Kanonik hash-tablosu uygulamasi: bir akis (stream)
 * uzerinde ortalama O(1) "bu kelimeyi gordum mu, kac kez?". htable.c'ye
 * baglanir (link). M11.2 Bolum 11. */
#include <stdio.h>
#include <ctype.h>
#include "../../code/M11.2/htable.h"

int main(void)
{
    const char *text = "the quick brown fox the lazy dog the fox jumps";
    struct htable *h = ht_new();
    if (h == NULL) {
        return 1;
    }

    char   word[64];
    size_t wl = 0;
    for (const char *p = text; ; p++) {
        if (isalpha((unsigned char)*p)) {
            if (wl < sizeof word - 1) {
                word[wl++] = (char)tolower((unsigned char)*p);
            }
        } else {
            if (wl > 0) {
                word[wl] = '\0';
                int c = 0;
                ht_get(h, word, &c);          /* su anki sayi (yeniyse 0) */
                ht_set(h, word, c + 1);       /* artir */
                wl = 0;
            }
            if (*p == '\0') {
                break;
            }
        }
    }

    const char *q[] = { "the", "fox", "dog", "quick" };
    for (size_t i = 0; i < 4; i++) {
        int v = 0;
        ht_get(h, q[i], &v);
        printf("%-6s %d\n", q[i], v);
    }
    printf("distinct words: %zu\n", ht_len(h));

    ht_free(h);
    return 0;
}
