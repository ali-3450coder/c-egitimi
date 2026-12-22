/* packed_danger.c — __attribute__((packed)) TUM padding'i kaldirir: struct
 * daha kucuktur ama uyeleri HIZASIZ (misaligned) hale gelebilir. Hizasiz bir
 * uyenin ADRESINI almak yetersiz-hizali bir isaretci verir; onu dereference
 * etmek [UB]'dir (x86 perf kaybiyla tolere eder; ARM/SPARC fault verir), ve
 * gcc -Waddress-of-packed-member ile uyarir. packed/wire alanini guvenli
 * okumanin yolu bayt KOPYASIDIR, asla &member degil. packed'i YALNIZCA wire/
 * dosya formatlari icin kullan, sicak bellek verisi icin asla.
 * [GCC/Clang eklentisi - ISO C degil] M08 Bolum 7. */
#include <stdio.h>
#include <stddef.h>
#include <string.h>

struct normal { char a; int b; };                        /* sizeof 8 */
struct __attribute__((packed)) wire { char a; int b; };  /* sizeof 5 */

int main(void)
{
    printf("normal sizeof=%zu  wire(packed) sizeof=%zu  offsetof(wire,b)=%zu\n",
           sizeof(struct normal), sizeof(struct wire),
           offsetof(struct wire, b));

    struct wire w = { .a = 'X', .b = 0x41424344 };

    /* GUVENLI ayristirma: tum struct'i bir bayt tamponuna kopyala, sonra
     * (muhtemelen hizasiz) alani offset ile cikar. Asla &w.b olusturmayiz. */
    unsigned char raw[sizeof(struct wire)];
    memcpy(raw, &w, sizeof w);
    int b;
    memcpy(&b, raw + offsetof(struct wire, b), sizeof b);

    printf("wire.a=%c  wire.b(via byte copy)=0x%08X\n", w.a, (unsigned)b);
    return 0;
}
