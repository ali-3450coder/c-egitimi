/* shape.h — C'de "sahte OOP": ilk uyesi bir VTABLE'a (fonksiyon isaretcileri
 * tablosu) isaretci olan bir taban struct. Sanal cagri (virtual dispatch) o
 * zaman bir load + dolayli cagridir - C++'in perde arkasinda yaptigi ve Linux
 * kernel'in 'struct file_operations' ile yaptigi seyin aynisi. Somut tipler
 * 'struct shape'i ILK uyesi olarak gomerek "kalitim" alir; boylece turemis
 * nesneye isaretci ayni zamanda gecerli bir 'struct shape *'tir. M08 Bolum 5/Bolum 10. */
#ifndef SHAPE_H
#define SHAPE_H

struct shape;   /* ileri bildirim (forward declaration) */

struct shape_vtable {
    double      (*area)(const struct shape *self);
    const char *(*name)(void);
};

struct shape {
    const struct shape_vtable *vptr;   /* "sinif" (class) isaretcisi */
};

/* Polimorfik cagrilar: vtable uzerinden dispatch. */
static inline double shape_area(const struct shape *s)
{
    return s->vptr->area(s);
}
static inline const char *shape_name(const struct shape *s)
{
    return s->vptr->name();
}

/* Somut kurucular (shape.c'de tanimli). */
struct shape *circle_new(double r);
struct shape *rect_new(double w, double h);
void          shape_free(struct shape *s);

#endif /* SHAPE_H */
