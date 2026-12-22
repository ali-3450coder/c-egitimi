/* list.c - doubly-linked list implementasyonu. Her kose durumu (bos liste, tek
 * eleman, head/tail guncellemeleri) ele alinir, boylece prev/next
 * degismezleri her islemden sonra korunur. M11.1 Bolum 5. */
#include "list.h"
#include <stdlib.h>

void list_init(struct list *l)
{
    l->head = NULL;
    l->tail = NULL;
    l->len  = 0;
}

static struct list_node *node_new(list_val v)
{
    struct list_node *n = malloc(sizeof *n);
    if (n != NULL) {
        n->value = v;
        n->prev = NULL;
        n->next = NULL;
    }
    return n;
}

bool list_push_front(struct list *l, list_val v)
{
    struct list_node *n = node_new(v);
    if (n == NULL) {
        return false;
    }
    n->next = l->head;
    if (l->head != NULL) {
        l->head->prev = n;
    } else {
        l->tail = n;            /* ilk eleman: head ve tail aynidir */
    }
    l->head = n;
    l->len++;
    return true;
}

bool list_push_back(struct list *l, list_val v)
{
    struct list_node *n = node_new(v);
    if (n == NULL) {
        return false;
    }
    n->prev = l->tail;
    if (l->tail != NULL) {
        l->tail->next = n;
    } else {
        l->head = n;
    }
    l->tail = n;
    l->len++;
    return true;
}

bool list_pop_front(struct list *l, list_val *out)
{
    if (l->head == NULL) {
        return false;
    }
    struct list_node *n = l->head;
    *out = n->value;
    l->head = n->next;
    if (l->head != NULL) {
        l->head->prev = NULL;
    } else {
        l->tail = NULL;         /* liste bosaldi */
    }
    free(n);
    l->len--;
    return true;
}

bool list_pop_back(struct list *l, list_val *out)
{
    if (l->tail == NULL) {
        return false;
    }
    struct list_node *n = l->tail;
    *out = n->value;
    l->tail = n->prev;
    if (l->tail != NULL) {
        l->tail->next = NULL;
    } else {
        l->head = NULL;
    }
    free(n);
    l->len--;
    return true;
}

bool list_remove(struct list *l, list_val v)
{
    for (struct list_node *n = l->head; n != NULL; n = n->next) {
        if (n->value == v) {
            if (n->prev != NULL) {
                n->prev->next = n->next;
            } else {
                l->head = n->next;
            }
            if (n->next != NULL) {
                n->next->prev = n->prev;
            } else {
                l->tail = n->prev;
            }
            free(n);
            l->len--;
            return true;
        }
    }
    return false;
}

size_t list_len(const struct list *l)
{
    return l->len;
}

void list_free(struct list *l)
{
    struct list_node *n = l->head;
    while (n != NULL) {
        struct list_node *next = n->next;   /* free'den ONCE kaydet (bkz. UAF naif) */
        free(n);
        n = next;
    }
    l->head = NULL;
    l->tail = NULL;
    l->len  = 0;
}
