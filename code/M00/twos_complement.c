/* twos_complement.c — Ayni bitler, iki farkli yorum.
 * M00 Bolum 3/Bolum 5. signed vs unsigned bir depolama farki degildir; ayni
 * bit desenlerine derleyicinin uyguladigi bir *yorumdur* (interpretation). */
#include <stdio.h>
#include <limits.h>
#include <stdint.h>

int main(void)
{
    int s = -1;
    /* Unsigned'a donusum C standardi tarafindan moduler aritmetik olarak
     * tanimlidir ("reinterpret cast" degil), ama iki'ye tumleyen (two's
     * complement) donanimda sonuc bit deseni tamami-bir'dir — s ile ozdes. */
    unsigned u = (unsigned)s;
    printf("s = %d   as unsigned = %u   hex = 0x%X\n", s, u, u);

    int smin = INT_MIN;
    printf("INT_MIN = %d   as unsigned = %u   hex = 0x%X\n",
           smin, (unsigned)smin, (unsigned)smin);

    /* Tek bayt 0xFF, iki farkli okunusu. 255'i int8_t'ye donusturmek
     * implementation-defined [IMPL]; gcc/clang 2^8 modulo sarar -> -1. */
    uint8_t raw = 0xFFu;
    printf("0xFF as uint8_t = %u, as int8_t = %d\n",
           (unsigned)raw, (int)(int8_t)raw);
    return 0;
}
