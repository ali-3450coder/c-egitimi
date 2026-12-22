/* reverse_bits.c - Sv3 cozumu: bir byte'in bit sirasini yalnizca kaydirma
 * (shift) ve maske kullanarak tersine cevir. M03 Bolum 6. */
#include <stdio.h>
#include <stdint.h>

static uint8_t reverse_bits(uint8_t b)
{
    uint8_t r = 0;
    for (int i = 0; i < 8; i++) {
        /* sonucu sola kaydir, b'nin en dusuk bitini iceri al, sonra b'nin bitini at. */
        r = (uint8_t)(((unsigned)r << 1) | (b & 1u));
        b = (uint8_t)(b >> 1);
    }
    return r;
}

int main(void)
{
    printf("reverse(0x01) = 0x%02X\n", reverse_bits(0x01));
    printf("reverse(0x80) = 0x%02X\n", reverse_bits(0x80));
    printf("reverse(0xDE) = 0x%02X\n", reverse_bits(0xDE));
    return 0;
}
