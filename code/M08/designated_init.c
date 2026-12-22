/* designated_init.c — [C99] designated (adlandirilmis) baslaticilar: sadece
 * atadigin alanlari, herhangi bir sirada isimlendir; isimlendirmedigin her
 * alan sifir-baslatilir. Konumsal (positional) init'ten daha nettir, alan
 * yeniden siralamasina karsi saglamdir, ve ortuk sifir-doldurma padding
 * bilgi-sizintisini da kapatir (bkz. padding_infoleak.c). M08 Bolum 4. [C99] */
#include <stdio.h>

struct config {
    int         port;
    int         timeout;
    int         retries;
    const char *host;
};

int main(void)
{
    /* sadece atadigimizi isimlendir; port 0 kalir, host NULL kalir */
    struct config c = { .timeout = 30, .retries = 3 };

    /* herhangi bir sira uygundur */
    struct config d = { .host = "localhost", .port = 8080,
                        .timeout = 5, .retries = 1 };

    printf("c: port=%d timeout=%d retries=%d host=%s\n",
           c.port, c.timeout, c.retries, c.host ? c.host : "(null)");
    printf("d: port=%d timeout=%d retries=%d host=%s\n",
           d.port, d.timeout, d.retries, d.host);
    return 0;
}
