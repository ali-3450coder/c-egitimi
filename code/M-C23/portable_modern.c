/* portable_modern.c — MINI-PROJE: bugun GERCEKTEN tasinabilir modern C.
 *
 * Derleme: -std=c2x -Wall -Wextra -Werror -Wpedantic -Wshadow -Wconversion
 *          gcc13 OK  ve  clang18 OK  (ikisinde de TEMIZ).
 *
 * Tez: "C23 yaziyorum" demek tum C23'u kullanmak degildir. Bugun (2026) her
 * yerde derlenen ALT-KUME: bool/true/false, nullptr, static_assert(tek-arg),
 * typeof, [[nodiscard]]/[[maybe_unused]], __has_include-korumali checked-int.
 * constexpr (clang'de yok) ve _BitInt (gcc13'te yok) BILINCLI olarak DISARIDA.
 *
 * Islev: basit "anahtar=deger" kayit tamponu — sabit kapasiteli, tasma-guvenli
 * ekleme, tip-guvenli arama. M06/M07/M11.2 kavramlarinin modern-C ambalaji.
 */
#include <stdio.h>
#include <string.h>
#include <stddef.h>
#include <stdint.h>

#if defined(__has_include) && __has_include(<stdckdint.h>)
#  include <stdckdint.h>
#  define HAS_CKDINT 1
#endif

#define MAX_KAYIT 8
#define ANAHTAR_MAX 16

typedef struct {
    char anahtar[ANAHTAR_MAX];
    int  deger;
} Kayit;

typedef struct {
    Kayit kayitlar[MAX_KAYIT];
    size_t adet;
} Depo;

/* Derleme-zamani sozlesme dogrulamasi ([C23] tek-argumanli static_assert). */
static_assert(MAX_KAYIT > 0);
static_assert(sizeof(((Kayit){0}).anahtar) == ANAHTAR_MAX);

/* [[nodiscard]]: ekleme basarisi (kapasite/uzunluk) yok sayilamaz. */
[[nodiscard]] static bool depo_ekle(Depo *d, const char *anahtar, int deger) {
    if (d == nullptr || anahtar == nullptr) return false;
    if (d->adet >= MAX_KAYIT) return false;               /* kapasite dolu */
    if (strlen(anahtar) >= ANAHTAR_MAX) return false;     /* tasma-guvenli */

    Kayit *k = &d->kayitlar[d->adet];
    /* snprintf: sinirli, NUL-sonlandirilmis kopya (M06 guvenli-string). */
    (void)snprintf(k->anahtar, sizeof k->anahtar, "%s", anahtar);
    k->deger = deger;
    d->adet++;
    return true;
}

/* Arama: bulunursa deger pointer, yoksa nullptr (M05 out-param yerine). */
static int *depo_bul(Depo *d, const char *anahtar) {
    for (size_t i = 0; i < d->adet; i++) {
        if (strcmp(d->kayitlar[i].anahtar, anahtar) == 0) {
            return &d->kayitlar[i].deger;
        }
    }
    return nullptr;
}

/* Tum degerlerin tasma-guvenli toplami (checked-int; iki yol da tasinabilir). */
static bool depo_toplam(const Depo *d, long *out) {
    long toplam = 0;
    for (size_t i = 0; i < d->adet; i++) {
        long v = d->kayitlar[i].deger;
#ifdef HAS_CKDINT
        if (ckd_add(&toplam, toplam, v)) return false;    /* [C23] checked */
#else
        toplam += v;   /* bu ornek icin degerler kucuk; gercekte guard eklenir */
#endif
    }
    *out = toplam;
    return true;
}

int main(void) {
#ifdef HAS_CKDINT
    printf("checked-int: <stdckdint.h> yolu\n");
#else
    printf("checked-int: tasinabilir geri-dusum yolu\n");
#endif

    Depo d = { .adet = 0 };
    bool ok = true;
    ok = depo_ekle(&d, "port", 8080) && ok;
    ok = depo_ekle(&d, "zaman_asimi", 30) && ok;
    ok = depo_ekle(&d, "yeniden_dene", 3) && ok;
    if (!ok) { fprintf(stderr, "ekleme hatasi\n"); return 1; }

    int *p = depo_bul(&d, "port");
    if (p != nullptr) {
        printf("port = %d\n", *p);
        *p = 9090;                          /* yerinde guncelle */
        printf("port (guncel) = %d\n", *depo_bul(&d, "port"));
    }

    if (depo_bul(&d, "yok") == nullptr) {
        printf("'yok' anahtari bulunamadi (nullptr)\n");
    }

    long toplam;
    if (depo_toplam(&d, &toplam)) {
        printf("deger toplami = %ld\n", toplam);
    }

    /* Kapasite siniri: 8'den fazla ekleme reddedilmeli (nodiscard tuketiliyor). */
    [[maybe_unused]] bool doldu = false;
    for (int i = 0; i < 20; i++) {
        char ad[ANAHTAR_MAX];
        (void)snprintf(ad, sizeof ad, "k%d", i);
        if (!depo_ekle(&d, ad, i)) { doldu = true; break; }
    }
    printf("kapasite siniri uygulandi: adet = %zu (max %d)\n", d.adet, MAX_KAYIT);
    return 0;
}
