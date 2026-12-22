/* stack_overflow_demo.c - NAIF / UNDEFINED BEHAVIOR [UB]. Sabit bir stack
 * buffer'inin bir eleman OTESINE yazar. Bu bir exploit DEGILDIR - kontrollu
 * bir overflow'dur, boylece AddressSanitizer 'stack-buffer-overflow'
 * raporlayabilir. Gercek donus-adresi ele gecirmesi, etik cerceve (Bolum 12)
 * cercevesinde ve izole ortamda M16.1'e aittir. Yazilan/okunan deger
 * deterministik degildir. Bunu ASLA uretime alma. M06 Bolum 7/Bolum 8. */
#include <stdio.h>
#include <stddef.h>

static char overflow(size_t i)
{
    char buf[8] = {0};
    buf[i] = 'A';                 /* i >= 8 -> [UB] stack-buffer-overflow */
    return buf[0];
}

int main(void)
{
    char c = overflow(8);         /* buf[8]'in sonundan bir sonrasi */
    printf("buf[0] after overflow = %d\n", c);
    return 0;
}
