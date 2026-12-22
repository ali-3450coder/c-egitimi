/* bits_print.c — 32-bit degerlerin ikili (binary) gosterimini yazdirir.
 * M00 Bolum 5. Bir tam sayinin makine seviyesinde yalnizca sabit genislikte
 * bir bit dizisi oldugunu gosterir — fazlasi degil. */
#include <stdio.h>
#include <inttypes.h>   /* PRIu32, <stdint.h>'i de dahil eder */

/* 'value'yi ikili olarak, en anlamli bit (MSB) once yazdirir.
 * Neden unsigned: *isaretli* negatif bir degeri saga kaydirmak
 * implementation-defined [IMPL]; unsigned tiplerde kaydirma tam tanimlidir,
 * bu yuzden bit incelemesi unsigned tip kullanmalidir. */
static void print_bits_u32(uint32_t value)
{
    for (int i = 31; i >= 0; i--) {
        unsigned bit = (value >> i) & 1u;
        putchar(bit ? '1' : '0');
        if (i % 4 == 0 && i != 0) {
            putchar('_');           /* okunabilirlik icin nibble'lari gruplar */
        }
    }
    putchar('\n');
}

int main(void)
{
    const uint32_t samples[] = {0u, 1u, 13u, 255u, 0xDEADBEEFu};
    const size_t n = sizeof samples / sizeof samples[0];

    for (size_t i = 0; i < n; i++) {
        printf("%10" PRIu32 " = ", samples[i]);
        print_bits_u32(samples[i]);
    }
    return 0;
}
