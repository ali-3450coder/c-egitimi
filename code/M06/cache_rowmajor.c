/* cache_rowmajor.c - dolasma sirasi cache performansi icin onemlidir.
 * Row-major (satir-oncelikli) bir dizi satir satir dolasilirsa ardisik
 * bellege dokunur (cache dostu); sutun sutun dolasilirsa her adimda tam bir
 * satir atlar (cache dusmani). YON (col-major daha yavas) guvenilirdir;
 * mutlak sureler makineye baglidir, bu yuzden uydurma bir sayi yerine
 * olculen orani raporluyoruz.
 *
 * Dizi RUNTIME'da doldurulur, boylece derleyici hepsinin sifir oldugunu
 * kanitlayip toplamlari sabit-katlayamaz (bu, donguleri silerdi). En iyi
 * -O1/-O2'de gozlenir; -O0'da olcum gurultusu baskin gelebilir. M06 Bolum 9. */
#include <stdio.h>
#include <time.h>

#define N 1024
static int g[N][N];          /* .bss'te ~4 MB */

int main(void)
{
    /* onemsiz olmayan bir desenle runtime doldurma: sabit katlamayi bozar. */
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            g[i][j] = i + j;
        }
    }

    /* row-major: ic dongu sutunlar uzerinde -> bitisik adresler. */
    clock_t t0 = clock();
    long sum_row = 0;
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            sum_row += g[i][j];
        }
    }
    clock_t t1 = clock();

    /* column-major: ic dongu satirlar uzerinde -> her adimda bir satir atlar. */
    long sum_col = 0;
    for (int j = 0; j < N; j++) {
        for (int i = 0; i < N; i++) {
            sum_col += g[i][j];
        }
    }
    clock_t t2 = clock();

    double row_ms = 1000.0 * (double)(t1 - t0) / CLOCKS_PER_SEC;
    double col_ms = 1000.0 * (double)(t2 - t1) / CLOCKS_PER_SEC;
    printf("row-major: %.2f ms\n", row_ms);
    printf("col-major: %.2f ms\n", col_ms);
    printf("ratio col/row = %.2fx\n", (row_ms > 0.0) ? col_ms / row_ms : 0.0);
    printf("sums equal? %s\n", (sum_row == sum_col) ? "yes" : "no");
    return 0;
}
