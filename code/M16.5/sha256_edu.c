/* sha256_edu.c — M16.5 Bolum 5/Bolum 10: EGITIM AMACLI SHA-256 (blockchain/Bitcoin koprusu).
 *
 * ETIK CERCEVE (Bolum 12): savunma amacli, ANLAMA odakli.
 *
 * !!! UYARI — KENDI KRIPTONU YAZMA !!!
 * Bu implementasyon SHA-256'yi ANLAMAK icindir; uretimde ASLA el yazimi kripto kullanma.
 * Uretimde OpenSSL/libsodium/mbedTLS gibi denetlenmis, sabit-zamanli, bakim goren
 * kutuphaneler kullan. Hash'in kendisi (SHA-256) sabit-zamanlidir cunku gizli-veriye
 * bagli dal/bellek-erisimi icermez; asil risk hash'i CEVRELEYEN kod (karsilastirma,
 * anahtar isleme) — orada ct_compare.c / secure_zero.c devreye girer.
 *
 * BLOCKCHAIN KOPRUSU: Bitcoin blok basligini, adres turetmeyi (SHA-256 -> RIPEMD-160) ve
 * madenciligi (cift SHA-256 hedef-altinda hash) bu primitif tasir. Ethereum keccak-256
 * kullanir (farkli surekli). ECDSA imza ise ayri bir cagri modeli (Sv/M16.5 ilerisi).
 *
 * DOGRULAMA: NIST/FIPS 180-4 resmi test vektoru "abc" ->
 *   ba7816bf 8f01cfea 414140de 5dae2223 b00361a3 96177a9c b410ff61 f20015ad
 * Program bu ciktinin bit-birebir eslesmesini kendi kontrol eder (self-check).
 *
 * Build: gcc -std=c17 -Wall -Wextra -Werror -Wpedantic -Wshadow -Wconversion
 *            sha256_edu.c -o sha256_edu
 */
#include <stdio.h>
#include <string.h>
#include <stdint.h>
#include <stddef.h>

static uint32_t rotr(uint32_t x, unsigned n) {
    return (x >> n) | (x << (32u - n));
}

static const uint32_t K[64] = {
    0x428a2f98,0x71374491,0xb5c0fbcf,0xe9b5dba5,0x3956c25b,0x59f111f1,0x923f82a4,0xab1c5ed5,
    0xd807aa98,0x12835b01,0x243185be,0x550c7dc3,0x72be5d74,0x80deb1fe,0x9bdc06a7,0xc19bf174,
    0xe49b69c1,0xefbe4786,0x0fc19dc6,0x240ca1cc,0x2de92c6f,0x4a7484aa,0x5cb0a9dc,0x76f988da,
    0x983e5152,0xa831c66d,0xb00327c8,0xbf597fc7,0xc6e00bf3,0xd5a79147,0x06ca6351,0x14292967,
    0x27b70a85,0x2e1b2138,0x4d2c6dfc,0x53380d13,0x650a7354,0x766a0abb,0x81c2c92e,0x92722c85,
    0xa2bfe8a1,0xa81a664b,0xc24b8b70,0xc76c51a3,0xd192e819,0xd6990624,0xf40e3585,0x106aa070,
    0x19a4c116,0x1e376c08,0x2748774c,0x34b0bcb5,0x391c0cb3,0x4ed8aa4a,0x5b9cca4f,0x682e6ff3,
    0x748f82ee,0x78a5636f,0x84c87814,0x8cc70208,0x90befffa,0xa4506ceb,0xbef9a3f7,0xc67178f2
};

static int sha256(const unsigned char *msg, size_t len, unsigned char out[32]) {
    if (len > SIZE_MAX - 72u || (uint64_t)len > UINT64_MAX / 8u) {
        return -1; /* padding/bit-uzunlugu tasmasini reddet */
    }
    uint32_t h[8] = {
        0x6a09e667,0xbb67ae85,0x3c6ef372,0xa54ff53a,0x510e527f,0x9b05688c,0x1f83d9ab,0x5be0cd19
    };

    /* Padding: mesaj + 0x80 + sifirlar + 64-bit uzunluk (bit cinsinden), 64-byte blok. */
    size_t total = ((len + 8) / 64 + 1) * 64;   /* padlenmis toplam byte */
    unsigned char block[64];

    for (size_t off = 0; off < total; off += 64) {
        for (size_t i = 0; i < 64; i++) {
            size_t idx = off + i;
            if (idx < len) {
                block[i] = msg[idx];
            } else if (idx == len) {
                block[i] = 0x80;
            } else if (idx >= total - 8) {
                /* Son 8 byte: bit-uzunlugu big-endian. */
                uint64_t bits = (uint64_t)len * 8u;
                unsigned shift = (unsigned)(7 - (idx - (total - 8))) * 8u;
                block[i] = (unsigned char)((bits >> shift) & 0xFFu);
            } else {
                block[i] = 0x00;
            }
        }

        uint32_t w[64];
        for (unsigned i = 0; i < 16; i++) {
            w[i] = ((uint32_t)block[i * 4] << 24) | ((uint32_t)block[i * 4 + 1] << 16) |
                   ((uint32_t)block[i * 4 + 2] << 8) | ((uint32_t)block[i * 4 + 3]);
        }
        for (unsigned i = 16; i < 64; i++) {
            uint32_t s0 = rotr(w[i - 15], 7) ^ rotr(w[i - 15], 18) ^ (w[i - 15] >> 3);
            uint32_t s1 = rotr(w[i - 2], 17) ^ rotr(w[i - 2], 19) ^ (w[i - 2] >> 10);
            w[i] = w[i - 16] + s0 + w[i - 7] + s1;
        }

        uint32_t a = h[0], b = h[1], c = h[2], d = h[3];
        uint32_t e = h[4], f = h[5], g = h[6], hh = h[7];
        for (unsigned i = 0; i < 64; i++) {
            uint32_t S1 = rotr(e, 6) ^ rotr(e, 11) ^ rotr(e, 25);
            uint32_t ch = (e & f) ^ (~e & g);
            uint32_t t1 = hh + S1 + ch + K[i] + w[i];
            uint32_t S0 = rotr(a, 2) ^ rotr(a, 13) ^ rotr(a, 22);
            uint32_t maj = (a & b) ^ (a & c) ^ (b & c);
            uint32_t t2 = S0 + maj;
            hh = g; g = f; f = e; e = d + t1; d = c; c = b; b = a; a = t1 + t2;
        }
        h[0] += a; h[1] += b; h[2] += c; h[3] += d;
        h[4] += e; h[5] += f; h[6] += g; h[7] += hh;
    }

    for (unsigned i = 0; i < 8; i++) {
        out[i * 4]     = (unsigned char)((h[i] >> 24) & 0xFFu);
        out[i * 4 + 1] = (unsigned char)((h[i] >> 16) & 0xFFu);
        out[i * 4 + 2] = (unsigned char)((h[i] >> 8) & 0xFFu);
        out[i * 4 + 3] = (unsigned char)(h[i] & 0xFFu);
    }
    return 0;
}

static void print_hex(const unsigned char *p, size_t n) {
    for (size_t i = 0; i < n; i++) printf("%02x", p[i]);
}

int main(void) {
    unsigned char digest[32];
    const char *msg = "abc";
    if (sha256((const unsigned char *)msg, strlen(msg), digest) != 0) {
        return 1;
    }

    printf("SHA-256(\"abc\") = ");
    print_hex(digest, 32);
    printf("\n");

    /* FIPS 180-4 resmi vektorune karsi self-check. */
    static const unsigned char expected[32] = {
        0xba,0x78,0x16,0xbf,0x8f,0x01,0xcf,0xea,0x41,0x41,0x40,0xde,0x5d,0xae,0x22,0x23,
        0xb0,0x03,0x61,0xa3,0x96,0x17,0x7a,0x9c,0xb4,0x10,0xff,0x61,0xf2,0x00,0x15,0xad
    };
    int ok = (memcmp(digest, expected, 32) == 0);
    printf("NIST test vektoru eslesme: %s\n", ok ? "PASS" : "FAIL");
    return ok ? 0 : 1;
}
