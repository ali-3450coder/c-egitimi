/* sort_iface.h — M12.1 siralama/arama demolari icin paylasilan yardimcilar.
 * Bilincli olarak minik tutuldu: her algoritma kendi .c'sinde bir main() ile
 * yasar ve sort_iface.c'ye baglanir. Deterministik LCG (M11.4a Bolum 3 idiomu),
 * her "rastgele" calismayi yeniden-uretilebilir kilar; boylece modulde
 * alintiladigimiz karsilastirma sayilari kararlidir. M12.1. */
#ifndef M12_1_SORT_IFACE_H
#define M12_1_SORT_IFACE_H

#include <stddef.h>
#include <stdbool.h>
#include <stdint.h>

void swap_int(int *a, int *b);
bool is_sorted_int(const int *a, size_t n);   /* artan, kesin-olmayan (<=) */
void print_int_arr(const int *a, size_t n);

/* Deterministik 64-bit LCG. Yeniden-uretilebilir: ayni seed -> ayni dizi. */
typedef struct {
    uint64_t state;
} rng;

void     rng_seed(rng *r, uint64_t seed);
uint64_t rng_next(rng *r);
int      rng_below(rng *r, int bound);    /* [0, bound)'da uniform-ish */
void     fill_random(int *a, size_t n, rng *r, int bound);

#endif /* M12_1_SORT_IFACE_H */
