/* calloc_vs_malloc.c — iki GERCEK fark, ikisi de guvenlik acisindan onemli.
 * (1) calloc'in baytlari sifirlanmis ve deterministiktir; malloc'inki
 *     belirsizdir (yazmadan once okumak, Valgrind'in "uninitialised value"
 *     olarak isaretledigi bir hatadir).
 * (2) calloc(n, size) n*size CARPIM TASMASINI (multiplication overflow)
 *     tespit eder ve NULL doner; naif malloc(n * size) sessizce ufak bir
 *     tahsise SARAR (wrap) -> sonraki yazmalarda heap overflow (CWE-190->CWE-787).
 * M07.1 Bolum 5/Bolum 7. */
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>

int main(void)
{
    /* (1) calloc sifirlanmis bellek garanti eder. */
    int *z = calloc(4, sizeof *z);
    if (z == NULL) {
        perror("calloc");
        return EXIT_FAILURE;
    }
    printf("calloc[0..3] = %d %d %d %d (guaranteed zero)\n",
           z[0], z[1], z[2], z[3]);
    free(z);

    /* (2) Tasma guvenligi. n, n * sizeof(int) size_t'yi tasiracak sekilde
     * secildi. malloc(n * sizeof(int)) sarardi; calloc reddeder. */
    size_t n = (SIZE_MAX / sizeof(int)) + 2;
    int *bad = calloc(n, sizeof *bad);
    printf("calloc(overflowing count): %s\n",
           bad == NULL ? "NULL — rejected safely" : "NON-NULL — DANGER");
    free(bad);        /* free(NULL) garantili bir no-op'tur */

    return 0;
}
