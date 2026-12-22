/* loop_compare.c - ayni hesaplama (1..n toplami) for / while / do-while
 * ile. for ve while anlamca esdegerdir ve neredeyse ayni assembly'ye
 * derlenir (Bolum 5); do-while govdesini her zaman en az bir kez calistirir.
 * M03 Bolum 3/Bolum 5. */
#include <stdio.h>

static long sum_for(int n)
{
    long s = 0;
    for (int i = 1; i <= n; i++) {
        s += i;
    }
    return s;
}

static long sum_while(int n)
{
    long s = 0;
    int i = 1;
    while (i <= n) {
        s += i;
        i++;
    }
    return s;
}

static long sum_do(int n)
{
    long s = 0;
    int i = 1;
    do {
        if (i > n) {
            break;          /* koruma: do-while govdesi testten once calisir */
        }
        s += i;
        i++;
    } while (1);
    return s;
}

int main(void)
{
    printf("for=%ld  while=%ld  do=%ld\n",
           sum_for(5), sum_while(5), sum_do(5));
    return 0;
}
