/* stack_frame.c - tek bir caller->callee cagrisi; assembly'deki gercek
 * stack-frame prologue/epilogue ve arguman register'larini okumak icin
 * kullanilir (M04 Bolum 5). M01 Bolum 5'te ilk gorulen
 * 'push rbp / mov rbp, rsp'ye baglanir. M04 Bolum 3. */
#include <stdio.h>

/* Iki int arguman edi/esi'de gelir (System V AMD64 ABI); donus degeri
 * eax'te cikar. 'local' bu frame'de cagri boyunca yasar. */
static int callee(int a, int b)
{
    int local = a * 3 + b;
    return local;
}

int main(void)
{
    int r = callee(10, 4);
    printf("callee(10, 4) = %d\n", r);
    return 0;
}
