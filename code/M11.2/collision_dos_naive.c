/* collision_dos_naive.c — NAIF / GUVENLIK. Bir hash tablosu YALNIZCA anahtarlar
 * kovalara dagildiginda O(1)'dir. (Seed'siz) hash'i bilen bir saldirgan,
 * TAMAMI tek bir kovaya dusen anahtarlari kaba kuvvetle uretebilir; o zaman her
 * arama tum zinciri gezer -> islem basi O(n), toplamda O(n^2) = hizmet reddi
 * ("hash flooding"). Burada tumu kova 0'a hash'lenen N anahtar uretip N aramayi
 * suresini olceriz, N dagilmis anahtara karsi. Cozum surec-basi rastgele bir
 * SEED'dir (seeded_hash.c). M11.2 Bolum 8.
 * (Sabit CAP, resize yok - ve dikkat: resize YARDIM ETMEZ, cunku saldirgan yeni
 *  boyut icin carpisan anahtarlari yeniden hesaplar.) */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include <time.h>

#define CAP 1024

struct node { char *key; struct node *next; };

static uint32_t fnv1a(const char *s)
{
    uint32_t h = 2166136261u;
    for (; *s != '\0'; s++) {
        h ^= (uint32_t)(unsigned char)*s;
        h *= 16777619u;
    }
    return h;
}

static char *dup_str(const char *s)
{
    size_t n = strlen(s) + 1;
    char *p = malloc(n);
    if (p != NULL) {
        memcpy(p, s, n);
    }
    return p;
}

/* olcum icin ufak sabit-boyutlu zincirli set (insert + contains) */
static void set_insert(struct node **buckets, const char *key)
{
    size_t b = fnv1a(key) % CAP;
    struct node *n = malloc(sizeof *n);
    if (n == NULL) {
        return;
    }
    n->key = dup_str(key);
    n->next = buckets[b];
    buckets[b] = n;
}
static int set_contains(struct node **buckets, const char *key)
{
    size_t b = fnv1a(key) % CAP;
    for (struct node *n = buckets[b]; n != NULL; n = n->next) {
        if (strcmp(n->key, key) == 0) {
            return 1;
        }
    }
    return 0;
}
static void set_free(struct node **buckets)
{
    for (size_t i = 0; i < CAP; i++) {
        struct node *n = buckets[i];
        while (n != NULL) {
            struct node *nx = n->next;
            free(n->key);
            free(n);
            n = nx;
        }
    }
}

int main(void)
{
    enum { N = 2000 };
    char (*adv)[24] = malloc((size_t)N * sizeof *adv);   /* saldirgan: tumu kova 0 */
    char (*spr)[24] = malloc((size_t)N * sizeof *spr);   /* dagilmis: farkli kovalar */
    if (adv == NULL || spr == NULL) {
        perror("malloc");
        return 1;
    }

    /* fnv1a % CAP == 0 olan N anahtari kaba kuvvetle bul (saldirganin cevrimdisi isi) */
    int found = 0;
    for (long c = 0; found < N; c++) {
        char cand[24];
        snprintf(cand, sizeof cand, "evil%ld", c);
        if (fnv1a(cand) % CAP == 0) {
            memcpy(adv[found], cand, sizeof cand);
            found++;
        }
    }
    for (int i = 0; i < N; i++) {
        snprintf(spr[i], sizeof spr[i], "ok%d", i);
    }

    struct node **bA = calloc(CAP, sizeof *bA);
    struct node **bS = calloc(CAP, sizeof *bS);
    if (bA == NULL || bS == NULL) {
        return 1;
    }
    for (int i = 0; i < N; i++) {
        set_insert(bA, adv[i]);
        set_insert(bS, spr[i]);
    }

    volatile int sink = 0;
    clock_t t0 = clock();
    for (int i = 0; i < N; i++) {
        sink += set_contains(bA, adv[i]);   /* her biri N-uzunlukta zinciri gezer */
    }
    clock_t t1 = clock();
    for (int i = 0; i < N; i++) {
        sink += set_contains(bS, spr[i]);   /* her biri ~1-uzunlukta zinciri gezer */
    }
    clock_t t2 = clock();
    (void)sink;

    double ta = (double)(t1 - t0) / CLOCKS_PER_SEC;
    double ts = (double)(t2 - t1) / CLOCKS_PER_SEC;
    printf("adversarial (all 1 bucket): %.4fs\n", ta);
    printf("spread      (N buckets)   : %.4fs\n", ts);
    printf("slowdown = %.0fx  (O(n) vs O(1): collision-DoS)\n",
           ts > 0 ? ta / ts : 0.0);

    set_free(bA);
    set_free(bS);
    free(bA);
    free(bS);
    free(adv);
    free(spr);
    return 0;
}
