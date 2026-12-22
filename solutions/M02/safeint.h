/* safeint.h - M02 Bolum 11 mini-projesi: tasma-farkindalikli size_t aritmetik.
 * Her fonksiyon tasma/aralik hatasinda false doner ve *out'a dokunmaz;
 * basarida true doner. */
#ifndef SAFEINT_H
#define SAFEINT_H

#include <stdbool.h>
#include <stddef.h>

bool safe_add_size(size_t a, size_t b, size_t *out);
bool safe_mul_size(size_t a, size_t b, size_t *out);
bool to_size_checked(long v, size_t *out);

#endif /* SAFEINT_H */
