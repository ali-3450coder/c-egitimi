/* list.h - bir doubly-linked list, ki ayni zamanda bir DEQUE'tir: HER IKI ucta
 * O(1) insert/remove. Her node bir deger arti prev/next baglantilari tasir
 * (M08 kendine-referansli struct). Liste node'larinin sahibidir (eleman basina
 * bir malloc). M11.1 Bolum 3/Bolum 5. */
#ifndef M11_1_LIST_H
#define M11_1_LIST_H

#include <stdbool.h>
#include <stddef.h>

typedef int list_val;

struct list_node {
    list_val          value;
    struct list_node *prev;
    struct list_node *next;
};

struct list {
    struct list_node *head;
    struct list_node *tail;
    size_t            len;
};

void   list_init(struct list *l);
bool   list_push_front(struct list *l, list_val v);   /* OOM'da false */
bool   list_push_back(struct list *l, list_val v);    /* OOM'da false */
bool   list_pop_front(struct list *l, list_val *out); /* bossa false */
bool   list_pop_back(struct list *l, list_val *out);  /* bossa false */
bool   list_remove(struct list *l, list_val v);       /* ilk eslesmeyi kaldir */
size_t list_len(const struct list *l);
void   list_free(struct list *l);

#endif /* M11_1_LIST_H */
