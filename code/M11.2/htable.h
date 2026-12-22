/* htable.h — string anahtarli, int degerli bir hash tablosu; AYRIK ZINCIRLEME
 * (separate chaining) kullanir (her kova bir bagli listedir, M11.1). Opaque tip
 * (M08): cagiranlar ic yapiyi asla gormez. Yuk faktorunu (load factor) dusuk
 * tutmak icin otomatik yeniden boyutlanir; bu yuzden insert/get/remove bekleneni
 * O(1)'dir. M11.2 Bolum 3/Bolum 5. */
#ifndef M11_2_HTABLE_H
#define M11_2_HTABLE_H

#include <stdbool.h>
#include <stddef.h>

struct htable;                       /* opaque */

struct htable *ht_new(void);
void           ht_free(struct htable *h);
bool           ht_set(struct htable *h, const char *key, int value);    /* ekle/guncelle; OOM'da false */
bool           ht_get(const struct htable *h, const char *key, int *out); /* yoksa false */
bool           ht_remove(struct htable *h, const char *key);            /* yoksa false */
size_t         ht_len(const struct htable *h);

#endif /* M11_2_HTABLE_H */
