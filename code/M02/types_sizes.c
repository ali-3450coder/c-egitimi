/* types_sizes.c - BU platformdaki temel tiplerin boyutlari, hizalamalari
 * ve araliklari. Bunlarin hicbiri dil tarafindan sabitlenmez; yalnizca
 * alt sinirlar garanti edilir. M02 Bolum 3/Bolum 4. */
#include <stdio.h>
#include <stdint.h>
#include <inttypes.h>
#include <limits.h>
#include <stdalign.h>   /* alignof (C11) */

int main(void)
{
    printf("CHAR_BIT = %d\n\n", CHAR_BIT);

    /* %zu, size_t icin dogru donusumdur (sizeof'un dondurdugu tip). */
    printf("%-12s size=%2zu  align=%2zu\n", "char",      sizeof(char),      alignof(char));
    printf("%-12s size=%2zu  align=%2zu\n", "short",     sizeof(short),     alignof(short));
    printf("%-12s size=%2zu  align=%2zu\n", "int",       sizeof(int),       alignof(int));
    printf("%-12s size=%2zu  align=%2zu\n", "long",      sizeof(long),      alignof(long));
    printf("%-12s size=%2zu  align=%2zu\n", "long long", sizeof(long long), alignof(long long));
    printf("%-12s size=%2zu  align=%2zu\n", "void *",    sizeof(void *),    alignof(void *));
    printf("%-12s size=%2zu  align=%2zu\n", "float",     sizeof(float),     alignof(float));
    printf("%-12s size=%2zu  align=%2zu\n", "double",    sizeof(double),    alignof(double));

    putchar('\n');
    printf("int      range: [%d, %d]\n", INT_MIN, INT_MAX);
    printf("unsigned range: [0, %u]\n", UINT_MAX);
    /* Sabit-genislikli tipler: tasinabilir ve sistem kodu icin dogru varsayilan. */
    printf("int32_t  range: [%" PRId32 ", %" PRId32 "]\n", INT32_MIN, INT32_MAX);
    printf("uint64_t max  : %" PRIu64 "\n", UINT64_MAX);
    return 0;
}
