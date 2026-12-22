/* test_strutil.c — strutil icin birim testleri, ctest.h mikro-cercevesini kullanir.
 *
 * Her test fonksiyonu assertion yapar; main() onlari calistirir ve rapor kodunu
 * doner (0 = tumu gecti, 1 = herhangi biri basarisiz); boylece `make test` ve CI
 * bir regresyonda basarisiz olur.
 *
 * Fail yolunu + exit 1'i gormek icin KASITLI BASARISIZ bir calistirma derle:
 *   gcc -DSHOW_FAIL ... ; ./test_strutil ; echo $?   -> "1 failed", exit 1
 * [PLATFORM: tasinabilir ISO C17] */

#include "strutil.h"
#include "ctest.h"

#include <string.h>

static void test_trim(void)
{
    char a[] = "  hello  ";
    ASSERT_STR_EQ(str_trim(a), "hello");

    char b[] = "\t\n no-trailing";
    ASSERT_STR_EQ(str_trim(b), "no-trailing");

    char c[] = "   ";
    ASSERT_STR_EQ(str_trim(c), "");          /* tumu bosluk -> "" */

    char d[] = "tight";
    ASSERT_STR_EQ(str_trim(d), "tight");     /* kirpilacak sey yok */
}

static void test_split_count(void)
{
    ASSERT_EQ_INT(str_split_count("a,b,c", ','), 3);
    ASSERT_EQ_INT(str_split_count("solo", ','), 1);
    ASSERT_EQ_INT(str_split_count("", ','), 0);
    ASSERT_EQ_INT(str_split_count("a,,b", ','), 3);   /* bos alan da sayilir */
}

static void test_parse_u32(void)
{
    uint32_t v = 0;
    ASSERT_EQ_INT(str_parse_u32("42", &v), 0);
    ASSERT_EQ_INT(v, 42);

    ASSERT_EQ_INT(str_parse_u32("4294967295", &v), 0);   /* UINT32_MAX sorunsuz */
    ASSERT_EQ_INT(str_parse_u32("4294967296", &v), -1);  /* tasma */
    ASSERT_EQ_INT(str_parse_u32("12x", &v), -1);         /* sondaki cop */
    ASSERT_EQ_INT(str_parse_u32("", &v), -1);            /* bos */

#ifdef SHOW_FAIL
    ASSERT_EQ_INT(str_parse_u32("99", &v), 0);
    ASSERT_EQ_INT(v, 100);            /* kasitli YANLIS: 99 != 100 -> FAIL */
#endif
}

int main(void)
{
    RUN_TEST(test_trim);
    RUN_TEST(test_split_count);
    RUN_TEST(test_parse_u32);
    return CTEST_REPORT();
}
