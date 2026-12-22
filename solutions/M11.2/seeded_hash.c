/* seeded_hash.c — M11.2 Bolum 8/Sv4: collision-DoS azaltimi (mitigation).
 * Hash'e surec-basi rastgele bir SEED karistirmak, saldirganin carpisan
 * anahtarlari onceden hesaplayamamasi demektir - seed'i bilmezler. seed=0
 * altinda TAMAMI tek bir kovaya carpisan bir anahtar kumesi uretir, sonra AYNI
 * anahtarlari farkli bir seed ile yeniden hash'ler ve uretilen carpismalarin
 * bozuldugunu goreriz. NOT: FNV'nin basis'ine bir seed XOR'lamak ZAYIF bir
 * seeding'dir (sonuc hala dengesizdir, sayilar bunu gosterir) - yalnizca
 * prensibi kanitlar. Gercek kutuphaneler (Python 3.3+, Rust, ...) 2011
 * hash-flooding dalgasindan sonra duzgun bir anahtarli hash (SipHash) kullanir;
 * production cozumu odur. M11.2 Bolum 8. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>

#define NB 16
#define N  64

static uint32_t fnv1a_seeded(const char *s, uint32_t seed)
{
    uint32_t h = 2166136261u ^ seed;          /* seed basis'i bozar (perturb) */
    for (; *s != '\0'; s++) {
        h ^= (uint32_t)(unsigned char)*s;
        h *= 16777619u;
    }
    return h;
}

static size_t max_bucket(char keys[][24], uint32_t seed)
{
    int bucket[NB] = { 0 };
    for (int i = 0; i < N; i++) {
        bucket[fnv1a_seeded(keys[i], seed) % NB]++;
    }
    int mx = 0;
    for (int b = 0; b < NB; b++) {
        if (bucket[b] > mx) {
            mx = bucket[b];
        }
    }
    return (size_t)mx;
}

int main(void)
{
    static char keys[N][24];

    /* saldirgan, BILINEN seed=0 altinda tumu kova 0'a hash'lenen N anahtar uretir */
    int found = 0;
    for (long c = 0; found < N; c++) {
        char cand[24];
        snprintf(cand, sizeof cand, "evil%ld", c);
        if (fnv1a_seeded(cand, 0u) % NB == 0) {
            memcpy(keys[found], cand, sizeof cand);
            found++;
        }
    }

    printf("same %d crafted keys over NB=%d buckets:\n", N, NB);
    printf("  seed=0 (predictable): max bucket = %zu  (all collide -> O(n) lookups)\n",
           max_bucket(keys, 0u));
    printf("  seed=0x9e3779b9     : max bucket = %zu  (seed-0 collisions BROKEN)\n",
           max_bucket(keys, 0x9e3779b9u));
    printf("=> a per-process random seed defeats the attacker's PRECOMPUTED keys;\n");
    printf("   FNV-XOR-seed is weak though (still uneven) -> real fix is SipHash\n");
    return 0;
}
