/* use_after_free.c — NAIF / TANIMSIZ DAVRANIS [UB]. Blogu free edildikten
 * SONRA bir isaretciyi dereference eder. Free edilen blok daha sonraki bir
 * tahsise verilebilir; bu yuzden bu yazma alakasiz veriyi sessizce bozabilir
 * - UAF exploit'lerinin cekirdek mekanigidir (M16.2). AddressSanitizer
 * "heap-use-after-free" raporlar; gcc 13 derleme aninda da uyarabilir
 * (-Wuse-after-free). Bunu ASLA urune gonderme. M07.1 Bolum 7/Bolum 8. */
#include <stdio.h>
#include <stdlib.h>

int main(void)
{
    int *p = malloc(sizeof *p);
    if (p == NULL) {
        perror("malloc");
        return EXIT_FAILURE;
    }
    *p = 7;
    free(p);                 /* blok allocator'a geri dondu */

    *p = 99;                 /* [UB] dangling isaretci uzerinden yazma */
    printf("read-after-free = %d\n", *p);   /* [UB] read-after-free */
    return 0;
}
