/* fuzz_target.c - libFuzzer ile surulen, bilerek yerlestirilmis bug'li oyuncak parser.
 *
 * libFuzzer, LLVMFuzzerTestOneInput'u coverage-guided rastgele veriyle cagirir
 * ve bir sanitizer patlayana kadar yeni kod yollarina dogru mutasyon uygular.
 * Burada, bildirilen uzunlugu payload'i asan bir girdi bulur -> ASan
 * heap-buffer-overflow READ. Ardindan libFuzzer, crash'e neden olan tam girdiyi
 * bir crash-<hash> dosyasina yazar: saniyenin cok altinda otomatik bulunan,
 * tekrarlanabilir bir test durumu.
 *
 * Bu, M17.1'deki sanitizer sinirini KAPATIR: "sanitizer temiz dedi" yalnizca senin
 * calistirdigin girdileri kapsar - fuzzer, aklina gelmeyen girdileri uretir.
 *
 * TASARIM NOTU: bug, sonucu *kullanilan* (toplanip karsilastirilan), calisma-
 * zamani sinirli bir OOB *okuma*dir. Bu onemli - sonucu hic okunmayan bir OOB
 * *yazma*, optimize edicinin eledigi olu koddur; dolayisiyla ASan'i asla
 * tetiklemezdi (bu dosyanin ilk taslaginin dustugu tuzak). Sonucu canli olan
 * enstrumante okumalar guvenilir sekilde yakalanir.
 *
 * Derleme: clang -g -O1 -fsanitize=fuzzer,address fuzz_target.c -o fuzz_target
 * Calistir: ./fuzz_target -runs=1000000        (crash olunca durur)
 * NAIF: bir uzunluk baytina, onu payload'a karsi denetlemeden guvenir (CWE-125). */

#include <stdint.h>
#include <stddef.h>
#include <string.h>
#include <stdlib.h>

/* volatile sink: asagidaki dongunun gozlemlenebilir bir yan etkisi olmasini
 * zorlar; boylece optimize edici onu olu kod olarak silemez. Bu olmadan
 * parse()'in sonucu harness tarafindan kullanilmaz -> tum hesap (ve OOB
 * okumasi) elenir ve bug hic tetiklenmez (ilk taslagin dustugu tuzak). */
static volatile unsigned g_sink;

/* tel formati: [type:1][len:1][payload...] ; BUG: 'len', 'size'a karsi denetlenmiyor */
static void parse(const uint8_t *data, size_t size)
{
    if (size < 2)
        return;

    uint8_t len = data[1];                 /* saldirganin bildirdigi payload uzunlugu */

    uint8_t *payload = malloc(size);       /* girdinin birebir kopyasi (sinir icinde) */
    if (!payload)
        return;
    memcpy(payload, data, size);

    /* BUG: yalnizca 'size' bayt varken 'len' bayt oku. len > size ise bu, heap
     * buffer'in otesini okur -> ASan heap-buffer-overflow READ. */
    unsigned sum = 0;
    for (uint8_t i = 0; i < len; i++)
        sum += payload[i];                 /* <- len > size iken OOB okuma */

    g_sink = sum;                          /* gozlemlenebilir -> dongu olu degil */
    free(payload);
}

int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)
{
    parse(data, size);
    return 0;                              /* libFuzzer 0 doner ister */
}
