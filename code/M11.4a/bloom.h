/* bloom.h - bir Bloom filtresi: kucuk bir bit dizisinde olasiliksal KUME
 * uyelik testi. add(x) k biti set eder; maybe(x) o k biti kontrol eder.
 * Garanti: YANLIS NEGATIF YOK (x eklendiyse maybe(x) her zaman true), ama
 * YANLIS POZITIF mumkun (hic eklenmemis bir x icin maybe(x) true olabilir).
 * Kucuk bir hata oranini devasa yer tasarrufu ile takas eder - pahali bir
 * aramadan (DB/CDN/cache) once ucuz bir on-filtre olarak kullanilir. Opaque
 * tip. M11.4a Bolum 3/Bolum 5. */
#ifndef M11_4A_BLOOM_H
#define M11_4A_BLOOM_H

#include <stdbool.h>
#include <stddef.h>

struct bloom;                         /* opaque */

struct bloom *bloom_new(size_t nbits, int k);   /* k adet hash fonksiyonu */
void          bloom_free(struct bloom *b);
void          bloom_add(struct bloom *b, const char *key);
bool          bloom_maybe(const struct bloom *b, const char *key); /* false = kesinlikle yok */
size_t        bloom_bits_set(const struct bloom *b);              /* doluluk, FP tahmini icin */

#endif /* M11_4A_BLOOM_H */
