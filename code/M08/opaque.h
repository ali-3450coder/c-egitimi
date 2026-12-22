/* opaque.h — OPAQUE (mat) bir tip: cagiran taraf bir isaretci alir ama
 * alanlari goremez/dokunamaz, cunku struct yalnizca opaque.c icinde TANIMLI.
 * Kapsulleme DERLEYICI tarafindan zorlanir (tip burada eksik/incomplete) —
 * FILE ve cogu C "nesnesi" ic yapisini iste boyle gizler. M08 Bolum 5. */
#ifndef OPAQUE_H
#define OPAQUE_H

typedef struct counter counter;   /* eksik (incomplete) tip: alanlar burada gorunmez */

counter *counter_new(int start);
void     counter_inc(counter *c);
int      counter_get(const counter *c);
void     counter_free(counter *c);

#endif /* OPAQUE_H */
