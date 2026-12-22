/* errno_perror.c - bir stdio/POSIX cagrisi basarisiz oldugunda global errno'yu
 * ayarlar; perror() ve strerror() bu kodu insan-okunur bir mesaja cevirir.
 * errno'yu basarisiz cagridan HEMEN SONRA oku ve sakla - sonraki neredeyse her
 * kutuphane cagrisi onu ezebilir. M09 Bolum 4/Bolum 5. */
#include <stdio.h>
#include <stdlib.h>
#include <errno.h>
#include <string.h>

int main(void)
{
    errno = 0;
    FILE *f = fopen("/no/such/path/at/all.xyz", "r");
    if (f == NULL) {
        int saved = errno;                 /* baska her seyden once yakala */
        printf("fopen failed: errno=%d (%s)\n", saved, strerror(saved));
        perror("perror says");             /* stderr'e "<msg>: <strerror>" yazar */
        printf("was it ENOENT? %s\n", saved == ENOENT ? "yes" : "no");
        return 0;                          /* beklenen hata, bir bug degil */
    }
    fclose(f);
    return 0;
}
