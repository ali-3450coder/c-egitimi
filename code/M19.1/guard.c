/* guard.c — guard.h'deki sertlestirilmis allocator'in implementasyonu.
 *
 * Gercek sertlestirilmis allocator'lari yansitir (GrapheneOS hardened_malloc,
 * glibc'nin kendi tcache-key fikri): metadata magic + on/kuyruk canary'ler +
 * free-zehirleme. Gercek bir allocator canary'leri tahsis-basi rastgelelestirir
 * ve metadata'yi hat-disi saklar; burada surec-capinda tek bir canary turetiriz
 * ve bagimsizlik-siz, tumuyle calistirilabilir bir lab icin metadata'yi hat-ici
 * tutariz. M19.1 Bolum 5 (M16.2'yi olgunlastirir). */
#include "guard.h"
#include <stdatomic.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include <time.h>

#define GUARD_MAGIC 0x48415f4f4b3fULL    /* bir tahsis icin "canli" isareti */
#define GUARD_FREED 0x48415f465245ULL    /* free sonrasi zehir isareti      */
#define GUARD_CANARY_LEN 8u

typedef struct {
    uint64_t magic;        /* canli / free / cop ayirici                     */
    uint64_t size;         /* kullanici-istegi boyut                         */
    uint64_t canary;       /* on guard                                       */
    uint64_t _pad;         /* header'i 32 bayt tut -> kullanici bolgesi 16-hizali */
} guard_header;

/* Surec-capinda tek rastgele canary; thread-safe tek-seferlik baslatma.
 * Gercek allocator'lar tahsis basina rastgelelestirir. */
static uint64_t guard_canary_value(void)
{
    static _Atomic uint64_t cached = 0;
    uint64_t value = atomic_load_explicit(&cached, memory_order_acquire);
    if (value == 0) {
        /* Birkac entropi-imsi kaynak karistir; gercek kod getrandom(2) kullanir. */
        uint64_t seed = (uint64_t)time(NULL)
                      ^ ((uint64_t)(uintptr_t)&value * 0x9E3779B97F4A7C15ULL);
        seed |= 1u;        /* sifir sentinel'den kacin */
        uint64_t expected = 0;
        if (atomic_compare_exchange_strong_explicit(
                &cached, &expected, seed,
                memory_order_release, memory_order_acquire)) {
            value = seed;
        } else {
            value = expected;
        }
    }
    return value;
}

/* Derleyicinin free() oncesi zehirlemeyi silmemesi icin volatile yardimci. */
static void guard_poison(void *p, size_t n)
{
    volatile unsigned char *vp = (volatile unsigned char *)p;
    for (size_t i = 0; i < n; i++) {
        vp[i] = 0xDEu;
    }
}

/* Tasma-kontrollu dizi boyutu (calloc sozlesmesi, M07.1). 0 tasmayi bildirir. */
static size_t guard_checked_mul(size_t count, size_t size)
{
    if (size != 0 && count > SIZE_MAX / size) {
        return 0;
    }
    return count * size;
}

void *guard_alloc(size_t size)
{
    if (size == 0 || size > SIZE_MAX - sizeof(guard_header) - GUARD_CANARY_LEN) {
        return NULL;
    }
    size_t total = sizeof(guard_header) + size + GUARD_CANARY_LEN;
    unsigned char *base = malloc(total);
    if (base == NULL) {
        return NULL;
    }
    guard_header *h = (guard_header *)base;
    uint64_t canary = guard_canary_value();
    h->magic  = GUARD_MAGIC;
    h->size   = size;
    h->canary = canary;
    h->_pad   = 0;

    unsigned char *user = base + sizeof(guard_header);
    /* Kuyruk canary bayt-bayt kopyalanir (user+size hizasiz olabilir). */
    memcpy(user + size, &canary, GUARD_CANARY_LEN);
    return user;
}

void *guard_alloc_array(size_t count, size_t size)
{
    size_t bytes = guard_checked_mul(count, size);
    if (bytes == 0) {
        return NULL;       /* tasma ya da sifir-boyut: reddet */
    }
    return guard_alloc(bytes);
}

void guard_free(void *user_ptr)
{
    if (user_ptr == NULL) {
        return;            /* free(NULL) bir no-op'tur */
    }
    unsigned char *user = user_ptr;
    guard_header *h = (guard_header *)(user - sizeof(guard_header));

    if (h->magic == GUARD_FREED) {
        fprintf(stderr, "guard_free: DOUBLE-FREE or use-after-free detected\n");
        abort();
    }
    if (h->magic != GUARD_MAGIC) {
        fprintf(stderr, "guard_free: invalid or corrupted header (magic=0x%llx)\n",
                (unsigned long long)h->magic);
        abort();
    }

    uint64_t trailing;
    memcpy(&trailing, user + h->size, GUARD_CANARY_LEN);
    if (trailing != h->canary) {
        fprintf(stderr, "guard_free: HEAP OVERFLOW detected (canary 0x%llx != 0x%llx)\n",
                (unsigned long long)trailing, (unsigned long long)h->canary);
        abort();
    }

    /* Zehirle: magic'i temizle ve kullanici verisini ov ki bir UAF bariz cop
     * okusun ve ikinci bir free yukaridaki GUARD_FREED kontrolunce yakalansin. */
    h->magic = GUARD_FREED;
    guard_poison(user, (size_t)h->size);
    free(h);
}
