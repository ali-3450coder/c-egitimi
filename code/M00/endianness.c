/* endianness.c — Bu makinenin bayt sirasini (byte order) yoklar.
 * M00 Bolum 3/Bolum 5. Cok baytli bir tam sayinin baytlarinin bellekte bir
 * sirasi vardir; bu sira ("endianness") C'nin degil donanimin ozelligidir. */
#include <stdio.h>
#include <stdint.h>

int main(void)
{
    uint32_t value = 0x01020304u;
    /* Bir nesnenin gosterimine unsigned char* uzerinden erismek standart
     * tarafindan acikca izinlidir ve aliasing kurallarini ihlal edemez —
     * ham baytlari incelemenin kanonik, UB'siz yolu budur. */
    const unsigned char *p = (const unsigned char *)&value;

    printf("value = 0x%08X\n", value);
    printf("bytes (low addr -> high): ");
    for (size_t i = 0; i < sizeof value; i++) {
        printf("%02X ", (unsigned)p[i]);
    }
    putchar('\n');

    if (p[0] == 0x04u) {
        printf("=> little-endian (least significant byte at lowest addr)\n");
    } else if (p[0] == 0x01u) {
        printf("=> big-endian (most significant byte at lowest addr)\n");
    } else {
        printf("=> mixed / unknown byte order\n");
    }
    return 0;
}
