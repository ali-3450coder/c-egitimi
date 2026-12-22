/* union_typepun.c — bir union uyelerini AYNI depolamada ust uste bindirir;
 * bir anda yalnizca biri anlamli sekilde "aktif"tir, ve sizeof(union) en buyuk
 * uyesidir. C'de (C++'in aksine) en son yazilandan baska bir uyeyi okumak
 * serbesttir ve baytlari yeniden yorumlar - kullanislidir, ama bayt DUZENI
 * implementation-defined'dir. Tam tasinabilir yeniden-yorum memcpy'dir. Klasik
 * float <-> uint32 bit incelemesinde her ikisini de gosteriyoruz. M08 Bolum 5/Bolum 7. */
#include <stdio.h>
#include <stdint.h>
#include <string.h>

union fp {
    float    f;
    uint32_t u;
};

int main(void)
{
    /* (1) union type-pun (C'de serbest): f yaz, u oku */
    union fp x;
    x.f = 1.0f;
    printf("union : 1.0f bits = 0x%08X\n", (unsigned)x.u);   /* IEEE-754 */

    /* (2) memcpy ile tasinabilir esdeger (union/aliasing varsayimi yok) */
    float    f = 1.0f;
    uint32_t u;
    memcpy(&u, &f, sizeof u);
    printf("memcpy: 1.0f bits = 0x%08X\n", (unsigned)u);

    printf("sizeof(union fp)=%zu (max of float=%zu, uint32=%zu)\n",
           sizeof(union fp), sizeof(float), sizeof(uint32_t));
    return 0;
}
