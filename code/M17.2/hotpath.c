/* hotpath.c - SICAK fonksiyonu bir profiler ile bul, tahmin etme.
 *
 * slow_path O(n^2)'dir ve baskindir; fast_path O(n)'dir ve ucuzdur. Bir
 * profiler onlari maliyete gore siralar; boylece dogru seyi KANITLA optimize
 * edersin:
 *   callgrind (deterministik komut sayilari):
 *     valgrind --tool=callgrind ./hotpath
 *     callgrind_annotate callgrind.out.<pid>
 *   gprof (istatistiksel ornekleme; -pg derlemesi ve yeterince agir bir is yuku ister):
 *     gcc -pg -O1 -g hotpath.c -o hotpath_pg ; ./hotpath_pg ; gprof hotpath_pg gmon.out
 *
 * Derleme: gcc -O1 -g hotpath.c -o hotpath   [PLATFORM: Linux] */

#include <stdio.h>

__attribute__((noinline))
static long slow_path(int n)              /* O(n^2) - sicak nokta */
{
    long s = 0;
    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++)
            s += (i ^ j);
    return s;
}

__attribute__((noinline))
static long fast_path(int n)              /* O(n) - ihmal edilebilir */
{
    long s = 0;
    for (int i = 0; i < n; i++)
        s += i;
    return s;
}

int main(void)
{
    long total = 0;
    for (int k = 0; k < 50; k++) {
        total += slow_path(1000);         /* isin ~%99'u burada */
        total += fast_path(1000);
    }
    printf("total = %ld\n", total);
    return 0;
}
