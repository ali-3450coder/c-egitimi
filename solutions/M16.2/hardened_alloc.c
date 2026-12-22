/* hardened_alloc.c — M16.2 mini-proje: savunmaci bir tahsis katmani (exploit->patch).
 *
 * ETIK CERCEVE (Bolum 12): savunmaci muhendislik. Bu, heap_overflow.c /
 * uaf_hijack.c / double_free_key.c'ye yapici cevaptir: malloc uzerine, o exploit
 * primitiflerinin her birini TESPIT EDILMIS, kontrol altina alinmis bir hataya
 * ceviren ince bir sarmalayici.
 *
 * Tasarim (defense-in-depth, GrapheneOS hardened_malloc ve glibc'nin kendi
 * kontrolleri gibi gercek sertlestirilmis allocator'lari yansitir):
 *   [ header: magic | size | on canary | pad ] [ kullanici verisi ] [ kuyruk canary ]
 *   hepsi TEK malloc'ta, boylece canary yazmalari sinir-ici kalir (yapisi geregi ASan-temiz).
 *
 *   1. Heap overflow  -> kuyruk canary bozulur, free'de yakalanir (heap_overflow.c).
 *   2. Use-after-free / double-free -> free'de magic silinir + bellek zehirlenir,
 *      boylece ikinci bir free ya da free-edilmis nesne incelemesi tespit edilir
 *      (uaf_hijack.c, double_free_key.c). Bu, glibc'nin tcache key fikrini yansitir (Bolum 4).
 *   3. Dizi boyutlamasinda integer overflow -> kontrollu carpma reddeder
 *      (int_overflow_chain.c; M07.1'den calloc sozlesmesi).
 *
 * Gercek bir allocator canary'leri surec-basi ve tahsis-basi rastgelelestirir; biz
 * baslangicta tek bir rastgele deger turetiriz. Bir bozulmayi raporlayip abort()
 * etmek guvenli politikadir: bozuk bir heap ile asla devam etme.
 *
 * Build: gcc -std=c17 -Wall -Wextra -Werror -Wpedantic -Wshadow -Wconversion
 *            hardened_alloc.c -o hardened_alloc        (ASan/UBSan altinda da temiz)
 */
#include <stdatomic.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include <time.h>

#define HA_MAGIC   0x48415f4f4b3fULL      /* canli bir tahsis icin "HA_OK?" isareti */
#define HA_FREED   0x48415f465245ULL      /* free sonrasi "HA_FRE" isareti (zehir etiketi) */

typedef struct {
    uint64_t magic;        /* canli / free / cop ayirici */
    uint64_t size;         /* kullanici-istegi boyut */
    uint64_t canary;       /* on guard */
    uint64_t _pad;         /* header'i 32 bayt tut -> kullanici bolgesi 16-hizali */
} ha_header;

#define HA_CANARY_LEN 8u

/* Surec-capinda tek rastgele canary; thread-safe tek-seferlik baslatma.
 * Gercek allocator'lar tahsis basina da rastgelelestirir. */
static uint64_t ha_canary_value(void) {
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
static void ha_poison(void *p, size_t n) {
    volatile unsigned char *vp = (volatile unsigned char *)p;
    for (size_t i = 0; i < n; i++) {
        vp[i] = 0xDEu;
    }
}

/* Tasma-kontrollu dizi boyutu (calloc sozlesmesi, M07.1). Tasmada 0 doner. */
static size_t ha_checked_mul(size_t count, size_t size) {
    if (size != 0 && count > SIZE_MAX / size) {
        return 0;          /* tasardi: reddet */
    }
    return count * size;
}

void *hardened_alloc(size_t size) {
    if (size == 0 || size > SIZE_MAX - sizeof(ha_header) - HA_CANARY_LEN) {
        return NULL;
    }
    size_t total = sizeof(ha_header) + size + HA_CANARY_LEN;
    unsigned char *base = malloc(total);
    if (!base) {
        return NULL;
    }
    ha_header *h = (ha_header *)base;
    uint64_t canary = ha_canary_value();
    h->magic  = HA_MAGIC;
    h->size   = size;
    h->canary = canary;
    h->_pad   = 0;

    unsigned char *user = base + sizeof(ha_header);
    /* Kuyruk canary bayt-bayt kopyalanir (user+size hizasiz olabilir). */
    memcpy(user + size, &canary, HA_CANARY_LEN);
    return user;
}

void *hardened_alloc_array(size_t count, size_t size) {
    size_t bytes = ha_checked_mul(count, size);
    if (bytes == 0) {
        return NULL;       /* tasma ya da sifir-boyut: reddet (int_overflow_chain.c cozumu) */
    }
    return hardened_alloc(bytes);
}

/* Guard'lari dogrula, zehirle ve free et. Herhangi bir bozulmada abort(): bozuk
 * bir heap ile asla devam etmek guvenli degil. */
void hardened_free(void *user_ptr) {
    if (!user_ptr) {
        return;            /* free(NULL) bir no-op'tur, standarda uygun */
    }
    unsigned char *user = user_ptr;
    ha_header *h = (ha_header *)(user - sizeof(ha_header));

    if (h->magic == HA_FREED) {
        fprintf(stderr, "hardened_free: DOUBLE-FREE or use-after-free detected\n");
        abort();
    }
    if (h->magic != HA_MAGIC) {
        fprintf(stderr, "hardened_free: invalid or corrupted header (magic=0x%llx)\n",
                (unsigned long long)h->magic);
        abort();
    }

    uint64_t trailing;
    memcpy(&trailing, user + h->size, HA_CANARY_LEN);
    if (trailing != h->canary) {
        fprintf(stderr, "hardened_free: HEAP OVERFLOW detected "
                        "(canary 0x%llx != 0x%llx)\n",
                (unsigned long long)trailing, (unsigned long long)h->canary);
        abort();
    }

    /* Zehirle: magic'i temizle ve kullanici verisini ov ki bir UAF bariz cop
     * okusun ve ikinci bir free yukaridaki HA_FREED kontrolunce yakalansin. */
    h->magic = HA_FREED;
    ha_poison(user, (size_t)h->size);
    free(h);
}

/* ---- gosterim: her saldiri primitifi tespit edilmis bir hataya cevrildi ---- */

static void demo_normal(void) {
    char *p = hardened_alloc(16);
    if (!p) { perror("hardened_alloc"); return; }
    memcpy(p, "hello", 6);
    printf("[normal ] alloc+use+free of \"%s\": ", p);
    hardened_free(p);
    printf("clean\n");
}

static void demo_array_overflow_rejected(void) {
    /* int_overflow_chain.c girdisi: sarmak yerine reddedilir. */
    void *p = hardened_alloc_array(SIZE_MAX / sizeof(int) + 3, sizeof(int));
    printf("[intovf ] array alloc with overflowing count: %s\n",
           p ? "ALLOCATED (bug!)" : "rejected");
    hardened_free(p);
}

int main(void) {
    demo_normal();
    demo_array_overflow_rejected();

    /* Overflow + double-free demolari tasarim geregi abort() eder; bu yuzden
     * varsayilan calistirmayi ASan/valgrind-temiz tutmak icin bir env degiskeniyle
     * korunan ayri calistirilabilir yollar olarak gosterilir. */
    const char *mode = getenv("HA_DEMO");
    if (mode && strcmp(mode, "overflow") == 0) {
        char *p = hardened_alloc(16);
        if (p) { memset(p, 'A', 17); hardened_free(p); }   /* 1 tasma -> canary yakalar */
    } else if (mode && strcmp(mode, "double") == 0) {
        char *p = hardened_alloc(16);
        if (p) { hardened_free(p); hardened_free(p); }     /* HA_FREED yakalar */
    } else {
        printf("[hint   ] HA_DEMO=overflow or HA_DEMO=double to see the aborts\n");
    }
    return 0;
}
