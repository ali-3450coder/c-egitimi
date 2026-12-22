/* byte_order.c — M15.1 Bolum 5: ag bayt sirasi (network byte order), telin
 * endianness sozlesmesi.
 *
 * Ag uzerindeki tam sayilar BIG-ENDIAN ("network byte order") ilerler. x86-64
 * little-endian'dir; bu yuzden her cok-baytli deger (portlar, IPv4 adresleri,
 * uzunluk on-ekleri) cikista htons/htonl, giriste ntohs/ntohl ile
 * DONUSTURULMELIDIR. Bunu atlamak klasik "benim makinemde calisiyor, telde cop"
 * bug'idir - ve big-endian bir makinede fonksiyonlar no-op'tur; bu yuzden bug
 * farkli bir mimariyle konusana kadar gizlenir (M14.2 Bolum 8 yankisi: tasinabilirlik).
 *
 * htons tek bir `rol`/`bswap`a (asm'e bak) derlenir, kutuphane cagrisi degil.
 *
 * Build: gcc -std=c17 -Wall -Wextra -Werror -Wpedantic -Wshadow -Wconversion
 *            byte_order.c -o byte_order
 */
#include <stdio.h>
#include <stdint.h>
#include <arpa/inet.h>

/* Izole; boylece `gcc -O2 -S -masm=intel` bayt-takas komutunu gosterir. */
uint32_t to_wire(uint32_t host) { return htonl(host); }

int main(void) {
    uint32_t host = 0x01020304u;
    uint32_t net  = htonl(host);
    printf("host order 0x%08x -> network order 0x%08x\n", host, net);

    /* Baytlari bellekte gercekte durduklari gibi goster (`net`in tel yerlesimi). */
    unsigned char *b = (unsigned char *)&net;
    printf("network bytes on the wire: %02x %02x %02x %02x (big-endian)\n",
           b[0], b[1], b[2], b[3]);

    uint16_t port = 8080;
    printf("port %u -> htons 0x%04x -> ntohs back %u\n", port, htons(port), ntohs(htons(port)));

    uint32_t check = to_wire(host);
    printf("round-trip ntohl(htonl(x)) == x : %s\n", ntohl(check) == host ? "yes" : "no");
    return 0;
}
