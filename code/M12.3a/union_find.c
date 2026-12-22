/* union_find.c — AYRIK-KUME BIRLESIMI demosu. Path compression + union by rank,
 * neredeyse-O(1) amortized find/union verir (ters-Ackermann alpha(n)). Bu,
 * Kruskal'in ihtiyac duydugu "bunlar zaten bagli mi?" primitifidir (kruskal.c).
 * Burada birkac elemani baglar ve olusan bagli bilesenleri sayariz. */
#include "uf.h"
#include <stdio.h>

int main(void) {
    struct uf u;
    if (!uf_init(&u, 10)) return 1;

    uf_union(&u, 0, 1);
    uf_union(&u, 1, 2);          /* {0,1,2} */
    uf_union(&u, 3, 4);          /* {3,4}   */
    uf_union(&u, 5, 6);
    uf_union(&u, 6, 7);          /* {5,6,7} */

    printf("components = %d (expected 5: {0,1,2}{3,4}{5,6,7}{8}{9})\n", uf_count(&u));
    printf("connected(0,2)? %s\n", uf_find(&u, 0) == uf_find(&u, 2) ? "yes" : "no");
    printf("connected(0,3)? %s\n", uf_find(&u, 0) == uf_find(&u, 3) ? "yes" : "no");

    uf_free(&u);
    return 0;
}
