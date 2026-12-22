/* analyzer_leak.c - gcc -fanalyzer ile DERLEME ZAMANINDA yakalanan buglar (calistirma yok).
 *
 * -fanalyzer, yol-duyarli (path-sensitive) sembolik yurutme yapar: her
 * kontrol-akisi yolunu dolasir ve leak / NULL-dereference / double-free'leri,
 * onlara ulasan YOLU da vererek raporlar - bulunmasi icin programin o yolu
 * gercekten calistirmasi bile gerekmez. Bu, sade gcc'de gelen statik-analiz
 * beygiridir (clang-tidy/cppcheck/CodeQL daha zengindir ama burada kurulu
 * degil; Bolum 5, -fanalyzer'i dogrulanmis vekil olarak gosterir).
 *
 * Derleme: gcc -fanalyzer -c analyzer_leak.c   (derleme zamaninda taniya duser)
 * NAIF: erken-return yolunda 'buf'u sizdirir (CWE-401). */

#include <stdlib.h>

int process(int flag)
{
    int *buf = malloc(100 * sizeof *buf);
    if (!buf)
        return -1;

    if (flag) {
        return 0;                 /* BUG: 'buf' bu yolda sizar (hic free edilmez) */
    }

    buf[0] = 42;
    int r = buf[0];
    free(buf);
    return r;
}
