/* htable_oa.h — zincirleme yerine ACIK ADRESLEME (linear probing) kullanan bir
 * hash tablosu: tum girdiler TEK duz bir dizide yasar; carpismada sonraki slot'u
 * yoklariz. Girdi-basi dugum yok -> daha iyi cache yerelligi, ama silmeler yoklama
 * zincirlerinin kirilmamasi icin bir MEZAR TASI (tombstone) isareti gerektirir.
 * Opaque tip. M11.2 Bolum 3/Bolum 5. */
#ifndef M11_2_HTABLE_OA_H
#define M11_2_HTABLE_OA_H

#include <stdbool.h>
#include <stddef.h>

struct oht;                          /* opaque */

struct oht *oht_new(void);
void        oht_free(struct oht *t);
bool        oht_set(struct oht *t, const char *key, int value);
bool        oht_get(const struct oht *t, const char *key, int *out);
bool        oht_remove(struct oht *t, const char *key);
size_t      oht_len(const struct oht *t);

#endif /* M11_2_HTABLE_OA_H */
