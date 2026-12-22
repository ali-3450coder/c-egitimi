/* ctest.h — minimal, yalnizca-header xUnit cercevesi, M18'den devsirildi.
 * Assertion'lar pass/fail sayar; herhangi bir basarisizlikta surec sifir-disi
 * cikar; boylece `make test` (ve CI) build'i basarisiz kilar. [PLATFORM: tasinabilir ISO C17] */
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
                    __FILE__, __LINE__, #cond);                              \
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
                    __FILE__, __LINE__, #a, #b, _a, _b);                     \
        }                                                                    \
    } while (0)

#define RUN_TEST(fn)                                                         \
    do {                                                                     \
        printf("RUN  %s\n", #fn);                                            \
        fn();                                                                \
    } while (0)

#define CTEST_REPORT()                                                       \
    (printf("\n%d passed, %d failed\n", ctest_pass, ctest_fail),             \
     ctest_fail == 0 ? 0 : 1)

#endif /* CTEST_H */
