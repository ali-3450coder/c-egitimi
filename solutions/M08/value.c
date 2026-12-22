/* value.c — M08 Bolum 11 mini-proje: ETIKETLI (tagged/discriminated) union -
 * birkac tipten YALNIZCA BIRINI guvenle tutan tek bir tip; hangi uyenin aktif
 * oldugunu soyleyen bir enum 'kind' ile. Dinamik-dil degerleri, JSON dugumleri
 * ve AST literalleri C'de boyle modellenir. Erisimciler etiketi kontrol eder,
 * boylece yanlis uyeyi okumak (type confusion, Bolum 8) baytlari sessizce
 * yeniden yorumlamak yerine REDDEDILIR. M08 Bolum 11. */
#include <stdio.h>
#include <stdbool.h>

enum value_kind { VAL_INT, VAL_DOUBLE, VAL_STR };

struct value {
    enum value_kind kind;
    union {
        long        i;
        double      d;
        const char *s;
    } as;
};

static struct value value_int(long i)
{
    return (struct value){ .kind = VAL_INT, .as.i = i };
}
static struct value value_double(double d)
{
    return (struct value){ .kind = VAL_DOUBLE, .as.d = d };
}
static struct value value_str(const char *s)
{
    return (struct value){ .kind = VAL_STR, .as.s = s };
}

/* Guvenli erisimci: yanlis okuma yerine tip uyusmazliginda false doner. */
static bool value_as_int(const struct value *v, long *out)
{
    if (v->kind != VAL_INT) {
        return false;
    }
    *out = v->as.i;
    return true;
}

static void value_print(const struct value *v)
{
    switch (v->kind) {
        case VAL_INT:    printf("int(%ld)", v->as.i);   break;
        case VAL_DOUBLE: printf("double(%g)", v->as.d); break;
        case VAL_STR:    printf("str(\"%s\")", v->as.s); break;
    }
}

int main(void)
{
    struct value vs[] = { value_int(42), value_double(3.14), value_str("hi") };

    for (size_t i = 0; i < sizeof vs / sizeof vs[0]; i++) {
        printf("vs[%zu] = ", i);
        value_print(&vs[i]);
        putchar('\n');
    }

    long n = 0;
    printf("as_int(int)    -> %s (n=%ld)\n",
           value_as_int(&vs[0], &n) ? "ok" : "mismatch", n);
    printf("as_int(double) -> %s (refused, no type confusion)\n",
           value_as_int(&vs[1], &n) ? "ok" : "mismatch");
    return 0;
}
