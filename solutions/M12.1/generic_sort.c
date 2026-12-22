/* generic_sort.c — M12.1 Bolum 6 Sv4: TIP-BAGIMSIZ bir siralama.
 *
 * Tum modulun odulu: herhangi bir tipi siralayan TEK bir siralama rutini,
 * stdlib qsort'un bicimi. M04'u (bir karsilastirici fonksiyon isaretcisi) M08/
 * M07 ile birlestirir (bayt-duzeyi bellek: bir eleman yalnizca base+i*size'da
 * `size` bayttir). Burada ekleme siralamasi kullaniriz cunku kisadir, yerinde-
 * dir ve - qsort'un aksine - KARARLIDIR; bu, demonun esit anahtarlarin girdi
 * sirasini korudugunu gostermesini saglar. Takaslar ham baytlari bir scratch
 * tampon uzerinden tasir (aliasing/type-pun UB yok, M08 Bolum ..). Ayni cagri
 * int'leri ve struct'lari siralar.
 *
 * Build: gcc -std=c17 -Wall -Wextra -Werror -Wpedantic -Wshadow -Wconversion
 *            generic_sort.c -o generic_sort
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef int (*cmp_fn)(const void *, const void *);

/* base'deki `size` baytlik n eleman uzerinde kararli, yerinde ekleme siralamasi. */
int generic_sort(void *base, size_t n, size_t size, cmp_fn cmp) {
    char *a = base;
    char *key = malloc(size);          /* tek-elemanlik scratch */
    if (!key) return -1;               /* OOM'u yay (production) */

    for (size_t i = 1; i < n; i++) {
        memcpy(key, a + i * size, size);
        size_t j = i;
        /* key'den buyuk elemanlari bir slot saga kaydir */
        while (j > 0 && cmp(a + (j - 1) * size, key) > 0) {
            memcpy(a + j * size, a + (j - 1) * size, size);
            j--;
        }
        memcpy(a + j * size, key, size);
    }
    free(key);
    return 0;
}

/* ---- karsilastiricilar ---- */
static int cmp_int(const void *pa, const void *pb) {
    int a = *(const int *)pa, b = *(const int *)pb;
    return (a > b) - (a < b);
}

struct person { const char *name; int age; };

static int cmp_age(const void *pa, const void *pb) {
    const struct person *a = pa, *b = pb;
    return (a->age > b->age) - (a->age < b->age);
}

int main(void) {
    int nums[] = {5, 2, 8, 1, 9, 3};
    size_t ni = sizeof nums / sizeof nums[0];
    generic_sort(nums, ni, sizeof nums[0], cmp_int);
    printf("ints: ");
    for (size_t i = 0; i < ni; i++) printf("%d ", nums[i]);
    putchar('\n');

    /* Iki kisi 30 yasini paylasir; kararli siralama Ada'yi Linus'tan once tutar. */
    struct person people[] = {
        {"Grace", 45}, {"Ada", 30}, {"Linus", 30}, {"Dennis", 41},
    };
    size_t np = sizeof people / sizeof people[0];
    generic_sort(people, np, sizeof people[0], cmp_age);
    printf("people by age (stable):\n");
    for (size_t i = 0; i < np; i++)
        printf("  %-7s %d\n", people[i].name, people[i].age);
    return 0;
}
