/* htable_demo.c — zincirleme tabloyu calistir: ekle, getir, guncelle, olmayan
 * anahtar aramasi, sil, ve yuk faktorunu asarak tetiklenen bir resize. Resize
 * sonrasi her anahtar hala getirilebilir olmali (rehash dogrulugu). M11.2 Bolum 5. */
#include <stdio.h>
#include "htable.h"

int main(void)
{
    struct htable *h = ht_new();
    if (h == NULL) {
        return 1;
    }

    ht_set(h, "alice", 30);
    ht_set(h, "bob", 25);
    ht_set(h, "carol", 35);

    int v;
    if (ht_get(h, "bob", &v)) {
        printf("bob = %d\n", v);                 /* 25 */
    }
    ht_set(h, "bob", 26);                        /* guncelle */
    if (ht_get(h, "bob", &v)) {
        printf("bob updated = %d\n", v);         /* 26 */
    }
    printf("lookup 'dave': %s\n", ht_get(h, "dave", &v) ? "found" : "absent");

    ht_remove(h, "alice");
    printf("after remove(alice): len=%zu, alice %s\n",
           ht_len(h), ht_get(h, "alice", &v) ? "found" : "absent");

    /* en az bir resize'i zorlayacak kadar ekle */
    char key[16];
    for (int i = 0; i < 10; i++) {
        snprintf(key, sizeof key, "k%d", i);
        ht_set(h, key, i);
    }
    int ok = 1;
    for (int i = 0; i < 10; i++) {
        snprintf(key, sizeof key, "k%d", i);
        if (!ht_get(h, key, &v) || v != i) {
            ok = 0;
        }
    }
    printf("after 10 inserts (resized): len=%zu, all retrievable: %s\n",
           ht_len(h), ok ? "yes" : "no");

    ht_free(h);
    return 0;
}
