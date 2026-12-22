/* autocomplete.c - M11.4a Bolum 11 mini-projesi: trie uzerinde prefix autocomplete.
 * Bir prefix yaz, onunla baslayan tum kayitli kelimeleri sirali duzende al
 * (trie_walk_prefix'in a..z DFS'i). Her editor/shell/IDE tamamlamasinin
 * arkasindaki arama-kutusu ozelligi budur. trie.c ile linklenir. M11.4a Bolum 11. */
#include <stdio.h>
#include "../../code/M11.4a/trie.h"

static void suggest(const char *word, void *ctx)
{
    int *n = ctx;
    printf("  %s\n", word);
    (*n)++;
}

static void complete(const struct trie *t, const char *prefix)
{
    int n = 0;
    printf("autocomplete '%s':\n", prefix);
    trie_walk_prefix(t, prefix, suggest, &n);
    printf("  (%d suggestion%s)\n", n, n == 1 ? "" : "s");
}

int main(void)
{
    struct trie *t = trie_new();
    if (t == NULL) {
        return 1;
    }
    const char *dict[] = {
        "cat", "car", "card", "care", "cart", "dog", "do", "done"
    };
    for (size_t i = 0; i < sizeof dict / sizeof dict[0]; i++) {
        trie_insert(t, dict[i]);
    }

    complete(t, "car");        /* car, card, care, cart */
    complete(t, "do");         /* do, dog, done */
    complete(t, "z");          /* hicbiri */

    trie_free(t);
    return 0;
}
