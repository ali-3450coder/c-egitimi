/* opaque.c — 'struct counter'in tam TANIMLANDIGI TEK yer. Bu ceviri birimi
 * (translation unit) disinda tip eksiktir; bu yuzden baska hicbir kod
 * c->value okuyup yazamaz, hatta sizeof(counter)'i bile bilemez. M08 Bolum 5. */
#include "opaque.h"
#include <stdlib.h>

struct counter {
    int value;        /* private: yalnizca asagidaki API uzerinden erisilebilir */
};

counter *counter_new(int start)
{
    counter *c = malloc(sizeof *c);
    if (c != NULL) {
        c->value = start;
    }
    return c;
}

void counter_inc(counter *c)
{
    c->value++;
}

int counter_get(const counter *c)
{
    return c->value;
}

void counter_free(counter *c)
{
    free(c);          /* free(NULL) guvenlidir, cagiran kor kor cagirabilir */
}
