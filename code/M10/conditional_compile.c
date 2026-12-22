/* conditional_compile.c - preprocessor, derleyicinin GORECEGI kodun hangisi
 * oldugunu belirler. #ifdef/#if ozellikleri build zamaninda secer: debug
 * logging, platform dallari, API surumleri. Iki kez derle - -DDEBUG ile ve
 * onsuz - DBG satiri ya gorunur ya da tamamen kaybolur. M10 Bolum 4. */
#include <stdio.h>

#define VERSION 2

#ifdef DEBUG
  #define DBG(msg) printf("[debug] %s\n", (msg))
#else
  #define DBG(msg) ((void)0)             /* release'te hicbir seye derlenmez */
#endif

int main(void)
{
    printf("version = %d\n", VERSION);

#if VERSION >= 2
    printf("feature: v2 path enabled\n");
#else
    printf("feature: legacy path\n");
#endif

    DBG("this line appears only when built with -DDEBUG");
    printf("done\n");
    return 0;
}
