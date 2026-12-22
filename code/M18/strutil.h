/* strutil.h - kucucuk bir string yardimci kutuphanesi: build'imizin derledigi
 * ve testlerimizin calistirdigi sey. Bilerek kucuk - M18, kodun kendisiyle
 * degil, kodun etrafindaki BUILD/TEST/CI ile ilgili. (M02 parse_u32 / M06
 * string kopru.)
 * [PLATFORM: tasinabilir ISO C17] */

#ifndef STRUTIL_H
#define STRUTIL_H

#include <stddef.h>
#include <stdint.h>

/* Bastaki/sondaki ASCII bosluklari YERINDE kirp. 's' icinde, ilk bosluk-olmayan
 * karaktere bir pointer doner; sondaki bosluk dizisi NUL ile sonlandirilir. 's',
 * yazilabilir NUL-sonlandirilmis bir string olmali. Tamami bosluksa s'yi
 * degistirmeden doner -> "". */
char *str_trim(char *s);

/* str'nin 'delim' uzerinde bolunecegi alan (field) sayisini say (bos-olmayan bir
 * string icin ayirac sayisi arti bir; bos string icin 0). */
size_t str_split_count(const char *s, char delim);

/* NUL-sonlandirilmis bir string'ten taban-10 uint32 ayristir. Basarida 0 doner
 * ve *out'a yazar; bos / sayisal-olmayan / sondaki cop / overflow durumunda -1
 * doner. Sinirli ve denetlenmis (cagirana strtoul tuzaklari sizdirmaz). */
int str_parse_u32(const char *s, uint32_t *out);

#endif /* STRUTIL_H */
