/* version_probe.c — C23 ozelliklerini DERLEME ZAMANINDA sorgular.
 *
 * Amac: "hangi C standardindayim ve bu derleyicide hangi C23 ozelligi
 * gercekten var?" sorusunu KOD icinden, tasinabilir sekilde yanitlamak.
 * Tek bir C23 keyword'u kullanmaz -> her derleyicide, her -std ile derlenir.
 *
 * Neden onemli: bir ozelligin "var oldugunu" varsaymak yerine feature-test
 * makrolariyla (__has_include, __has_embed, __STDC_VERSION__) SORGULARSIN.
 * "Derlendi != tasinabilir" dersinin uygulanabilir hali (bkz M10 preprocessor).
 */
#include <stdio.h>

int main(void) {
    /* __STDC_VERSION__: C17=201710L, C23-final=202311L.
     * gcc13/clang18 -std=c2x henuz 202000L raporlar (taslak) -> C23 DEGIL. */
#ifdef __STDC_VERSION__
    printf("__STDC_VERSION__ = %ldL\n", __STDC_VERSION__);
    printf("  -> C23-final (202311L) mi? %s\n",
           (__STDC_VERSION__ >= 202311L) ? "EVET" : "HAYIR (taslak/eski)");
#else
    printf("__STDC_VERSION__ tanimsiz (C89/C90 modu)\n");
#endif

    /* __has_include [C23]: header var mi? DIKKAT: __has_include yalnizca
     * PREPROCESSOR direktifinde kullanilabilir, calisma-zamani ifadesinde DEGIL.
     * Bu yuzden #if ile derleme-zamaninda bir stringe cozeriz. */
#if defined(__has_include) && __has_include(<stdckdint.h>)
    const char *ckdint_durum = "VAR";
#else
    const char *ckdint_durum = "YOK";
#endif
    printf("<stdckdint.h> (checked-int) : %s\n", ckdint_durum);

    /* __has_embed [C23]: #embed kaynagi cozulebiliyor mu? Ternary durum:
     * __STDC_EMBED_FOUND__ / NOT_FOUND / EMPTY. Makro yoksa #embed yok demektir. */
#ifdef __has_embed
    printf("#embed direktifi            : VAR (derleyici tanir)\n");
#else
    printf("#embed direktifi            : YOK\n");
#endif

    /* Yaygin C23 ozellik-test makrolari (C23 bunlari standartlastirdi). */
#ifdef __STDC_VERSION_STDCKDINT_H__
    printf("checked-int header surumu   : %ld\n",
           (long)__STDC_VERSION_STDCKDINT_H__);
#endif

    return 0;
}
