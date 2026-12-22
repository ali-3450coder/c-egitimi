/* ctest.h — minimal, yalnizca-header bir birim-test cercevesi (~30 satir).
 *
 * NEDEN elle yazildi: CMocka / Unity / Check (production cerceveleri, Bolum 10) bu
 * ortamda kurulu degil; bu yuzden xUnit mekanigini sifirdan kurariz - tumuyle
 * anlasilacak kadar kucuk ve gercekten calisir. Gercek bir projede Unity'yi
 * (tek .c/.h) ic-icine gomer ya da CMocka baglarsin; SOZLESME ozdestir:
 * assertion'lar pass/fail sayar ve herhangi bir basarisizlikta surec sifir-disi
 * cikar; boylece `make test` (ve CI) build'i basarisiz kilar.
 *
 * Kullanim:
 *   static void test_x(void) { ASSERT_EQ_INT(2+2, 4); }
 *   int main(void) { RUN_TEST(test_x); return CTEST_REPORT(); }
 * [PLATFORM: tasinabilir ISO C17] */

#ifndef CTEST_H
#define CTEST_H

#include <stdio.h>

static int ctest_pass = 0;
static int ctest_fail = 0;

#define ASSERT_TRUE(cond)                                                    \
    do {                                                                     \
        if (cond) {                                                          \
            ctest_pass++;                                                    \
        } else {                                                             \
            ctest_fail++;                                                    \
            fprintf(stderr, "  FAIL %s:%d: ASSERT_TRUE(%s)\n",               \
                    __FILE__, __LINE__, #cond);                             \
        }                                                                    \
    } while (0)

#define ASSERT_EQ_INT(a, b)                                                  \
    do {                                                                     \
        long _a = (long)(a);                                                 \
        long _b = (long)(b);                                                 \
        if (_a == _b) {                                                      \
            ctest_pass++;                                                    \
        } else {                                                             \
            ctest_fail++;                                                    \
            fprintf(stderr, "  FAIL %s:%d: %s == %s  (%ld != %ld)\n",        \
                    __FILE__, __LINE__, #a, #b, _a, _b);                    \
        }                                                                    \
    } while (0)

#define ASSERT_STR_EQ(a, b)                                                  \
    do {                                                                     \
        if (ctest_streq((a), (b))) {                                         \
            ctest_pass++;                                                    \
        } else {                                                             \
            ctest_fail++;                                                    \
            fprintf(stderr, "  FAIL %s:%d: \"%s\" == \"%s\"\n",              \
                    __FILE__, __LINE__, (a), (b));                          \
        }                                                                    \
    } while (0)

#define RUN_TEST(fn)                                                         \
    do {                                                                     \
        printf("RUN  %s\n", #fn);                                            \
        fn();                                                                \
    } while (0)

/* Raporla ve bir surec cikis kodu ver: 0 tumu-gecti, 1 herhangi-basarisiz. */
#define CTEST_REPORT()                                                       \
    (printf("\n%d passed, %d failed\n", ctest_pass, ctest_fail),             \
     ctest_fail == 0 ? 0 : 1)

/* header'in <string.h> surprizleri getirmemesi icin minik yerel strcmp==0 yardimcisi */
static inline int ctest_streq(const char *a, const char *b)
{
    while (*a != '\0' && *a == *b) {
        a++;
        b++;
    }
    return *a == *b;
}

#endif /* CTEST_H */
