/* ilist.h - M11.1 Bolum 6 Sv4: bir INTRUSIVE doubly-linked list, Linux
 * list_head deseni. Baglanti (struct ilist_node) kullanicinin struct'inin
 * ICINE GOMULUDUR; container_of, cevreleyen struct'i bir baglanti pointer'indan
 * kurtarir (offsetof, M08/M10). Sonuclar: liste HICBIR SEY ayirmaz (node basina
 * malloc yok, void* yok), tek bir nesne birden fazla listede olabilir ve remove
 * yalnizca node verildiginde O(1)'dir. Dairesel, sentinel-basli.
 * (include/linux/list.h'yi temsil eder.) M11.1 Bolum 5/Bolum 10. */
#ifndef M11_1_ILIST_H
#define M11_1_ILIST_H

#include <stddef.h>

struct ilist_node {
    struct ilist_node *prev;
    struct ilist_node *next;
};

static inline void ilist_init(struct ilist_node *head)
{
    head->prev = head;
    head->next = head;                       /* bos: kendini gosterir */
}

static inline void ilist_add_tail(struct ilist_node *head, struct ilist_node *n)
{
    n->prev = head->prev;
    n->next = head;
    head->prev->next = n;
    head->prev = n;
}

static inline void ilist_del(struct ilist_node *n)
{
    n->prev->next = n->next;
    n->next->prev = n->prev;
    n->prev = NULL;
    n->next = NULL;
}

/* icine gomulu bir uye pointer'indan iceren struct'i kurtar */
#define container_of(ptr, type, member) \
    ((type *)((char *)(ptr) - offsetof(type, member)))

/* head->next'ten head'e geri donene kadar node pointer'larinda gezin */
#define ilist_for_each(pos, head) \
    for ((pos) = (head)->next; (pos) != (head); (pos) = (pos)->next)

#endif /* M11_1_ILIST_H */
