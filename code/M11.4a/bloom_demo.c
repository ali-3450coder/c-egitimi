/* bloom_demo.c - Bloom filtresinin iki garantisini gosterir: eklenen her
 * anahtar mevcut olarak raporlanir (YANLIS NEGATIF YOK) ve hic eklenmemis bazi
 * anahtarlar olculebilir bir oranda yanlislikla mevcut raporlanir (yanlis
 * pozitif). M11.4a Bolum 5/Bolum 9. */
#include <stdio.h>
#include "bloom.h"

int main(void)
{
    struct bloom *b = bloom_new(1024, 3);          /* 1024 bit, k=3 */
    if (b == NULL) {
        return 1;
    }

    char key[16];
    /* 100 uye ekle */
    for (int i = 0; i < 100; i++) {
        snprintf(key, sizeof key, "word%d", i);
        bloom_add(b, key);
    }

    /* yanlis negatif yok: eklenen her anahtar mevcut cikmali */
    int missing = 0;
    for (int i = 0; i < 100; i++) {
        snprintf(key, sizeof key, "word%d", i);
        if (!bloom_maybe(b, key)) {
            missing++;
        }
    }

    /* yanlis pozitif: hic eklenmemis 1000 anahtari sorgula */
    int fp = 0;
    for (int i = 0; i < 1000; i++) {
        snprintf(key, sizeof key, "absent%d", i);
        if (bloom_maybe(b, key)) {
            fp++;
        }
    }

    printf("bits set: %zu / 1024\n", bloom_bits_set(b));
    printf("false negatives among 100 members: %d (must be 0)\n", missing);
    printf("false positives among 1000 non-members: %d (~%.1f%%)\n",
           fp, (double)fp / 1000.0 * 100.0);

    bloom_free(b);
    return 0;
}
