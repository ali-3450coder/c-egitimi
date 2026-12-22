/* rbtree_demo.c — anahtarlari ekle (sirali bir dizi dahil, BST'nin en kotu
 * durumu) ve Red-Black degismezliklerinin hala gecerli oldugunu, in-order'in
 * sirali oldugunu ve black-height'in kucuk kaldigini teyit et. M11.3 Bolum 5. */
#include <stdio.h>
#include "rbtree.h"

static void print_key(int key, void *ctx)
{
    (void)ctx;
    printf(" %d", key);
}

int main(void)
{
    struct rbtree t;
    rb_init(&t);

    int keys[] = { 10, 20, 30, 40, 50, 60, 70, 80, 90, 100 };  /* sirali: BST en kotu durum */
    for (size_t i = 0; i < sizeof keys / sizeof keys[0]; i++) {
        rb_insert(&t, keys[i]);
    }

    printf("inserted 10 sorted keys, len=%zu\n", rb_len(&t));
    printf("invariants valid: %s\n", rb_valid(&t) ? "yes" : "no");
    printf("black-height: %d (height stays O(log n))\n", rb_black_height(&t));
    printf("inorder (sorted):");
    rb_inorder(&t, print_key, NULL);
    putchar('\n');
    printf("contains 70: %s, contains 75: %s\n",
           rb_contains(&t, 70) ? "yes" : "no",
           rb_contains(&t, 75) ? "yes" : "no");

    rb_free(&t);
    return 0;
}
