/* valgrind_demo.c - Valgrind memcheck'in yakaladigi leak + ilklenmemis okuma.
 *
 * Valgrind binary'yi sentetik bir CPU uzerinde calistirir, bu yuzden (sanitizer'lardan
 * farkli olarak) HICBIR yeniden derleme veya enstrumantasyon gerektirmez. memcheck raporlar:
 *   - "definitely lost": sizan blok + onun tahsis stack'i
 *   - "Conditional jump ... depends on uninitialised value(s)"
 *
 * Build: gcc -g -O0 valgrind_demo.c -o valgrind_demo
 * Run  : valgrind --leak-check=full --track-origins=yes ./valgrind_demo
 * NAIF: bir blok sizdirir ve ilklenmemis bir heap baytini okur. */

#include <stdio.h>
#include <stdlib.h>

int main(void)
{
    int *leak = malloc(10 * sizeof *leak);   /* asla free edilmez -> definitely lost */
    if (!leak)
        return 1;
    leak[0] = 1;                             /* optimize edilip silinmesin diye kullan */

    char *buf = malloc(16);                  /* icerik ilklenmemis */
    if (!buf)
        return 1;
    if (buf[0] == 'X')                       /* ilklenmemis okuma -> memcheck isaretler */
        printf("match\n");
    free(buf);

    printf("leak[0] = %d\n", leak[0]);
    /* BUG: leak asla free edilmez */
    return 0;
}
