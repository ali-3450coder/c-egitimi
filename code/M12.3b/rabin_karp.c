/* rabin_karp.c - RABIN-KARP yuvarlanan-hash alt-dizi aramasi (M11.2 koprusu).
 * Deseni ve metnin her m-uzunluklu penceresini hash'le; bir pencere ancak
 * hash'ler uyusursa eslesebilir. YUVARLANAN hash her kaydirmada O(1) guncellenir -
 * bastaki byte'in katkisini dus, yeni sondaki byte'i kat - O(n+m) ORTALAMA
 * zaman verir. Kritik olarak bir hash isabetini memcmp ile DOGRULARIZ, cunku farkli
 * diziler ayni hash'i paylasabilir ("sahte isabet"). O kontrolu atlamak gercek bir
 * hatadir (rabin_karp_collision_naive.c, Bolum 8). */
#include <stdio.h>
#include <string.h>

#define BASE 256u
#define MOD  1000000007u          /* buyuk asal: sahte isabetler nadir */

/* Ilk eslesme indeksi, yoksa (size_t)-1. */
static size_t rk_search(const char *text, const char *pat) {
    size_t n = strlen(text), m = strlen(pat);
    if (m == 0) return 0;
    if (m > n) return (size_t)-1;

    unsigned long ph = 0, th = 0, high = 1;
    for (size_t i = 0; i < m; i++) {
        ph = (ph * BASE + (unsigned char)pat[i]) % MOD;
        th = (th * BASE + (unsigned char)text[i]) % MOD;
    }
    for (size_t i = 0; i < m - 1; i++) high = (high * BASE) % MOD;  /* BASE^(m-1) */

    for (size_t i = 0;; i++) {
        if (ph == th && memcmp(text + i, pat, m) == 0) return i;    /* VERIFY hit */
        if (i + m >= n) break;
        /* roll: remove text[i], append text[i+m] */
        th = (th + MOD - (high * (unsigned char)text[i]) % MOD) % MOD;
        th = (th * BASE + (unsigned char)text[i + m]) % MOD;
    }
    return (size_t)-1;
}

int main(void) {
    size_t p = rk_search("the quick brown fox jumps", "brown");
    printf("rabin-karp 'brown': %s", p == (size_t)-1 ? "absent\n" : "");
    if (p != (size_t)-1) printf("found at %zu\n", p);

    size_t q = rk_search("abracadabra", "cad");
    printf("rabin-karp 'cad': %s at %zu\n", q == (size_t)-1 ? "absent" : "found", q);

    size_t r = rk_search("abracadabra", "xyz");
    printf("rabin-karp 'xyz': %s\n", r == (size_t)-1 ? "absent (correct)" : "found");
    return 0;
}
