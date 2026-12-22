/* bit_hacks.c - production'da ise yarayan iki klasik bit hilesi, gerekceleriyle
 * birlikte. M03 Bolum 3/Bolum 5. */
#include <stdio.h>
#include <stdint.h>
#include <stdbool.h>

/* Kernighan popcount: x & (x-1) en dusuk set biti temizler, boylece dongu
 * her set bit icin bir kez calisir - O(set bit sayisi), O(genislik) degil. */
static int popcount_u32(uint32_t x)
{
    int count = 0;
    while (x != 0) {
        x &= x - 1u;
        count++;
    }
    return count;
}

/* Ikinin kuvveti ancak ve ancak tek bir bit set ise: x != 0 VE en dusuk
 * set biti temizlemek 0 verir. */
static bool is_pow2(uint32_t x)
{
    return x != 0 && (x & (x - 1u)) == 0;
}

int main(void)
{
    printf("popcount(0xDEADBEEF) = %d\n", popcount_u32(0xDEADBEEFu));
    printf("powers of two in 0..16: ");
    for (uint32_t v = 0; v <= 16u; v++) {
        if (is_pow2(v)) {
            printf("%u ", v);
        }
    }
    putchar('\n');
    return 0;
}
