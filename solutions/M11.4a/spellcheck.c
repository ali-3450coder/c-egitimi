/* spellcheck.c - M11.4a Bolum 6 Sv4: hizli bir yazim-denetimi on-filtresi olarak
 * Bloom filtresi. Bir sozlugu filtreye yukle; her girdi kelimesi icin,
 * bloom_maybe()==false demek KESINLIKLE sozlukte degil demektir -> kesin bir
 * yazim hatasi (yanlis negatif yok). bloom_maybe()==true "muhtemelen bir kelime"
 * demektir (nadir bir yanlis pozitif sizabilir, bu yuzden gercek bir denetleyici
 * tam sozluge karsi dogrulama yapardi). bloom.c ile linklenir.
 * M11.4a Bolum 6. */
#include <stdio.h>
#include "../../code/M11.4a/bloom.h"

int main(void)
{
    struct bloom *dict = bloom_new(4096, 4);
    if (dict == NULL) {
        return 1;
    }
    const char *words[] = {
        "the", "quick", "brown", "fox", "jumps", "over", "lazy", "dog"
    };
    for (size_t i = 0; i < sizeof words / sizeof words[0]; i++) {
        bloom_add(dict, words[i]);
    }

    /* gercek kelimeler ve yazim hatalarinin karisimi */
    const char *input[] = { "the", "quikc", "fox", "lazi", "dog", "jmps" };
    for (size_t i = 0; i < sizeof input / sizeof input[0]; i++) {
        bool maybe = bloom_maybe(dict, input[i]);
        printf("%-8s -> %s\n", input[i],
               maybe ? "ok (probably in dict)" : "MISSPELLED (definitely not)");
    }

    bloom_free(dict);
    return 0;
}
