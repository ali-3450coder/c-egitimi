/* format_string_naive.c - NAIF. Guvenilmez metni format string argumani
 * olarak gecirir. -Wformat-security'yi yakalamak icin -Werror OLMADAN
 * derlenir; -Werror ile bu sert bir hatadir (iyi bir sey). Asil exploit
 * (%x stack leak / %n bellek yazma) etik cerceve altinda M16.1'e aittir
 * (Bolum 12); burada YALNIZCA uyariyi ve duzeltmeyi gosteriyoruz. Bunu ASLA
 * urune sokma. Duzeltme printf("%s", user). M04 Bolum 8. */
#include <stdio.h>

static void log_bad(const char *user)
{
    printf(user);          /* [uyari] -Wformat-security: format'i user kontrol ediyor */
}

int main(void)
{
    /* Burada zararsiz girdi; tehlike 'user' saldirgan kontrolunde oldugunda. */
    log_bad("hello from a benign string\n");
    return 0;
}
