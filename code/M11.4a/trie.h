/* trie.h - kucuk harf a-z anahtarlari uzerinde bir trie (prefix agaci). Her
 * dugumde harf basina bir cocuk slotu vardir; bir anahtar koktenki bir YOL'dur
 * ve yapi, ortak prefix'e sahip anahtarlar arasinda paylasilir. Bu, prefix
 * sorgularini ("'te' ile baslayan kac kelime var?", autocomplete) dogal ve
 * O(prefix uzunlugu) yapar; ne bir hash table (M11.2, sira/prefix yok) ne de
 * bir BST (M11.3, harf basina O(log n)) bunu bu kadar dogrudan yapar. Opaque
 * tip. M11.4a Bolum 3/Bolum 5. */
#ifndef M11_4A_TRIE_H
#define M11_4A_TRIE_H

#include <stdbool.h>
#include <stddef.h>

struct trie;                          /* opaque */

struct trie *trie_new(void);
void         trie_free(struct trie *t);
bool         trie_insert(struct trie *t, const char *word);   /* false: OOM ya da [a-z] disi */
bool         trie_search(const struct trie *t, const char *word);
size_t       trie_prefix_count(const struct trie *t, const char *prefix);
size_t       trie_count(const struct trie *t);
/* 'prefix' ile baslayan saklanan her kelimeyi sirali olarak ziyaret et */
void         trie_walk_prefix(const struct trie *t, const char *prefix,
                              void (*visit)(const char *word, void *ctx), void *ctx);

#endif /* M11_4A_TRIE_H */
