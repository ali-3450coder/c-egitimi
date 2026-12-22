/* arena_align.c - her bump allocator'in kalbindeki hizalama matematigi.
 * align_up(n, a), n'yi ikinin bir kuvveti olan 'a'nin bir sonraki katina
 * tek bir add + mask ile yukari yuvarlar (gercek -O2 assembly icin Dogrulama
 * Kaydi'na bak). Hizalama onemlidir cunku bir tipe hizasiz erisim [UB]'dir:
 * x86 buna tolerans gosterir, ama diger ISA'lar SIGBUS yukseltir ve x86'da
 * bile deger yirtilabilir (tear) veya SIMD bozulabilir. M07.2 Bolum 4/Bolum 5. */
#include <stdio.h>
#include <stdint.h>
#include <stddef.h>

/* External linkage (static degil) ki disassembly incelemesinde inline edilmemis halde
 * disassemble edebilsin. 'align' ikinin bir kuvveti OLMALIDIR. */
size_t align_up(size_t n, size_t align)
{
    return (n + (align - 1)) & ~(align - 1);
}

int main(void)
{
    size_t aligns[] = {1, 2, 4, 8, 16, 64};
    size_t n = 13;

    for (size_t i = 0; i < sizeof aligns / sizeof aligns[0]; i++) {
        printf("align_up(13, %2zu) = %2zu\n", aligns[i], align_up(n, aligns[i]));
    }
    printf("alignof: char=%zu int=%zu double=%zu max_align_t=%zu\n",
           _Alignof(char), _Alignof(int), _Alignof(double),
           _Alignof(max_align_t));
    return 0;
}
