/* hashfn.c — IYI bir hash'i ne yapar. FNV-1a her bayti 32-bitlik bir
 * biriktiriciye (accumulator) katlar (once xor, sonra bir asal ile carp);
 * boylece tek baytlik bir degisim tum sonuca yayilir (avalanche) ve anahtarlar
 * dengeli dagilir. Naif bir "bayt toplami" hash'i hic karistirmaz: her anagram
 * carpisir ve benzer anahtarlar birkac kovaya kumelenir -> dejenere O(n)
 * zincirler. Bir ornek kumesini NB kovaya hash'ler ve doluluk dagilimini
 * yazdiririz. M11.2 Bolum 3/Bolum 4. */
#include <stdio.h>
#include <stdint.h>

#define NB 8

static uint32_t fnv1a(const char *s)
{
    uint32_t h = 2166136261u;                 /* FNV offset basis */
    for (; *s != '\0'; s++) {
        h ^= (uint32_t)(unsigned char)*s;
        h *= 16777619u;                       /* FNV prime; unsigned sarma tanimlidir */
    }
    return h;
}

static uint32_t sum_hash(const char *s)
{
    uint32_t h = 0;
    for (; *s != '\0'; s++) {
        h += (uint32_t)(unsigned char)*s;     /* karistirma yok -> anagramlar carpisir */
    }
    return h;
}

static void show(const char *name, uint32_t (*hf)(const char *),
                 char **keys, size_t n)
{
    int bucket[NB] = { 0 };
    for (size_t i = 0; i < n; i++) {
        bucket[hf(keys[i]) % NB]++;
    }
    printf("%-6s buckets:", name);
    for (int b = 0; b < NB; b++) {
        printf(" %d", bucket[b]);
    }
    putchar('\n');
}

int main(void)
{
    /* "abc"in alti anagrami (ayni bayt-toplami) + "xy"nin ikisi */
    char *keys[] = { "abc", "bca", "cab", "acb", "bac", "cba", "xy", "yx" };
    size_t n = sizeof keys / sizeof keys[0];

    show("fnv1a", fnv1a, keys, n);
    show("sum", sum_hash, keys, n);
    printf("(sum: anagrams collide -> clustering; fnv1a: spread)\n");
    return 0;
}
