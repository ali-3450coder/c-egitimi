/* memory_inspector.c — M00 Bolum 11 mini-proje cozumu.
 * TEK bir bit deseninin uc gorunumu: ikili, bellekteki bayt sirasi ve
 * isaretli yorum. Bolum 3.4, Bolum 3.5 ve Bolum 3.6'yi birbirine baglar. */
#include <stdio.h>
#include <stdint.h>
#include <string.h>
#include <inttypes.h>

/* 'value'yi ikili, MSB once, nibble bazinda gruplu yazdirir.
 * Unsigned cunku isaretli negatifi saga kaydirmak [IMPL]. */
static void print_bits_u32(uint32_t value)
{
    for (int i = 31; i >= 0; i--) {
        putchar(((value >> i) & 1u) ? '1' : '0');
        if (i % 4 == 0 && i != 0) {
            putchar('_');
        }
    }
    putchar('\n');
}

static void inspect(uint32_t v)
{
    printf("value (unsigned) = %" PRIu32 "  (0x%08X)\n", v, v);

    printf("  bits          : ");
    print_bits_u32(v);

    /* unsigned char* uzerinden bellekteki bayt sirasi (UB'siz gosterim okuma). */
    const unsigned char *p = (const unsigned char *)&v;
    printf("  bytes (lo->hi): ");
    for (size_t i = 0; i < sizeof v; i++) {
        printf("%02X ", (unsigned)p[i]);
    }
    printf("(%s)\n", (p[0] == (v & 0xFFu)) ? "little-endian" : "big-endian");

    /* AYNI bitlerin isaretli yorumu — memcpy deseni korur. */
    int32_t s;
    memcpy(&s, &v, sizeof s);
    printf("  signed view   : %" PRId32 "\n", s);
}

int main(void)
{
    inspect(0xFFFFFFFFu);   /* unsigned max vs signed -1 */
    putchar('\n');
    inspect(0x01020304u);   /* net bayt-sirasi gosterimi */
    return 0;
}
