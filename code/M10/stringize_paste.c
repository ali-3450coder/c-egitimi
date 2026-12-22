/* stringize_paste.c - iki preprocessor operatoru. '#x' bir makro argumanini
 * bir STRING LITERAL'e cevirir ("stringize"); 'a##b' iki token'i tek bir
 * tanimlayiciya kaynastirir ("token paste"). Birlikte assert/logging makrolarina
 * ve kod ureticilerine guc verirler. M10 Bolum 4/Bolum 5. */
#include <stdio.h>

#define STR(x)       #x                  /* stringize: metin, deger degil */
#define CONCAT(a, b) a##b                /* token paste: bir tanimlayici olustur */
#define CHECK(cond)  printf("CHECK(%s) -> %s\n", #cond, (cond) ? "pass" : "FAIL")

int main(void)
{
    printf("STR(1 + 2) = \"%s\"  (the TEXT, not 3)\n", STR(1 + 2));

    int xy = 42;
    printf("CONCAT(x,y) refers to variable xy = %d\n", CONCAT(x, y));

    int n = 5;
    CHECK(n > 0);
    CHECK(n > 100);
    return 0;
}
