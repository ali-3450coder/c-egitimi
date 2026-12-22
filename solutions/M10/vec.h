/* vec.h - M10 Bolum 6 Sv4: bir makro sablonu araciligiyla kucuk bir "generic"
 * container. Tek bir DEFINE_VEC(T) cagrisi, T tipi icin tipli bir dinamik dizi
 * (struct + push/free) uretir ve preprocessor'un aksi halde veremeyecegi tip
 * guvenligini saglar. Bu "fakir adamin generic'i", _Generic oncesi C'nin
 * template'leri nasil taklit ettigidir; gercek, tam veri yapilari M11'de gelir.
 * M10 Bolum 6.
 * [Token paste (##) tipe-ozgu isimleri olusturur: vec_int, vec_int_push.] */
#ifndef M10_VEC_H
#define M10_VEC_H

#include <stdlib.h>

#define DEFINE_VEC(T)                                                  \
    typedef struct { T *data; size_t len, cap; } vec_##T;              \
                                                                       \
    /* bir deger push et; bir temp pointer ile buyur (basarisizlikta leak yok). */ \
    static inline int vec_##T##_push(vec_##T *v, T value) {            \
        if (v->len == v->cap) {                                        \
            size_t nc = v->cap ? v->cap * 2 : 4;                       \
            T *tmp = realloc(v->data, nc * sizeof *tmp);               \
            if (tmp == NULL) return -1;                                \
            v->data = tmp;                                             \
            v->cap = nc;                                               \
        }                                                              \
        v->data[v->len++] = value;                                     \
        return 0;                                                      \
    }                                                                  \
                                                                       \
    static inline void vec_##T##_free(vec_##T *v) {                    \
        free(v->data);                                                 \
        v->data = NULL;                                                \
        v->len = v->cap = 0;                                           \
    }

#endif /* M10_VEC_H */
