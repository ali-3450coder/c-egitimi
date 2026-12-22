/* log_demo.c - log.h'yi varsayilan seviyede (INFO) kullanir, boylece LOG_DEBUG
 * tamamen derleme-disi kalir (sifir maliyet). Loglar stderr'e gider; stdout
 * temiz kalir - programin veri ciktisinin tanilarla kirlenmemesi icin olagan
 * ayirim. M10 Bolum 11. */
#include <stdio.h>
#include "log.h"

int main(void)
{
    LOG_ERROR("disk failure, code=%d", 5);
    LOG_INFO("startup ok");
    LOG_INFO("processing %d items", 42);
    LOG_DEBUG("filtered out at INFO level: %s", "not printed");
    printf("stdout stays clean\n");
    return 0;
}
