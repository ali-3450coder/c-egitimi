/* rabin_karp_collision_naive.c - NAIF / GUVENLIK: hash'e GUVENEN Rabin-Karp
 * (memcmp dogrulamasi yok), ZAYIF, kucucuk bir modulus altinda. Farkli alt-diziler
 * o zaman cakisir ve eslesme olarak raporlanir -> YANLIS POZITIFLER. Guclu modulus
 * ama dusman girdi ile saldirgan yine de cok sayida cakisma zorlayabilir, boylece her
 * pozisyon tam yeniden-kontrol gerektirir, O(n*m)'e geriler - M11.2 hash-flooding'in
 * dizi-eslestirme hali (CWE-407). Cozum: buyuk asal modulus VE her zaman dogrula
 * (rabin_karp.c). NOT: bu, netlik icin her pencere hash'ini yeniden hesaplar; sergilenen
 * hata eksik dogrulama, (burada olmayan) yuvarlanma degil. */
#include <stdio.h>
#include <string.h>

#define BASE 256u
#define MOD  13u            /* bilerek kucuk: cakismalar sik */

static unsigned win_hash(const char *s, size_t m) {
    unsigned h = 0;
    for (size_t i = 0; i < m; i++) h = (h * BASE + (unsigned char)s[i]) % MOD;
    return h;
}

int main(void) {
    /* saldirgan-uretimi metin: "bba", bu zayif modulus altinda "cat" ile cakisacak
     * sekilde tasarlandi (ikisi de 12'ye hash'lenir), yanlis pozitif ureterek. */
    const char *text = "the cat met bba today";
    const char *pat = "cat";
    size_t n = strlen(text), m = strlen(pat);
    unsigned ph = win_hash(pat, m);

    printf("pattern '%s' hash=%u (mod %u)\n", pat, ph, MOD);
    printf("NAIVE hash-only 'matches':\n");
    int real = 0, false_pos = 0;
    for (size_t i = 0; i + m <= n; i++)
        if (win_hash(text + i, m) == ph) {
            int is_real = memcmp(text + i, pat, m) == 0;   /* gercek, gosterim icin */
            printf("  pos %2zu \"%.*s\" hash-match -> %s\n",
                   i, (int)m, text + i, is_real ? "REAL" : "FALSE POSITIVE");
            if (is_real) real++; else false_pos++;
        }
    printf("=> %d real, %d FALSE POSITIVE(s): a naive matcher that trusts the hash "
           "would return these too.\n", real, false_pos);
    return 0;
}
