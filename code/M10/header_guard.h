/* header_guard.h - bir include guard: #ifndef/#define/#endif sandvici,
 * header birden fazla kez include edilse bile (dogrudan ya da baska header'lar
 * uzerinden gecisken olarak) govdenin translation unit basina yalnizca BIR KEZ
 * islenmesini saglar. Onsuz asagidaki struct/typedef yeniden tanimlanirdi ->
 * derleme hatasi (bkz. guard_missing_naive.h). M10 Bolum 3/Bolum 5. */
#ifndef M10_HEADER_GUARD_H
#define M10_HEADER_GUARD_H

struct widget { int id; };

static inline int widget_id(const struct widget *w)
{
    return w->id;
}

#endif /* M10_HEADER_GUARD_H */
