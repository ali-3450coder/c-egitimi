/* padding_infoleak.c — NAIF. Bir struct'in PADDING baytlari baslatilmamistir:
 * ALAN degerleri ozdes iki struct, bayt bayt farkli olabilir cunku padding'leri
 * stack'ten kalan cop tutar. Bu yuzden tum struct uzerinde memcmp() yanlistir,
 * ve boyle bir struct'i dosyaya/sokete/userspace'e yazmak o cop baytlari
 * SIZDIRIR - bu, kernel struct-padding bilgi-sizintisi sinifidir (Bolum 8).
 * Valgrind padding okumasini "uninitialised" olarak isaretler. COZUM: struct'i
 * once memset et, ya da designated init kullan (sifir-doldurur). Bunu ASLA
 * urune gonderme. M08 Bolum 7/Bolum 8. */
#include <stdio.h>
#include <string.h>

struct rec {
    char tag;       /* 'value'dan once 3 dolgu bayti gelir */
    int  value;
};

int main(void)
{
    struct rec a;           /* sifirLANMADI -> padding belirsiz (indeterminate) */
    a.tag = 'X';
    a.value = 42;

    struct rec b;           /* sifirLANMADI -> farkli padding copu */
    b.tag = 'X';
    b.value = 42;

    /* Ayni alan degerleri, ama memcmp padding'i de okur. */
    int cmp = memcmp(&a, &b, sizeof a);
    printf("fields identical, memcmp=%d (%s)\n",
           cmp, cmp == 0 ? "bytes equal" : "DIFFER in padding bytes");
    return 0;
}
