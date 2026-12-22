/* variadic_format.c - <stdarg.h> uzerinden variadic fonksiyonlar. Ek
 * argumanlarin sayisindan ve tiplerinden tamamen cagiran sorumludur; dil
 * hicbir sey kontrol etmez. printf ailesinin yanlis kullaniminin bu kadar
 * tehlikeli olmasinin sebebi tam da budur (sozlesme format string'in
 * KENDISIDIR). M04 Bolum 3/Bolum 8. */
#include <stdio.h>
#include <stdarg.h>

/* n adet int'in toplami. va_start son ISIMLI parametreye (n) sabitlenir; her
 * va_arg bir int ceker; va_end temizler. Yanlis sayi ya da tip gecirmek
 * tanimsiz davranistir - hicbir kontrol yoktur. */
static long sum_ints(int n, ...)
{
    long total = 0;
    va_list ap;
    va_start(ap, n);
    for (int i = 0; i < n; i++) {
        total += va_arg(ap, int);
    }
    va_end(ap);
    return total;
}

/* GUVENLI loglama: kullanicinin metni VERI olarak islenir, asla format
 * string olarak degil. Naif printf(user_text) '%x' ile stack'i sizdirir,
 * '%n' ile bellege YAZAR (format-string saldirisi, M16.1) - bkz.
 * format_string_naive.c. Duzeltme her zaman printf("%s", user_text). */
static void log_msg(const char *user_text)
{
    printf("%s\n", user_text);
}

int main(void)
{
    printf("sum_ints(4; 10,20,30,40) = %ld\n", sum_ints(4, 10, 20, 30, 40));
    log_msg("100% safe: %n and %x are just text here");
    return 0;
}
