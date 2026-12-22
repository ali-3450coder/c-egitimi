/* qg_target.c - MINI-PROJE hedefi: bir KALITE KAPISINDAN gecirilen kucuk bir parser.
 *
 * quality_gate.sh surucusu, M17.2'nin dogrulanmis araclarini bu dosyaya karsi
 * zincirler:
 *   1) gcc -fanalyzer     -> statik yol analizi (derleme zamani)
 *   2) libFuzzer + ASan   -> otomatik crash girdisi (calisma zamani)
 *   3) -DFIXED yeniden-derleme -> yeniden-fuzz temiz kalir (bug gitti)
 *
 * SUT, decode()'dur: 1 baytlik bir 'count' okur, sonra payload'in o kadar
 * baytini toplar. NAIF, 'count'a gercekten mevcut olan baytlara karsi guvenir;
 * FIXED onu sinirlar. Bug, sonucu *kullanilan* (calisma-zamani sinirli, canli
 * bir toplam) bir OOB *okuma*dir; bu yuzden ASan onu guvenilir sekilde yakalar -
 * geri okunmayan bir OOB yazma optimize edilip elenir ve sanitizer'i asla
 * tetiklemezdi.
 *
 * NAIF: CWE-125 (sinir-disi okuma). */

#include <stdint.h>
#include <stddef.h>
#include <string.h>
#include <stdlib.h>

/* volatile sink: toplami gozlemlenebilir kilar; boylece optimize edici dongu
 * (ve OOB okumasi) olu kod olarak silemez - harness, decode()'un donusunu
 * yok sayar. */
static volatile unsigned g_sink;

void decode(const uint8_t *data, size_t size)
{
    if (size < 1)
        return;

    uint8_t count = data[0];               /* saldirganin bildirdigi kayit sayisi */

    uint8_t *rec = malloc(size);           /* payload kopyasi, tam olarak 'size' bayt */
    if (!rec)
        return;
    memcpy(rec, data, size);

    unsigned acc = 0;
#ifdef FIXED
    /* DUZELTME: gercekten var olan baytlarin otesini asla okuma. */
    for (size_t i = 0; i < count && i < size; i++)
        acc += rec[i];
#else
    /* NAIF: 'count', 'size'i asabilir -> heap-buffer-overflow READ. */
    for (size_t i = 0; i < count; i++)
        acc += rec[i];
#endif

    g_sink = acc;                           /* gozlemlenebilir -> okuma canli kalir */
    free(rec);
}

int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)
{
    decode(data, size);
    return 0;
}
