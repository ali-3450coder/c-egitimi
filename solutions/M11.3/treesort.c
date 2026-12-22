/* treesort.c — M11.3 Bolum 6 Sv4: AGAC SIRALAMASI (tree sort). Her anahtari bir
 * BST'ye ekle, sonra bir in-order gezinti yap - anahtarlar sirali cikar.
 * Ortalama O(n log n) (dengeli veride her insert O(log n)); zaten-sirali girdide
 * en kotu durum O(n^2) (dejenere BST, bst_degenerate.c) - pratikte bu yuzden
 * dengeli bir agac ya da adanmis bir siralama (M12) tercih edilir. M12
 * siralamasina kopru. bst.c'ye baglanir. M11.3 Bolum 6. */
#include <stdio.h>
#include "../../code/M11.3/bst.h"

struct collector {
    int   *out;
    size_t n;
};

static void collect(int key, void *ctx)
{
    struct collector *c = ctx;
    c->out[c->n++] = key;
}

int main(void)
{
    int input[] = { 5, 2, 8, 1, 9, 3, 7, 4, 6 };
    size_t n = sizeof input / sizeof input[0];

    struct bst t;
    bst_init(&t);
    for (size_t i = 0; i < n; i++) {
        bst_insert(&t, input[i]);
    }

    int sorted[9];
    struct collector c = { sorted, 0 };
    bst_inorder(&t, collect, &c);              /* in-order = artan */

    printf("input :");
    for (size_t i = 0; i < n; i++) {
        printf(" %d", input[i]);
    }
    printf("\nsorted:");
    for (size_t i = 0; i < c.n; i++) {
        printf(" %d", sorted[i]);
    }
    putchar('\n');

    bst_free(&t);
    return 0;
}
