/* guard.h — memkit capstone: sertlestirilmis, genel-amacli bir allocator.
 *
 * malloc uzerine, klasik heap exploit primitiflerini (M16.2) TESPIT EDILMIS,
 * kontrol altina alinmis hatalara ceviren ince bir savunma katmani:
 *   [ header: magic | size | canary | pad ] [ kullanici verisi ] [ kuyruk canary ]
 * hepsi TEK malloc'ta, boylece guard yazmalari sinir-ici kalir (tasarim geregi
 * ASan-temiz).
 *   - heap overflow            -> kuyruk canary uyusmazligi, free'de yakalanir
 *   - use-after-free / double-free -> free'de magic silinir + bellek zehirlenir
 *   - integer overflow boyutlama -> kontrollu carpma reddeder (calloc sozlesmesi)
 * Bozulma politikasi: stderr'e raporla ve abort() - bozuk bir heap ile calismaya
 * devam etmek asla guvenli degildir. M16.2 hardened_alloc'u yeniden-kullanilabilir
 * bir modul haline olgunlastirir. [PLATFORM: hosted ISO C17] */
#ifndef MEMKIT_GUARD_H
#define MEMKIT_GUARD_H

#include <stddef.h>

/* 'size' kullanilabilir bayt tahsis et, korumali. size==0 ya da OOM'da NULL doner. */
void *guard_alloc(size_t size);

/* count*size baytlik bir dizi tahsis et, korumali. Carpim tasacaksa (reddedilir,
 * sarilmaz) ya da OOM'da NULL doner. */
void *guard_alloc_array(size_t count, size_t size);

/* Korumali bir isaretciyi free et. Once guard'lari dogrular; herhangi bir
 * bozulmada abort eder. free(NULL) bir no-op'tur, standarda uygun. */
void guard_free(void *user_ptr);

#endif /* MEMKIT_GUARD_H */
