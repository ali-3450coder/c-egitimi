/* pointer_arith.c - p + 1, 1 bayt degil sizeof(*p) BAYT ilerler.
 * a[i] indekslemesi tam olarak *(a + i)'dir. advance()'in assembly'si
 * indeksin sizeof(int)=4 ile olceklendigini gosterir. M05 Bolum 3/Bolum 4/Bolum 5. */
#include <stdio.h>

/* Harici linkage + runtime indeks, boylece -O2 bunu sabit-katlayamaz:
 * uretilen kod indeksi eleman boyutuyla olceklemek zorunda kalir. */
int *advance(int *p, long i)
{
    return p + i;           /* asm: lea rax, [rdi + rsi*4]  (4 = sizeof int) */
}

int main(void)
{
    int  ia[3] = {10, 20, 30};
    char ca[3] = {'x', 'y', 'z'};
    int  *ip = ia;
    char *cp = ca;

    /* (char*) cast farkin ham bayt (ptrdiff_t) cinsinden cikmasini saglar. */
    printf("int*:  (ip+1) - ip = %td byte (sizeof int  = %zu)\n",
           (char *)(ip + 1) - (char *)ip, sizeof(int));
    printf("char*: (cp+1) - cp = %td byte (sizeof char = %zu)\n",
           (char *)(cp + 1) - (char *)cp, sizeof(char));

    printf("ip[2] = %d  ==  *(ip + 2) = %d\n", ip[2], *(ip + 2));
    printf("advance(ip, 2)[0] = %d\n", advance(ip, 2)[0]);   /* = 30 */
    return 0;
}
