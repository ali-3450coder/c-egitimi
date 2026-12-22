/* fuzz_harness.c - Sv4: GUVEN insa eden, yeniden kullanilabilir bir libFuzzer harness'i.
 *
 * Fuzzing yalnizca bug BULMAK icin degildir - SERTLESTIRILMIS bir fonksiyona
 * karsi calistirildiginda saglamligi kanitlar: ASan altinda yuz binlerce
 * dusmanca girdi, sifir crash. Bu, M17.1'deki sanitizer sinirinin ("temiz demek yalnizca
 * senin calistirdigin girdiler demektir") yapici yanitidir: fuzzer, senin
 * uretmedigin girdileri uretir.
 *
 * SUT (test edilen sistem), sinirli ve denetlenen bir tamsayi parser'idir (M02
 * parse_u32 fikri): HERHANGI bir bayt dizisi icin - gecerli ya da cop - asla
 * crash etmemeli.
 *
 * Derleme: clang -g -O1 -fsanitize=fuzzer,address fuzz_harness.c -o fuzz_harness
 * Calistir: ./fuzz_harness -runs=200000        (beklenen: Done, crash yok)
 * [PLATFORM: Linux; libFuzzer = clang] */

#include <stdint.h>
#include <stddef.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>

/* Sertlestirilmis: sinirli kopya + NUL-sonlandirma + tam errno/aralik denetimi. */
static int safe_parse_u32(const uint8_t *data, size_t size, uint32_t *out)
{
    char tmp[16];
    if (size == 0 || size >= sizeof tmp)     /* bos / cok uzun olani reddet */
        return -1;

    memcpy(tmp, data, size);
    tmp[size] = '\0';                         /* strtoul bir C string'i ister */

    errno = 0;
    char *end;
    unsigned long v = strtoul(tmp, &end, 10);
    if (errno != 0 || end == tmp || *end != '\0' || v > 0xFFFFFFFFUL)
        return -1;                            /* sayisal-olmayan / overflow / artik karakter */

    *out = (uint32_t)v;
    return 0;
}

int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)
{
    uint32_t out;
    (void)safe_parse_u32(data, size, &out);   /* herhangi bir girdide asla crash etmemeli */
    return 0;
}
