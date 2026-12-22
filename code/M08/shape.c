/* shape.c — struct shape'in iki somut "alt sinifi", her biri kendi vtable'i
 * ile. 'struct shape *'tan turemis tipe geri cast gecerlidir cunku
 * 'struct shape' ILK uyedir; bu yuzden ikisi ayni adresi paylasir (C'nin
 * "common initial sequence" / ilk-uye numarasi). M08 Bolum 5. */
#include "shape.h"
#include <stdlib.h>

/* ---- Circle (daire) ---- */
struct circle {
    struct shape base;        /* ILK olmali: yukari-cast'i (upcast) mumkun kilar */
    double       r;
};
static double circle_area(const struct shape *s)
{
    const struct circle *c = (const struct circle *)s;
    return 3.14159265358979 * c->r * c->r;
}
static const char *circle_name(void) { return "circle"; }
static const struct shape_vtable circle_vt = { circle_area, circle_name };

struct shape *circle_new(double r)
{
    struct circle *c = malloc(sizeof *c);
    if (c == NULL) {
        return NULL;
    }
    c->base.vptr = &circle_vt;
    c->r = r;
    return &c->base;
}

/* ---- Rect (dikdortgen) ---- */
struct rect {
    struct shape base;        /* yine ilk uye */
    double       w, h;
};
static double rect_area(const struct shape *s)
{
    const struct rect *r = (const struct rect *)s;
    return r->w * r->h;
}
static const char *rect_name(void) { return "rect"; }
static const struct shape_vtable rect_vt = { rect_area, rect_name };

struct shape *rect_new(double w, double h)
{
    struct rect *r = malloc(sizeof *r);
    if (r == NULL) {
        return NULL;
    }
    r->base.vptr = &rect_vt;
    r->w = w;
    r->h = h;
    return &r->base;
}

void shape_free(struct shape *s)
{
    free(s);                  /* base ilk uye -> nesneyle ayni adres */
}
