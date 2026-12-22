/* btree_demo.c - 1..20'yi SIRALI duzende ekle (BST'nin en kotu durumu, M11.3);
 * B-tree, dugum bolme sayesinde kisa ve dengeli kalir; in-order gezinme
 * siralidir. M11.4b Bolum 5. */
#include <stdio.h>
#include "btree.h"

static void print_key(int key, void *ctx)
{
    (void)ctx;
    printf(" %d", key);
}

int main(void)
{
    struct btree *t = bt_new();
    if (t == NULL) {
        return 1;
    }

    for (int i = 1; i <= 20; i++) {       /* sirali eklemeler */
        bt_insert(t, i);
    }
    printf("inserted 1..20: len=%zu height=%d (min degree t=3; a BST would be 20 deep)\n",
           bt_len(t), bt_height(t));

    printf("search 13: %s, search 21: %s\n",
           bt_search(t, 13) ? "yes" : "no",
           bt_search(t, 21) ? "yes" : "no");

    printf("inorder (sorted):");
    bt_inorder(t, print_key, NULL);
    putchar('\n');

    bt_free(t);
    return 0;
}
