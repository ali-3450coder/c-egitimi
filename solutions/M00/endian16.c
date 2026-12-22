/* endian16.c — Sv3 cozumu: 16-bit bir deger icin endianness yoklamasi.
 * M00 Bolum 6. endianness.c ile ayni fikir ama 2 bayt; bayt-sirasi kuralinin
 * sabit bir desen degil, en dusuk/en yuksek anlamli bayt hakkinda oldugunu
 * kanitlar. */
#include <stdio.h>
#include <stdint.h>

int main(void)
{
    uint16_t v = 0xAABBu;   /* MSB=0xAA, LSB=0xBB */
    const unsigned char *p = (const unsigned char *)&v;

    printf("v = 0x%04X\n", v);
    printf("bytes (low addr -> high): ");
    for (size_t i = 0; i < sizeof v; i++) {
        printf("%02X ", (unsigned)p[i]);
    }
    putchar('\n');
    printf("=> %s\n", (p[0] == 0xBBu) ? "little-endian (LSB first)"
                                      : "big-endian (MSB first)");
    return 0;
}
