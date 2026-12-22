/* header_guard_demo.c - guard'li header'i IKI KEZ include et (burada dogrudan;
 * gercek projelerde bu, birden fazla header ayni header'i icine cektiginde
 * gecisken olarak olusur). Guard, ikinci include'u bir no-op'a cevirir, boylece
 * bu temiz derlenir. M10 Bolum 5. */
#include "header_guard.h"
#include "header_guard.h"     /* ikinci include -> guard onu no-op yapar */
#include <stdio.h>

int main(void)
{
    struct widget w = { .id = 7 };
    printf("widget id = %d (header included twice; guard worked)\n",
           widget_id(&w));
    return 0;
}
