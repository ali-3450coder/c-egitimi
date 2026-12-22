/* skiplist_demo.c - sirasiz ekle; liste SIRALI kalir (in-order gezinme) ve
 * beklenen O(log n) aramaya sahip olur; bu, rotasyonlarla degil rastgele
 * seviyelerle saglanir. M11.4a Bolum 5. */
#include <stdio.h>
#include "skiplist.h"

static void print_key(int key, void *ctx)
{
    (void)ctx;
    printf(" %d", key);
}

int main(void)
{
    struct skiplist *sl = sl_new();
    if (sl == NULL) {
        return 1;
    }

    int keys[] = { 3, 6, 7, 9, 12, 19, 17, 26, 21, 25 };
    for (size_t i = 0; i < sizeof keys / sizeof keys[0]; i++) {
        sl_insert(sl, keys[i]);
    }
    printf("len=%zu, max level=%d\n", sl_len(sl), sl_level(sl));
    printf("inorder (sorted):");
    sl_inorder(sl, print_key, NULL);
    putchar('\n');

    printf("contains 19: %s, contains 20: %s\n",
           sl_contains(sl, 19) ? "yes" : "no",
           sl_contains(sl, 20) ? "yes" : "no");

    sl_delete(sl, 9);
    printf("after delete 9 (len=%zu):", sl_len(sl));
    sl_inorder(sl, print_key, NULL);
    putchar('\n');

    sl_free(sl);
    return 0;
}
