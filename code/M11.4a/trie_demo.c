/* trie_demo.c - ortak prefix paylasan kelimeleri ekle, ardindan tam-arama ve
 * prefix-sayimi yap. M11.4a Bolum 5. */
#include <stdio.h>
#include "trie.h"

int main(void)
{
    struct trie *t = trie_new();
    if (t == NULL) {
        return 1;
    }

    const char *words[] = { "tea", "ted", "ten", "to", "ton", "cat" };
    for (size_t i = 0; i < sizeof words / sizeof words[0]; i++) {
        trie_insert(t, words[i]);
    }
    printf("inserted %zu words\n", trie_count(t));

    printf("search 'ten': %s\n", trie_search(t, "ten") ? "yes" : "no");
    printf("search 'te' : %s (prefix, not a stored word)\n",
           trie_search(t, "te") ? "yes" : "no");

    printf("prefix 'te' count = %zu\n", trie_prefix_count(t, "te")); /* tea,ted,ten */
    printf("prefix 't'  count = %zu\n", trie_prefix_count(t, "t"));  /* tea,ted,ten,to,ton */
    printf("prefix 'to' count = %zu\n", trie_prefix_count(t, "to")); /* to,ton */

    trie_free(t);
    return 0;
}
