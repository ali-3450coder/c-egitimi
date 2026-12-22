/* void_ptr.c - void* generik pointer'dir: herhangi bir nesneyi adresleyebilir
 * ama tip tasimaz, bu yuzden eleman boyutunu sen vermelisin. qsort gibi
 * generik kodun temeli budur. M05 Bolum 4/Bolum 5/Bolum 10. */
#include <stdio.h>
#include <string.h>

/* Keyfi tipteki iki nesneyi adresleri ve boyutlari uzerinden takas et. */
static void mem_swap(void *a, void *b, size_t size)
{
    unsigned char tmp[64];
    if (size > sizeof tmp) {
        return;             /* savunmaci: bu demo kucuk nesneleri ele alir */
    }
    /* void*, ortuk olarak unsigned char*'a donusur; baytlar evrenseldir. */
    unsigned char *pa = a;
    unsigned char *pb = b;
    memcpy(tmp, pa, size);
    memcpy(pa, pb, size);
    memcpy(pb, tmp, size);
}

int main(void)
{
    int x = 1, y = 2;
    mem_swap(&x, &y, sizeof x);
    printf("ints    swapped: x=%d y=%d\n", x, y);

    double a = 1.5, b = 2.5;
    mem_swap(&a, &b, sizeof a);
    printf("doubles swapped: a=%g b=%g\n", a, b);
    return 0;
}
