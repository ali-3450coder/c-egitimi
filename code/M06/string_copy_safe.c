/* string_copy_safe.c - sabit bir buffer'a string kurmanin GUVENLI yolu.
 * snprintf her zaman NUL ile sonlandirir ve buffer'i asarak yazmaz; donus
 * degeri tam ciktinin kac karakter GEREKTIRECEGINI soyler, boylece
 * truncation'i (kirpilma) calisma aninda tespit edebilirsin. Asiri buyuk bir
 * kaynagin tehlikeli strcpy'si (ASan altinda) stack_overflow_demo.c'de
 * gosterilir. M06 Bolum 5.
 *
 * NOT: uzun kaynak CALISMA ANINDA insa edilir. dst icin cok uzun bir string
 * LITERAL'i, gcc'nin -Wformat-truncation'i tarafindan DERLEME aninda
 * yakalanirdi (gercek bir statik savunma) - faydali, ama burada calisma
 * anindaki truncation davranisini gostermek istiyoruz, bu yuzden derleyici
 * uzunlugu onceden bilmemeli. */
#include <stdio.h>
#include <string.h>

int main(void)
{
    char dst[8];

    /* calisma aninda insa edilen 16 'a'lik kaynak (uzunlugu derleyiciye bilinmez). */
    char src[17];
    memset(src, 'a', sizeof src - 1);
    src[sizeof src - 1] = '\0';

    /* snprintf en fazla sizeof(dst)-1 karakter + bir NUL yazar; tam string'in
     * SAHIP OLACAGI uzunlugu dondurur -> size'dan >= ise truncation. */
    int wanted = snprintf(dst, sizeof dst, "%s", src);
    printf("snprintf: dst='%s'  wanted=%d  truncated=%s\n",
           dst, wanted, ((size_t)wanted >= sizeof dst) ? "yes" : "no");

    /* strcpy YALNIZCA kaynagin sigdigini kanitladiginda guvenlidir. */
    char ok[8];
    strcpy(ok, "short");          /* 6 bayt (NUL dahil) <= 8 -> sorun yok */
    printf("strcpy (proven-fit): ok='%s'\n", ok);
    return 0;
}
