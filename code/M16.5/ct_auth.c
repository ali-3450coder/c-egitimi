/* ct_auth.c — M16.5 Bolum 11 MINI-PROJE: sabit-zamanli MAC (token) dogrulama.
 *
 * ETIK CERCEVE (Bolum 12): savunma amacli; kendi token dogrulamamizi yan-kanala direncli
 * yapmak. Saldiri araci degil.
 *
 * SENARYO: Sunucu, istemcinin gonderdigi token'i HMAC-SHA256 ile dogrular. Klasik hata:
 * beklenen MAC ile gelen MAC'i `memcmp` ile karsilastirmak. memcmp erken doner ->
 * saldirgan MAC'i byte-byte tahmin ederken sure farkini olcup gecerli MAC'i FORGE eder
 * (timing attack on MAC — Bolum 8). Bu, gercek dunyada tekrar tekrar gorulmus bir sinif
 * (KeyczarPy 2009, sayisiz web framework HMAC-dogrulama bug'i).
 *
 * COZUM: MAC karsilastirmasi ct_equal ile SABIT ZAMANLI; sirlar secure_wipe ile silinir.
 * Modul: SHA-256 (sha256_edu.c'den, egitim amacli) -> HMAC-SHA256 -> ct_equal dogrulama.
 *
 * DOGRULAMA: HMAC-SHA256 RFC 4231 Test Case 2'ye karsi self-check:
 *   Key="Jefe", Data="what do ya want for nothing?"
 *   -> 5bdcc146bf60754e6a042426089575c75a003f089d2739839dec58b964ec3843
 *
 * Build: gcc -std=c17 -D_DEFAULT_SOURCE -Wall -Wextra -Werror -Wpedantic -Wshadow -Wconversion
 *            ct_auth.c -o ct_auth
 */
#include <stdio.h>
#include <string.h>
#include <stdint.h>
#include <stddef.h>

/* ---- SHA-256 (egitim amacli; uretimde kutuphane kullan — bkz sha256_edu.c) ---- */
static uint32_t rotr(uint32_t x, unsigned n) { return (x >> n) | (x << (32u - n)); }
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
static void wipe_volatile(void *p, size_t n) {
    volatile unsigned char *vp = (volatile unsigned char *)p;
    while (n--) {
        *vp++ = 0;
    }
}

static void secure_wipe(void *p, size_t n) {
#if ((defined(__GLIBC__) && ((__GLIBC__ > 2) || (__GLIBC__ == 2 && __GLIBC_MINOR__ >= 25))) && \
     (defined(_DEFAULT_SOURCE) || defined(_BSD_SOURCE) || defined(_GNU_SOURCE))) || \
    defined(__FreeBSD__) || defined(__OpenBSD__) || defined(__NetBSD__)
    explicit_bzero(p, n);
#else
    wipe_volatile(p, n);
#endif
}

static int sha256(const unsigned char *msg, size_t len, unsigned char out[32]) {
    if (len > SIZE_MAX - 72u || (uint64_t)len > UINT64_MAX / 8u) {
        return -1; /* padding/bit-uzunlugu tasmasini reddet */
    }
    uint32_t h[8] = {0x6a09e667,0xbb67ae85,0x3c6ef372,0xa54ff53a,0x510e527f,0x9b05688c,0x1f83d9ab,0x5be0cd19};
    size_t total = ((len + 8) / 64 + 1) * 64;
    unsigned char block[64];
    uint32_t w[64];
    for (size_t off = 0; off < total; off += 64) {
        for (size_t i = 0; i < 64; i++) {
            size_t idx = off + i;
            if (idx < len) block[i] = msg[idx];
            else if (idx == len) block[i] = 0x80;
            else if (idx >= total - 8) {
                uint64_t bits = (uint64_t)len * 8u;
                unsigned shift = (unsigned)(7 - (idx - (total - 8))) * 8u;
                block[i] = (unsigned char)((bits >> shift) & 0xFFu);
            } else block[i] = 0x00;
        }
        for (unsigned i = 0; i < 16; i++)
            w[i] = ((uint32_t)block[i*4]<<24)|((uint32_t)block[i*4+1]<<16)|((uint32_t)block[i*4+2]<<8)|((uint32_t)block[i*4+3]);
        for (unsigned i = 16; i < 64; i++) {
            uint32_t s0 = rotr(w[i-15],7)^rotr(w[i-15],18)^(w[i-15]>>3);
            uint32_t s1 = rotr(w[i-2],17)^rotr(w[i-2],19)^(w[i-2]>>10);
            w[i] = w[i-16]+s0+w[i-7]+s1;
        }
        uint32_t a=h[0],b=h[1],c=h[2],d=h[3],e=h[4],f=h[5],g=h[6],hh=h[7];
        for (unsigned i = 0; i < 64; i++) {
            uint32_t S1=rotr(e,6)^rotr(e,11)^rotr(e,25), ch=(e&f)^(~e&g);
            uint32_t t1=hh+S1+ch+K[i]+w[i];
            uint32_t S0=rotr(a,2)^rotr(a,13)^rotr(a,22), maj=(a&b)^(a&c)^(b&c);
            uint32_t t2=S0+maj;
            hh=g;g=f;f=e;e=d+t1;d=c;c=b;b=a;a=t1+t2;
        }
        h[0]+=a;h[1]+=b;h[2]+=c;h[3]+=d;h[4]+=e;h[5]+=f;h[6]+=g;h[7]+=hh;
    }
    for (unsigned i = 0; i < 8; i++) {
        out[i*4]=(unsigned char)((h[i]>>24)&0xFFu); out[i*4+1]=(unsigned char)((h[i]>>16)&0xFFu);
        out[i*4+2]=(unsigned char)((h[i]>>8)&0xFFu); out[i*4+3]=(unsigned char)(h[i]&0xFFu);
    }
    /* Anahtar/mesaj turevi ara yigin tamponlarini temizle. */
    secure_wipe(block, sizeof block);
    secure_wipe(w, sizeof w);
    secure_wipe(h, sizeof h);
    return 0;
}

/* ---- HMAC-SHA256 (RFC 2104) ---- */
#define HMAC_MAX_MSG 4096u

/* Basarida 0, mlen > HMAC_MAX_MSG veya hash hatasinda -1 doner. */
static int hmac_sha256(const unsigned char *key, size_t klen,
                       const unsigned char *msg, size_t mlen, unsigned char out[32]) {
    if (mlen > HMAC_MAX_MSG) {
        return -1; /* sessizce kesmek yerine asiri uzun girdiyi reddet */
    }
    if ((klen > 0 && key == NULL) || (mlen > 0 && msg == NULL) || out == NULL) {
        return -1;
    }

    int rc = -1;
    unsigned char k[64];
    unsigned char ipad[64], opad[64];
    unsigned char inner_in[64 + HMAC_MAX_MSG];
    unsigned char inner[32];
    unsigned char outer_in[64 + 32];

    memset(k, 0, sizeof k);
    memset(ipad, 0, sizeof ipad);
    memset(opad, 0, sizeof opad);
    memset(inner_in, 0, sizeof inner_in);
    memset(inner, 0, sizeof inner);
    memset(outer_in, 0, sizeof outer_in);

    if (klen > 64) {
        if (sha256(key, klen, k) != 0) {
            goto cleanup;
        }
    } else if (klen > 0) {
        memcpy(k, key, klen);
    }
    for (int i = 0; i < 64; i++) { ipad[i] = k[i] ^ 0x36; opad[i] = k[i] ^ 0x5c; }

    /* inner = H(ipad || msg) */
    memcpy(inner_in, ipad, 64);
    if (mlen > 0) {
        memcpy(inner_in + 64, msg, mlen);
    }
    if (sha256(inner_in, 64 + mlen, inner) != 0) {
        goto cleanup;
    }

    /* out = H(opad || inner) */
    memcpy(outer_in, opad, 64);
    memcpy(outer_in + 64, inner, 32);
    if (sha256(outer_in, 96, out) != 0) {
        goto cleanup;
    }
    rc = 0;

cleanup:
    /* Tum sir tasiyan ara tamponlari temizle. */
    secure_wipe(k, sizeof k);
    secure_wipe(ipad, sizeof ipad);
    secure_wipe(opad, sizeof opad);
    secure_wipe(inner_in, sizeof inner_in);
    secure_wipe(inner, sizeof inner);
    secure_wipe(outer_in, sizeof outer_in);
    return rc;
}

/* Sabit-zamanli MAC dogrulama.
 * Donen: 1 == esit, 0 == farkli. Erken cikis YOK (ct_compare.c).
 * Not: solutions/M16.5/ct_util.c icindeki ct_diff() 0 == esit, 1 == farkli doner. */
static int ct_equal(const unsigned char *a, const unsigned char *b, size_t n) {
    volatile unsigned char diff = 0;
    for (size_t i = 0; i < n; i++) diff = (unsigned char)(diff | (unsigned char)(a[i] ^ b[i]));
    return (diff == 0) ? 1 : 0;
}

int main(void) {
    /* 1) RFC 4231 Test Case 2 ile HMAC dogrulugunu kanitla. */
    unsigned char mac[32];
    if (hmac_sha256((const unsigned char *)"Jefe", 4,
                    (const unsigned char *)"what do ya want for nothing?", 28, mac) != 0) {
        printf("HMAC-SHA256 RFC 4231 TC2 failed\n");
        return 1;
    }
    static const unsigned char rfc[32] = {
        0x5b,0xdc,0xc1,0x46,0xbf,0x60,0x75,0x4e,0x6a,0x04,0x24,0x26,0x08,0x95,0x75,0xc7,
        0x5a,0x00,0x3f,0x08,0x9d,0x27,0x39,0x83,0x9d,0xec,0x58,0xb9,0x64,0xec,0x38,0x43
    };
    int tc2_ok = ct_equal(mac, rfc, 32);
    printf("HMAC-SHA256 RFC 4231 TC2 eslesme: %s\n", tc2_ok ? "PASS" : "FAIL");

    /* 2) Token dogrulama akisi (constant-time). */
    const unsigned char *api_key = (const unsigned char *)"server-shared-secret-key";
    const char *payload = "user=alice;exp=1700000000";
    unsigned char expected[32];
    if (hmac_sha256(api_key, strlen((const char *)api_key),
                    (const unsigned char *)payload, strlen(payload), expected) != 0) {
        secure_wipe(mac, sizeof mac);
        return 1;
    }

    /* Istemci dogru token'i gonderirse: */
    unsigned char client_good[32];
    memcpy(client_good, expected, 32);
    int good_ok = ct_equal(expected, client_good, 32);
    printf("gecerli token  -> dogrulama = %s (ct_equal)\n", good_ok ? "KABUL" : "RED");

    /* Saldirgan uydurma token gonderirse: */
    unsigned char client_bad[32];
    memset(client_bad, 0x00, 32);
    int bad_rejected = !ct_equal(expected, client_bad, 32);
    printf("sahte token    -> dogrulama = %s (ct_equal, sure sabit -> forge edilemez)\n",
           bad_rejected ? "RED" : "KABUL");

    /* 3) Asiri uzun mesaj sessizce kesilmeden reddedilmeli. */
    static unsigned char huge_msg[HMAC_MAX_MSG + 1];
    unsigned char dummy_mac[32];
    int huge_rejected = (hmac_sha256(api_key, strlen((const char *)api_key),
                                     huge_msg, sizeof huge_msg, dummy_mac) == -1);
    printf("oversized msg  -> %s\n", huge_rejected ? "PASS (rejected)" : "FAIL");

    secure_wipe(mac, sizeof mac);
    secure_wipe(expected, sizeof expected);
    secure_wipe(client_good, sizeof client_good);
    return (tc2_ok && good_ok && bad_rejected && huge_rejected) ? 0 : 1;
}
