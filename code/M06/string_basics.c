/* string_basics.c - bir C string'i, bir NUL bayti ('\0') ile sonlandirilmis
 * bir char dizisidir. strlen NUL'a kadar (dahil degil) sayar; sizeof NUL
 * DAHIL tum diziyi sayar. Ikisini karistirmak klasik bir bug'dir.
 * M06 Bolum 3/Bolum 5 (M00 ASCII uzerine kurulur). */
#include <stdio.h>
#include <string.h>
#include <stddef.h>

int main(void)
{
    char s[] = "hello";     /* {'h','e','l','l','o','\0'} = 6 bayt */

    printf("strlen(s) = %zu  (visible chars)\n", strlen(s));
    printf("sizeof s  = %zu  (includes the NUL terminator)\n", sizeof s);

    for (size_t i = 0; i < sizeof s; i++) {
        printf("s[%zu] = %3d %s\n", i, s[i],
               s[i] == '\0' ? "(NUL terminator)" : "");
    }

    /* strlen'i elle yap: NUL'a kadar yuru. */
    size_t len = 0;
    while (s[len] != '\0') {
        len++;
    }
    printf("manual strlen = %zu\n", len);
    return 0;
}
